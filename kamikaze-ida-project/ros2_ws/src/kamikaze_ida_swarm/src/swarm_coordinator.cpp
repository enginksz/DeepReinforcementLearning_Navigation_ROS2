/**
 * @file swarm_coordinator.cpp
 * @brief Kamikaze IDA Dağıtık Sürü Koordinatörü
 * 
 * ALBATROS-S DAĞITIK MİMARİ:
 * - Merkezi kontrolden BAĞIMSIZ
 * - Her araç EŞİT karar yetkisine sahip
 * - Konsensüs tabanlı koordinasyon
 * - Kayıp toleranslı (self-healing)
 */

#include <rclcpp/rclcpp.hpp>
#include <memory>
#include <vector>
#include <array>
#include <map>
#include <cmath>
#include <algorithm>
#include <numeric>
#include "kamikaze_ida_msgs/msg/swarm_member.hpp"
#include "kamikaze_ida_msgs/msg/swarm_formation.hpp"
#include "kamikaze_ida_msgs/msg/target_track.hpp"
#include "kamikaze_ida_msgs/msg/engagement_status.hpp"
#include "kamikaze_ida_msgs/srv/set_formation.hpp"
#include "kamikaze_ida_msgs/srv/assign_target.hpp"

namespace kamikaze_ida {

constexpr size_t MAX_SWARM_SIZE = 10;  // Esnek sürü boyutu
constexpr double HEARTBEAT_TIMEOUT = 2.0;  // saniye
constexpr double CONSENSUS_TIMEOUT = 1.0;  // saniye

// Dinamik roller (sabit değil, görev bazlı atanır)
enum class DynamicRole : uint8_t {
    IDLE = 0,       // Beklemede
    SCOUT = 1,      // Keşif/tarama
    ENGAGE = 2,     // Angajman
    RELAY = 3,      // İletişim köprüsü
    DECOY = 4,      // Aldatma
    RESERVE = 5     // Yedek
};

// Formasyon tipleri
enum class FormationType : uint8_t {
    CRUISE = 0,     // Seyir: V formasyonu (enerji verimli)
    SEARCH = 1,     // Arama: Çizgi (geniş tarama)
    ATTACK = 2,     // Saldırı: Ok ucu (saturasyon)
    SCATTER = 3,    // Dağılma: Rastgele (CIWS kaçınma)
    REGROUP = 4     // Yeniden gruplama
};

// Konsensüs oyu
struct ConsensusVote {
    uint8_t voter_id;
    uint8_t proposed_value;
    float confidence;
    rclcpp::Time timestamp;
};

// Uygunluk skoru (görev atama için)
struct FitnessScore {
    uint8_t vehicle_id;
    uint32_t target_id;
    float score;  // 0-1, yüksek = daha uygun
    float distance;
    float battery;
    float sensor_health;
};

struct PeerData {
    uint8_t id;
    DynamicRole current_role;
    double latitude;
    double longitude;
    double heading;
    float speed;
    float battery;
    bool is_active;
    rclcpp::Time last_seen;
};

class DistributedSwarmCoordinator : public rclcpp::Node {
public:
    DistributedSwarmCoordinator() : Node("distributed_swarm_coordinator") {
        // Parametreler
        this->declare_parameter("vehicle_id", 0);
        this->declare_parameter("swarm_size", 5);
        this->declare_parameter("formation_spacing", 150.0);
        this->declare_parameter("consensus_threshold", 0.6);  // %60 çoğunluk
        
        my_id_ = this->get_parameter("vehicle_id").as_int();
        swarm_size_ = this->get_parameter("swarm_size").as_int();
        formation_spacing_ = this->get_parameter("formation_spacing").as_double();
        consensus_threshold_ = this->get_parameter("consensus_threshold").as_double();
        
        // Başlangıçta IDLE rolü
        my_role_ = DynamicRole::IDLE;
        
        // Peer discovery subscriber'ları
        for (size_t i = 0; i < MAX_SWARM_SIZE; ++i) {
            auto topic = "/ida_" + std::to_string(i) + "/swarm_member";
            peer_subs_[i] = this->create_subscription<kamikaze_ida_msgs::msg::SwarmMember>(
                topic, 10,
                [this, i](const kamikaze_ida_msgs::msg::SwarmMember::SharedPtr msg) {
                    this->peer_callback(msg, i);
                });
        }
        
        // Hedef subscriber
        target_sub_ = this->create_subscription<kamikaze_ida_msgs::msg::TargetTrack>(
            "/swarm/detected_targets", 10,
            std::bind(&DistributedSwarmCoordinator::target_callback, this, std::placeholders::_1));
        
        // Konsensüs subscriber (formation değişikliği oyları)
        consensus_sub_ = this->create_subscription<kamikaze_ida_msgs::msg::SwarmFormation>(
            "/swarm/consensus_votes", 10,
            std::bind(&DistributedSwarmCoordinator::consensus_callback, this, std::placeholders::_1));
        
        // Publisher'lar
        status_pub_ = this->create_publisher<kamikaze_ida_msgs::msg::SwarmMember>(
            "/ida_" + std::to_string(my_id_) + "/swarm_member", 10);
        
        consensus_pub_ = this->create_publisher<kamikaze_ida_msgs::msg::SwarmFormation>(
            "/swarm/consensus_votes", 10);
        
        formation_pub_ = this->create_publisher<kamikaze_ida_msgs::msg::SwarmFormation>(
            "/ida_" + std::to_string(my_id_) + "/formation_cmd", 10);
        
        // Ana döngü (10 Hz)
        coordination_timer_ = this->create_wall_timer(
            std::chrono::milliseconds(100),
            std::bind(&DistributedSwarmCoordinator::coordination_loop, this));
        
        // Konsensüs timer (1 Hz)
        consensus_timer_ = this->create_wall_timer(
            std::chrono::seconds(1),
            std::bind(&DistributedSwarmCoordinator::consensus_check, this));
        
        RCLCPP_INFO(this->get_logger(), 
            "Dağıtık sürü koordinatörü başlatıldı - Araç: %d (MERKEZİ KONTROL YOK)",
            my_id_);
    }

private:
    void peer_callback(
        const kamikaze_ida_msgs::msg::SwarmMember::SharedPtr msg,
        size_t peer_idx) 
    {
        if (peer_idx >= MAX_SWARM_SIZE) return;
        if (msg->vehicle_id == my_id_) return;  // Kendimi atla
        
        PeerData& peer = peers_[msg->vehicle_id];
        peer.id = msg->vehicle_id;
        peer.latitude = msg->latitude;
        peer.longitude = msg->longitude;
        peer.heading = msg->heading;
        peer.speed = msg->speed;
        peer.battery = msg->battery_percent;
        peer.is_active = msg->is_active;
        peer.current_role = static_cast<DynamicRole>(msg->role);
        peer.last_seen = this->now();
        
        active_peer_ids_.insert(msg->vehicle_id);
    }
    
