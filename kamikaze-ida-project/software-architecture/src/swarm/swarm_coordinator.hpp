/**
 * @file swarm_coordinator.hpp
 * @brief Kamikaze IDA - 5 Araçlık Sürü Koordinasyon Sistemi
 * @version 1.0
 * @date 2026-12
 * 
 * Bu dosya, 5 adet Kamikaze IDA aracının koordineli operasyonu için
 * gerekli sınıfları ve algoritmaları tanımlar.
 */

#pragma once

#include <cstdint>
#include <array>
#include <vector>
#include <map>
#include <optional>
#include <memory>
#include <functional>
#include <chrono>
#include <Eigen/Dense>

namespace kamikaze::swarm {

// ============================================================================
// Sabitler
// ============================================================================

static constexpr size_t SWARM_SIZE = 5;           // Sürü boyutu
static constexpr double MESH_RANGE_M = 10000.0;   // Mesh iletişim menzili (10 km)
static constexpr double MIN_SEPARATION_M = 200.0; // Minimum araç arası mesafe
static constexpr double SAFE_ZONE_M = 500.0;      // Güvenli bölge
static constexpr double HEARTBEAT_HZ = 10.0;      // Heartbeat frekansı
static constexpr double LEADER_TIMEOUT_S = 2.0;   // Lider timeout süresi

// ============================================================================
// Enum Tanımları
// ============================================================================

/**
 * @brief Araç rolleri
 */
enum class SwarmRole : uint8_t {
    LEADER = 0,       ///< Lider/Koordinatör
    ATTACKER = 1,     ///< Saldırıcı
    SCOUT = 2,        ///< Keşif
    DECOY = 3,        ///< Aldatma
    RELAY = 4         ///< İletişim rölesi
};

/**
 * @brief Formasyon tipleri
 */
enum class FormationType : uint8_t {
    CRUISE = 0,       ///< Seyir formasyonu (varsayılan)
    SEARCH = 1,       ///< Arama/tarama formasyonu
    ATTACK = 2,       ///< Saldırı formasyonu
    MULTI_TARGET = 3, ///< Çoklu hedef formasyonu
    RETREAT = 4       ///< Geri çekilme
};

/**
 * @brief Araç durumu
 */
enum class MemberStatus : uint8_t {
    ACTIVE = 0,       ///< Aktif ve sağlıklı
    DEGRADED = 1,     ///< Kısıtlı kapasite
    LOST_COMMS = 2,   ///< İletişim kesildi
    TERMINAL = 3,     ///< Terminal fazda
    DESTROYED = 4     ///< Yok edildi
};

/**
 * @brief Görev tipleri
 */
enum class TaskType : uint8_t {
    IDLE = 0,         ///< Boşta
    NAVIGATE = 1,     ///< Navigasyon
    SEARCH = 2,       ///< Arama
    TRACK = 3,        ///< Hedef takibi
    ATTACK = 4,       ///< Saldırı
    DECOY_RUN = 5,    ///< Aldatma operasyonu
    RELAY_COMM = 6    ///< İletişim rölesi
};

// ============================================================================
// Veri Yapıları
// ============================================================================

/**
 * @brief 2D pozisyon (NED)
 */
struct Position2D {
    double north;     ///< Kuzey (metre)
    double east;      ///< Doğu (metre)
    
    double distanceTo(const Position2D& other) const {
        double dn = north - other.north;
        double de = east - other.east;
        return std::sqrt(dn*dn + de*de);
    }
    
    double bearingTo(const Position2D& other) const {
        double dn = other.north - north;
        double de = other.east - east;
        return std::atan2(de, dn);
    }
};

/**
 * @brief Sürü üyesi durumu
 */
struct SwarmMember {
    uint8_t id;                   ///< Araç ID (1-5)
    SwarmRole role;               ///< Mevcut rol
    MemberStatus status;          ///< Durum
    
    // Konum ve hareket
    Position2D position;          ///< NED pozisyon
    double heading;               ///< Baş açısı (rad)
    double speed;                 ///< Hız (m/s)
    Eigen::Vector2d velocity;     ///< Hız vektörü
    
    // Kaynak durumu
    float fuel_percent;           ///< Yakıt seviyesi (%)
    float battery_percent;        ///< Batarya seviyesi (%)
    bool sensors_operational;     ///< Sensörler çalışır mı
    bool comms_operational;       ///< İletişim çalışır mı
    