    void target_callback(const kamikaze_ida_msgs::msg::TargetTrack::SharedPtr msg) {
        // Hedef bilgisini kaydet
        targets_[msg->target_id] = *msg;
        
        // Yüksek tehdit ise görev atama başlat
        if (msg->threat_level >= 7 && msg->engagement_status == 0) {
            initiate_task_allocation(msg->target_id);
        }
    }
    
    void consensus_callback(const kamikaze_ida_msgs::msg::SwarmFormation::SharedPtr msg) {
        // Diğer araçların formasyon oylarını kaydet
        if (msg->header.frame_id.empty()) return;
        
        uint8_t voter_id = std::stoi(msg->header.frame_id);
        if (voter_id == my_id_) return;
        
        ConsensusVote vote;
        vote.voter_id = voter_id;
        vote.proposed_value = msg->formation_type;
        vote.confidence = 1.0f;
        vote.timestamp = this->now();
        
        formation_votes_[voter_id] = vote;
    }
    
    void coordination_loop() {
        // 1. Peer sağlığını kontrol et (self-healing)
        check_peer_health();
        
        // 2. Aktif peer sayısını güncelle
        update_active_peers();
        
        // 3. Kendi durumumu yayınla
        publish_own_status();
        
        // 4. Yerel formasyon hesapla ve uygula
        apply_local_formation();
    }
    
    void check_peer_health() {
        auto now = this->now();
        std::vector<uint8_t> lost_peers;
        
        for (auto& [id, peer] : peers_) {
            if ((now - peer.last_seen).seconds() > HEARTBEAT_TIMEOUT) {
                if (peer.is_active) {
                    peer.is_active = false;
                    lost_peers.push_back(id);
                    RCLCPP_WARN(this->get_logger(), 
                        "Peer kaybı algılandı: IDA-%d (GÖREV DEVAM EDİYOR)", id);
                }
            }
        }
        
        // Kayıp varsa rolleri yeniden dağıt
        if (!lost_peers.empty()) {
            redistribute_roles();
        }
    }
    
    void update_active_peers() {
        active_peer_ids_.clear();
        for (const auto& [id, peer] : peers_) {
            if (peer.is_active) {
                active_peer_ids_.insert(id);
            }
        }
        // Kendimi de ekle
        active_peer_ids_.insert(my_id_);
    }
    
    void initiate_task_allocation(uint32_t target_id) {
        // Dağıtık görev atama: Her araç kendi uygunluk skorunu hesaplar
        
        auto it = targets_.find(target_id);
        if (it == targets_.end()) return;
        
        const auto& target = it->second;
        
        // Kendi uygunluk skorumu hesapla
        FitnessScore my_fitness;
        my_fitness.vehicle_id = my_id_;
        my_fitness.target_id = target_id;
        my_fitness.distance = haversine_distance(
            my_latitude_, my_longitude_,
            target.latitude, target.longitude);
        my_fitness.battery = my_battery_;
        my_fitness.sensor_health = 1.0f;  // Simülasyon
        
        // Skor: Yakınlık + batarya + sensör sağlığı
        // Düşük mesafe = yüksek skor
        float distance_score = 1.0f / (1.0f + my_fitness.distance / 1000.0f);
        my_fitness.score = 0.5f * distance_score + 
                          0.3f * (my_fitness.battery / 100.0f) +
                          0.2f * my_fitness.sensor_health;
        
        // Bu skoru sürüye yayınla (konsensüs için)
        // Gerçek implementasyonda ayrı bir topic kullanılır
        fitness_scores_[my_id_] = my_fitness;
        
        // Konsensüs kontrolü: Tüm skorlar toplandıktan sonra en iyi araç belirlenir
        // Bu örnekte basit yerel karar
        determine_engagement_role(target_id);
    }
    
    void determine_engagement_role(uint32_t target_id) {
        // Tüm skorları karşılaştır
        float best_score = 0;
        uint8_t best_vehicle = my_id_;
        
        for (const auto& [id, fitness] : fitness_scores_) {
            if (fitness.target_id == target_id && fitness.score > best_score) {
                best_score = fitness.score;
                best_vehicle = id;
            }
        }
        
        // Ben en iyi isem ENGAGE rolü al
        if (best_vehicle == my_id_) {
            my_role_ = DynamicRole::ENGAGE;
            RCLCPP_INFO(this->get_logger(), 
                "Hedef %u için ENGAGE rolü alındı (skor: %.2f)", 
                target_id, best_score);
        } else {
            // Destek rolü belirle
            my_role_ = determine_support_role();
        }
    }
    
    DynamicRole determine_support_role() {
        // Mevcut sürü durumuna göre destek rolü seç
        int engage_count = 0;
        int relay_count = 0;
        int decoy_count = 0;
        
        for (const auto& [id, peer] : peers_) {
            if (!peer.is_active) continue;
            switch (peer.current_role) {
                case DynamicRole::ENGAGE: engage_count++; break;
                case DynamicRole::RELAY: relay_count++; break;
                case DynamicRole::DECOY: decoy_count++; break;
                default: break;
            }
        }
        
        // İletişim köprüsü gerekiyorsa RELAY
        if (relay_count == 0 && active_peer_ids_.size() > 3) {
            return DynamicRole::RELAY;
        }
        
        // Saturasyon için DECOY
        if (decoy_count < 2) {
            return DynamicRole::DECOY;
        }
        
        // Yedek olarak bekle
        return DynamicRole::RESERVE;
    }
    
    void redistribute_roles() {
        // Kayıp sonrası rol yeniden dağıtımı
        RCLCPP_INFO(this->get_logger(), 
            "Rol yeniden dağıtımı - Aktif araç: %zu", active_peer_ids_.size());
        
        // Eğer ENGAGE aracı kaybedildiyse, en uygun araç devralır
        bool engage_exists = false;
        for (const auto& [id, peer] : peers_) {
            if (peer.is_active && peer.current_role == DynamicRole::ENGAGE) {
                engage_exists = true;
                break;
            }
        }
        
        if (!engage_exists && my_role_ != DynamicRole::ENGAGE) {
            // Aktif hedef varsa ve ben en uygunsam ENGAGE al
            for (const auto& [target_id, target] : targets_) {
                if (target.engagement_status == 1) {  // Devam eden angajman
                    initiate_task_allocation(target_id);
                    break;
                }
            }
        }
    }
    
    void consensus_check() {
        // Formasyon değişikliği için konsensüs kontrolü
        if (pending_formation_change_) {
            count_formation_votes();
        }
    }
    