    // Görev durumu
    TaskType current_task;        ///< Mevcut görev
    std::optional<uint8_t> assigned_target; ///< Atanmış hedef ID
    
    // Zaman damgaları
    uint64_t last_heartbeat_ms;   ///< Son heartbeat zamanı
    uint64_t last_update_ms;      ///< Son güncelleme zamanı
    
    /**
     * @brief Lider skoru hesapla (lider seçimi için)
     */
    float calculateLeaderScore() const;
    
    /**
     * @brief Araç aktif mi kontrol
     */
    bool isActive() const {
        return status == MemberStatus::ACTIVE || status == MemberStatus::DEGRADED;
    }
};

/**
 * @brief Paylaşılan hedef bilgisi
 */
struct SharedTarget {
    uint8_t target_id;            ///< Hedef ID
    Position2D position;          ///< Hedef pozisyonu
    Eigen::Vector2d velocity;     ///< Hedef hız vektörü
    double heading;               ///< Hedef rotası
    
    uint8_t target_type;          ///< Hedef tipi (ShipClass)
    float threat_level;           ///< Tehdit seviyesi (0-1)
    float confidence;             ///< Algılama güveni
    
    std::vector<uint8_t> tracking_members;  ///< Takip eden araçlar
    std::optional<uint8_t> engaged_by;      ///< Angaje eden araç
    
    uint64_t first_detected_ms;   ///< İlk tespit zamanı
    uint64_t last_update_ms;      ///< Son güncelleme zamanı
    uint8_t source_member_id;     ///< Tespit eden araç
};

/**
 * @brief Formasyon pozisyonu
 */
struct FormationSlot {
    uint8_t member_id;            ///< Araç ID
    Position2D offset;            ///< Liderden offset (NED)
    double heading_offset;        ///< Baş açısı offset
};

/**
 * @brief Sürü komutu
 */
struct SwarmCommand {
    enum class Type : uint8_t {
        CHANGE_FORMATION,
        ASSIGN_TARGET,
        CHANGE_ROLE,
        ABORT,
        ENGAGE_ALL,
        RETREAT
    } type;
    
    uint8_t source_id;            ///< Komut kaynağı
    uint8_t target_member_id;     ///< Hedef araç (0 = tüm sürü)
    
    union {
        FormationType new_formation;
        struct {
            uint8_t member_id;
            uint8_t target_id;
        } target_assign;
        SwarmRole new_role;
    } data;
    
    uint64_t timestamp_ms;
    uint32_t sequence_num;
};

// ============================================================================
// Formasyon Tanımları
// ============================================================================

/**
 * @brief Formasyon şablonları
 */
class FormationTemplates {
public:
    /**
     * @brief Seyir formasyonu offset'leri
     * Lider önde, 3 saldırıcı ortada, röle arkada
     */
    static std::array<FormationSlot, SWARM_SIZE> getCruiseFormation() {
        return {{
            {1, {2000.0, 0.0}, 0.0},      // IDA-1: Lider, 2km önde
            {2, {0.0, -500.0}, 0.0},      // IDA-2: Sol
            {3, {0.0, 0.0}, 0.0},         // IDA-3: Merkez (referans)
            {4, {0.0, 500.0}, 0.0},       // IDA-4: Sağ
            {5, {-1000.0, 0.0}, 0.0}      // IDA-5: Röle, 1km arkada
        }};
    }
    
    /**
     * @brief Arama formasyonu offset'leri
     * Hat formasyonu, geniş tarama
     */
    static std::array<FormationSlot, SWARM_SIZE> getSearchFormation() {
        return {{
            {1, {0.0, -4000.0}, 0.0},     // IDA-1: En sol
            {2, {0.0, -2000.0}, 0.0},     // IDA-2: Sol
            {3, {0.0, 0.0}, 0.0},         // IDA-3: Merkez
            {4, {0.0, 2000.0}, 0.0},      // IDA-4: Sağ
            {5, {0.0, 4000.0}, 0.0}       // IDA-5: En sağ
        }};
    }
    