    void propose_formation_change(FormationType new_formation) {
        // Formasyon değişikliği öner ve oy iste
        kamikaze_ida_msgs::msg::SwarmFormation vote_msg;
        vote_msg.header.stamp = this->now();
        vote_msg.header.frame_id = std::to_string(my_id_);
        vote_msg.formation_type = static_cast<uint8_t>(new_formation);
        
        consensus_pub_->publish(vote_msg);
        
        // Kendi oyumu kaydet
        ConsensusVote my_vote;
        my_vote.voter_id = my_id_;
        my_vote.proposed_value = static_cast<uint8_t>(new_formation);
        my_vote.confidence = 1.0f;
        my_vote.timestamp = this->now();
        formation_votes_[my_id_] = my_vote;
        
        pending_formation_change_ = true;
        proposed_formation_ = new_formation;
    }
    
    void count_formation_votes() {
        // Çoğunluk kontrolü
        std::map<uint8_t, int> vote_counts;
        
        for (const auto& [id, vote] : formation_votes_) {
            vote_counts[vote.proposed_value]++;
        }
        
        int total_votes = formation_votes_.size();
        int active_count = active_peer_ids_.size();
        
        // Çoğunluk sağlandı mı?
        for (const auto& [formation, count] : vote_counts) {
            float ratio = static_cast<float>(count) / active_count;
            if (ratio >= consensus_threshold_) {
                // Konsensüs sağlandı
                current_formation_ = static_cast<FormationType>(formation);
                pending_formation_change_ = false;
                formation_votes_.clear();
                
                RCLCPP_INFO(this->get_logger(), 
                    "Konsensüs sağlandı: Formasyon %d (oy: %d/%d)", 
                    formation, count, active_count);
                return;
            }
        }
        
        // Timeout kontrolü
        if (!formation_votes_.empty()) {
            auto oldest = formation_votes_.begin()->second.timestamp;
            if ((this->now() - oldest).seconds() > CONSENSUS_TIMEOUT * 3) {
                // Timeout - mevcut formasyonda kal
                pending_formation_change_ = false;
                formation_votes_.clear();
                RCLCPP_WARN(this->get_logger(), "Formasyon konsensüsü timeout");
            }
        }
    }
    
    void apply_local_formation() {
        // Her araç kendi formasyon pozisyonunu hesaplar
        // Merkezi komut YOK - herkes aynı algoritmayı çalıştırır
        
        kamikaze_ida_msgs::msg::SwarmFormation local_formation;
        local_formation.header.stamp = this->now();
        local_formation.formation_type = static_cast<uint8_t>(current_formation_);
        local_formation.spacing = static_cast<float>(formation_spacing_);
        
        // Referans noktası: Sürü merkezi (tüm aktif araçların ortalaması)
        double ref_lat = 0, ref_lon = 0;
        int count = 0;
        
        ref_lat += my_latitude_;
        ref_lon += my_longitude_;
        count++;
        
        for (const auto& [id, peer] : peers_) {
            if (peer.is_active) {
                ref_lat += peer.latitude;
                ref_lon += peer.longitude;
                count++;
            }
        }
        
        if (count > 0) {
            local_formation.reference_latitude = ref_lat / count;
            local_formation.reference_longitude = ref_lon / count;
        }
        
        // Kendi pozisyonumu formasyon içinde hesapla
        calculate_my_formation_position(local_formation);
        
        formation_pub_->publish(local_formation);
    }
    