    /**
     * @brief Saldırı formasyonu offset'leri
     * Ok formasyonu, decoy önde
     */
    static std::array<FormationSlot, SWARM_SIZE> getAttackFormation() {
        return {{
            {1, {-1000.0, 0.0}, 0.0},     // IDA-1: Koordinatör, arkada
            {2, {500.0, -800.0}, -0.52},  // IDA-2: Sol kanat (30° sol)
            {3, {500.0, 0.0}, 0.0},       // IDA-3: Merkez
            {4, {500.0, 800.0}, 0.52},    // IDA-4: Sağ kanat (30° sağ)
            {5, {1500.0, 0.0}, 0.0}       // IDA-5: Decoy, en önde
        }};
    }
};

// ============================================================================
// Ana Koordinatör Sınıfı
// ============================================================================

/**
 * @brief Sürü koordinasyon ana sınıfı
 * 
 * Her araçta çalışır, dağıtık karar verme sağlar.
 */
class SwarmCoordinator {
public:
    // Callback tipleri
    using TargetCallback = std::function<void(const SharedTarget&)>;
    using CommandCallback = std::function<void(const SwarmCommand&)>;
    using FormationCallback = std::function<Position2D()>;
    
    /**
     * @brief Constructor
     * @param own_id Bu aracın ID'si (1-5)
     */
    explicit SwarmCoordinator(uint8_t own_id);
    ~SwarmCoordinator();
    
    // Kopyalama engellendi
    SwarmCoordinator(const SwarmCoordinator&) = delete;
    SwarmCoordinator& operator=(const SwarmCoordinator&) = delete;
    
    // ========================================================================
    // Ana Güncelleme
    // ========================================================================
    
    /**
     * @brief Periyodik güncelleme (10 Hz önerilen)
     * @param dt Zaman adımı (saniye)
     */
    void update(double dt);
    
    // ========================================================================
    // Üye Yönetimi
    // ========================================================================
    
    /**
     * @brief Kendi durumumuzu güncelle
     */
    void updateOwnState(const SwarmMember& state);
    
    /**
     * @brief Diğer araçtan gelen heartbeat işle
     */
    void processHeartbeat(const SwarmMember& member);
    
    /**
     * @brief Tüm aktif üyeleri al
     */
    std::vector<SwarmMember> getActiveMembers() const;
    
    /**
     * @brief Belirli bir üyeyi al
     */
    std::optional<SwarmMember> getMember(uint8_t id) const;
    
    /**
     * @brief Aktif üye sayısı
     */
    size_t getActiveMemberCount() const;
    
    // ========================================================================
    // Liderlik
    // ========================================================================
    
    /**
     * @brief Mevcut lider kim
     */
    std::optional<uint8_t> getCurrentLeader() const { return current_leader_id_; }
    
    /**
     * @brief Bu araç lider mi
     */
    bool isLeader() const { return current_leader_id_ == own_id_; }
    
    /**
     * @brief Lider seçimini zorla
     */
    void forceLeaderElection();
    
    // ========================================================================
    // Hedef Yönetimi
    // ========================================================================
    
    /**
     * @brief Yeni hedef paylaş
     */
    void shareTarget(const SharedTarget& target);
    
    /**
     * @brief Hedef güncelle
     */
    void updateTarget(uint8_t target_id, const Position2D& pos, 
                      const Eigen::Vector2d& vel);
    
    /**
     * @brief Tüm paylaşılan hedefler
     */
    std::vector<SharedTarget> getSharedTargets() const;
    
    /**
     * @brief Hedef tahsisini başlat (sadece lider)
     */
    void allocateTargets();
    
    /**
     * @brief Bu araca atanmış hedef
     */
    std::optional<SharedTarget> getAssignedTarget() const;
    
    // ========================================================================
    // Formasyon
    // ========================================================================
    
    /**
     * @brief Formasyon değiştir
     */
    void setFormation(FormationType formation);
    
    /**
     * @brief Mevcut formasyon
     */
    FormationType getCurrentFormation() const { return current_formation_; }
    
    /**
     * @brief Bu araç için hedef pozisyon hesapla
     */
    Position2D getFormationPosition() const;
    
    /**
     * @brief Formasyon referans noktası ayarla
     */
    void setFormationReference(const Position2D& ref);
    
    // ========================================================================
    // Çarpışma Önleme
    // ========================================================================
    
    /**
     * @brief Planlanan yol için çarpışma riski kontrol
     * @param planned_pos Planlanan pozisyon
     * @return true eğer çarpışma riski varsa
     */
    bool checkCollisionRisk(const Position2D& planned_pos) const;
    