    void calculate_my_formation_position(kamikaze_ida_msgs::msg::SwarmFormation& formation) {
        // Aktif araçları ID'ye göre sırala (deterministik sıralama)
        std::vector<uint8_t> sorted_ids(active_peer_ids_.begin(), active_peer_ids_.end());
        std::sort(sorted_ids.begin(), sorted_ids.end());
        
        // Benim sıram
        auto my_pos = std::find(sorted_ids.begin(), sorted_ids.end(), my_id_);
        int my_index = std::distance(sorted_ids.begin(), my_pos);
        int total = sorted_ids.size();
        
        // Formasyona göre offset hesapla
        float offset_n = 0, offset_e = 0;
        
        switch (current_formation_) {
            case FormationType::CRUISE:
                // V formasyonu
                if (my_index == 0) {
                    offset_n = 0; offset_e = 0;
                } else {
                    int side = (my_index % 2 == 1) ? -1 : 1;
                    int row = (my_index + 1) / 2;
                    offset_n = -row * formation_spacing_ * 0.7f;
                    offset_e = side * row * formation_spacing_ * 0.5f;
                }
                break;
                
            case FormationType::SEARCH:
                // Çizgi formasyonu
                offset_n = 0;
                offset_e = (my_index - total/2.0f) * formation_spacing_;
                break;
                
            case FormationType::ATTACK:
                // Ok ucu - en yakınlar önde
                // Basitleştirilmiş: Eşit dağılım
                offset_n = (my_index < total/2) ? formation_spacing_ : -formation_spacing_;
                offset_e = (my_index - total/2.0f) * formation_spacing_ * 0.5f;
                break;
                
            case FormationType::SCATTER:
                // Rastgele dağılım (CIWS kaçınma)
                srand(my_id_ * 1000 + static_cast<int>(this->now().seconds()));
                offset_n = (rand() % 400) - 200;
                offset_e = (rand() % 400) - 200;
                break;
                
            default:
                break;
        }
        
        // Bu araç için offset'leri kaydet
        if (my_index < 5) {
            formation.offset_north[my_index] = offset_n;
            formation.offset_east[my_index] = offset_e;
        }
    }
    
    void publish_own_status() {
        kamikaze_ida_msgs::msg::SwarmMember msg;
        msg.header.stamp = this->now();
        msg.vehicle_id = my_id_;
        msg.role = static_cast<uint8_t>(my_role_);
        msg.latitude = my_latitude_;
        msg.longitude = my_longitude_;
        msg.heading = static_cast<float>(my_heading_);
        msg.speed = my_speed_;
        msg.battery_percent = my_battery_;
        msg.is_active = true;
        msg.mesh_quality = 1.0f;  // Simülasyon
        
        status_pub_->publish(msg);
    }
    
    // Haversine mesafe
    static double haversine_distance(double lat1, double lon1, double lat2, double lon2) {
        constexpr double R = 6371000;
        double dLat = (lat2 - lat1) * M_PI / 180.0;
        double dLon = (lon2 - lon1) * M_PI / 180.0;
        double a = sin(dLat/2) * sin(dLat/2) +
                   cos(lat1 * M_PI / 180.0) * cos(lat2 * M_PI / 180.0) *
                   sin(dLon/2) * sin(dLon/2);
        double c = 2 * atan2(sqrt(a), sqrt(1-a));
        return R * c;
    }

    // Üyeler
    uint8_t my_id_;
    int swarm_size_;
    double formation_spacing_;
    double consensus_threshold_;
    
    DynamicRole my_role_;
    FormationType current_formation_ = FormationType::CRUISE;
    FormationType proposed_formation_;
    bool pending_formation_change_ = false;
    
    // Kendi durumum (navigasyondan gelecek)
    double my_latitude_ = 0;
    double my_longitude_ = 0;
    double my_heading_ = 0;
    float my_speed_ = 0;
    float my_battery_ = 100.0f;
    
    // Peer ve hedef verileri
    std::map<uint8_t, PeerData> peers_;
    std::set<uint8_t> active_peer_ids_;
    std::map<uint32_t, kamikaze_ida_msgs::msg::TargetTrack> targets_;
    std::map<uint8_t, FitnessScore> fitness_scores_;
    std::map<uint8_t, ConsensusVote> formation_votes_;
    
    // ROS2 arayüzleri
    std::array<rclcpp::Subscription<kamikaze_ida_msgs::msg::SwarmMember>::SharedPtr, MAX_SWARM_SIZE> peer_subs_;
    rclcpp::Subscription<kamikaze_ida_msgs::msg::TargetTrack>::SharedPtr target_sub_;
    rclcpp::Subscription<kamikaze_ida_msgs::msg::SwarmFormation>::SharedPtr consensus_sub_;
    rclcpp::Publisher<kamikaze_ida_msgs::msg::SwarmMember>::SharedPtr status_pub_;
    rclcpp::Publisher<kamikaze_ida_msgs::msg::SwarmFormation>::SharedPtr consensus_pub_;
    rclcpp::Publisher<kamikaze_ida_msgs::msg::SwarmFormation>::SharedPtr formation_pub_;
    rclcpp::TimerBase::SharedPtr coordination_timer_;
    rclcpp::TimerBase::SharedPtr consensus_timer_;
};

}  // namespace kamikaze_ida

int main(int argc, char** argv) {
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<kamikaze_ida::DistributedSwarmCoordinator>());
    rclcpp::shutdown();
    return 0;
}