    /**
     * @brief Güvenli hız vektörü hesapla (Velocity Obstacle)
     * @param desired_vel İstenen hız vektörü
     * @return Güvenli hız vektörü
     */
    Eigen::Vector2d computeSafeVelocity(const Eigen::Vector2d& desired_vel) const;
    
    // ========================================================================
    // Komutlar
    // ========================================================================
    
    /**
     * @brief Sürü komutu gönder (lider olmalı)
     */
    bool sendCommand(const SwarmCommand& cmd);
    
    /**
     * @brief Gelen komutu işle
     */
    void processCommand(const SwarmCommand& cmd);
    
    // ========================================================================
    // Callback Kayıt
    // ========================================================================
    
    void setTargetCallback(TargetCallback cb) { target_callback_ = std::move(cb); }
    void setCommandCallback(CommandCallback cb) { command_callback_ = std::move(cb); }
    
    // ========================================================================
    // Durum
    // ========================================================================
    
    /**
     * @brief Bu aracın rolü
     */
    SwarmRole getOwnRole() const { return own_role_; }
    
    /**
     * @brief Rol değiştir
     */
    void setOwnRole(SwarmRole role) { own_role_ = role; }
    
    /**
     * @brief Sürü sağlık durumu
     */
    struct SwarmHealth {
        size_t total_members;
        size_t active_members;
        size_t degraded_members;
        size_t lost_members;
        bool leader_active;
        float overall_health;  // 0-1
    };
    
    SwarmHealth getSwarmHealth() const;

private:
    uint8_t own_id_;
    SwarmRole own_role_;
    
    std::array<std::optional<SwarmMember>, SWARM_SIZE> members_;
    SwarmMember own_state_;
    
    std::optional<uint8_t> current_leader_id_;
    uint64_t last_leader_heartbeat_ms_;
    
    std::map<uint8_t, SharedTarget> shared_targets_;
    
    FormationType current_formation_;
    Position2D formation_reference_;
    std::array<FormationSlot, SWARM_SIZE> formation_slots_;
    
    TargetCallback target_callback_;
    CommandCallback command_callback_;
    
    uint32_t command_sequence_;
    
    // İç metodlar
    void performLeaderElection();
    void checkMemberTimeouts();
    void updateFormationSlots();
    
    std::map<uint8_t, uint8_t> hungarianAssignment(
        const std::vector<uint8_t>& attackers,
        const std::vector<uint8_t>& targets) const;
    
    float calculateAssignmentCost(uint8_t member_id, uint8_t target_id) const;
    
    uint64_t getCurrentTimeMs() const;
};

// ============================================================================
// Lider Skor Hesaplama İmplementasyonu
// ============================================================================

inline float SwarmMember::calculateLeaderScore() const {
    float score = 0.0f;
    
    // Sensör kapasitesi (w=0.30)
    if (sensors_operational) {
        score += 100.0f * 0.30f;
    }
    
    // İletişim kalitesi (w=0.25)
    if (comms_operational) {
        score += 100.0f * 0.25f;
    }
    
    // Kaynak durumu (w=0.20)
    score += ((fuel_percent + battery_percent) / 2.0f) * 0.20f;
    
    // Pozisyon (w=0.15) - Basitleştirilmiş
    score += 50.0f * 0.15f;
    
    // Araç ID tie-breaker (w=0.10)
    // Düşük ID tercih edilir
    score += (6 - id) * 20.0f * 0.10f;
    
    return score;
}

// ============================================================================
// Yardımcı Fonksiyonlar
// ============================================================================

/**
 * @brief Rol ismini string olarak döndür
 */
inline const char* roleToString(SwarmRole role) {
    switch (role) {
        case SwarmRole::LEADER: return "LEADER";
        case SwarmRole::ATTACKER: return "ATTACKER";
        case SwarmRole::SCOUT: return "SCOUT";
        case SwarmRole::DECOY: return "DECOY";
        case SwarmRole::RELAY: return "RELAY";
        default: return "UNKNOWN";
    }
}

/**
 * @brief Formasyon ismini string olarak döndür
 */
inline const char* formationToString(FormationType formation) {
    switch (formation) {
        case FormationType::CRUISE: return "CRUISE";
        case FormationType::SEARCH: return "SEARCH";
        case FormationType::ATTACK: return "ATTACK";
        case FormationType::MULTI_TARGET: return "MULTI_TARGET";
        case FormationType::RETREAT: return "RETREAT";
        default: return "UNKNOWN";
    }
}

} // namespace kamikaze::swarm
