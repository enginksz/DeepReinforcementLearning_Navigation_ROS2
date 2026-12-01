/**
 * @file swarm_coordinator.cpp
 * @brief Kamikaze IDA - Sürü Koordinasyon Sistemi İmplementasyonu
 * @version 1.0
 * @date 2026-12
 */

#include "swarm_coordinator.hpp"
#include <algorithm>
#include <numeric>
#include <limits>
#include <cmath>

namespace kamikaze::swarm {

// ============================================================================
// Constructor / Destructor
// ============================================================================

SwarmCoordinator::SwarmCoordinator(uint8_t own_id)
    : own_id_(own_id)
    , own_role_(SwarmRole::ATTACKER)  // Varsayılan rol
    , current_leader_id_(std::nullopt)
    , last_leader_heartbeat_ms_(0)
    , current_formation_(FormationType::CRUISE)
    , formation_reference_({0.0, 0.0})
    , command_sequence_(0) {
    
    // Başlangıç rollerini ID'ye göre ata
    switch (own_id_) {
        case 1: own_role_ = SwarmRole::LEADER; break;
        case 2: own_role_ = SwarmRole::ATTACKER; break;
        case 3: own_role_ = SwarmRole::ATTACKER; break;
        case 4: own_role_ = SwarmRole::ATTACKER; break;
        case 5: own_role_ = SwarmRole::RELAY; break;
        default: own_role_ = SwarmRole::ATTACKER; break;
    }
    
    // Varsayılan formasyon slot'larını yükle
    formation_slots_ = FormationTemplates::getCruiseFormation();
}

SwarmCoordinator::~SwarmCoordinator() = default;

// ============================================================================
// Ana Güncelleme
// ============================================================================

void SwarmCoordinator::update(double dt) {
    uint64_t now = getCurrentTimeMs();
    
    // 1. Üye timeout kontrolü
    checkMemberTimeouts();
    
    // 2. Lider kontrolü
    if (current_leader_id_.has_value()) {
        // Lider heartbeat timeout kontrolü
        if (now - last_leader_heartbeat_ms_ > LEADER_TIMEOUT_S * 1000) {
            current_leader_id_ = std::nullopt;
            performLeaderElection();
        }
    } else {
        // Lider yok, seçim yap
        performLeaderElection();
    }
    
    // 3. Formasyon pozisyonları güncelle (lider değiştiyse)
    updateFormationSlots();
    
    // 4. Lider isek, hedef tahsisi kontrol
    if (isLeader() && !shared_targets_.empty()) {
        // Tahsis edilmemiş hedef var mı?
        bool unassigned_exists = false;
        for (const auto& [id, target] : shared_targets_) {
            if (!target.engaged_by.has_value()) {
                unassigned_exists = true;
                break;
            }
        }
        if (unassigned_exists) {
            allocateTargets();
        }
    }
}

// ============================================================================
// Üye Yönetimi
// ============================================================================

void SwarmCoordinator::updateOwnState(const SwarmMember& state) {
    own_state_ = state;
    own_state_.id = own_id_;
    own_state_.role = own_role_;
    own_state_.last_update_ms = getCurrentTimeMs();
}

void SwarmCoordinator::processHeartbeat(const SwarmMember& member) {
    if (member.id < 1 || member.id > SWARM_SIZE) {
        return;  // Geçersiz ID
    }
    
    uint64_t now = getCurrentTimeMs();
    
    // Üye bilgisini güncelle
    size_t idx = member.id - 1;
    members_[idx] = member;
    members_[idx]->last_heartbeat_ms = now;
    
    // Lider heartbeat'i ise
    if (current_leader_id_.has_value() && member.id == *current_leader_id_) {
        last_leader_heartbeat_ms_ = now;
    }
}

std::vector<SwarmMember> SwarmCoordinator::getActiveMembers() const {
    std::vector<SwarmMember> active;
    
    for (const auto& member : members_) {
        if (member.has_value() && member->isActive()) {
            active.push_back(*member);
        }
    }
    
    // Kendimizi de ekle
    if (own_state_.isActive()) {
        active.push_back(own_state_);
    }
    
    return active;
}

std::optional<SwarmMember> SwarmCoordinator::getMember(uint8_t id) const {
    if (id == own_id_) {
        return own_state_;
    }
    
    if (id >= 1 && id <= SWARM_SIZE) {
        return members_[id - 1];
    }
    
    return std::nullopt;
}

size_t SwarmCoordinator::getActiveMemberCount() const {
    size_t count = own_state_.isActive() ? 1 : 0;
    
    for (const auto& member : members_) {
        if (member.has_value() && member->isActive()) {
            count++;
        }
    }
    
    return count;
}

// ============================================================================
// Liderlik
// ============================================================================

void SwarmCoordinator::performLeaderElection() {
    float best_score = -1.0f;
    uint8_t best_id = 0;
    
    // Kendimizin skorunu hesapla
    float own_score = own_state_.calculateLeaderScore();
    if (own_state_.isActive() && own_score > best_score) {
        best_score = own_score;
        best_id = own_id_;
    }
    
    // Diğer üyelerin skorlarını kontrol et
    for (const auto& member : members_) {
        if (member.has_value() && member->isActive()) {
            float score = member->calculateLeaderScore();
            if (score > best_score) {
                best_score = score;
                best_id = member->id;
            }
        }
    }
    
    if (best_id > 0) {
        current_leader_id_ = best_id;
        last_leader_heartbeat_ms_ = getCurrentTimeMs();
        
        // Eğer biz lider seçildiysek
        if (best_id == own_id_) {
            own_role_ = SwarmRole::LEADER;
        }
    }
}

void SwarmCoordinator::forceLeaderElection() {
    current_leader_id_ = std::nullopt;
    performLeaderElection();
}

// ============================================================================
// Hedef Yönetimi
// ============================================================================

void SwarmCoordinator::shareTarget(const SharedTarget& target) {
    shared_targets_[target.target_id] = target;
    
    // Callback tetikle
    if (target_callback_) {
        target_callback_(target);
    }
}

void SwarmCoordinator::updateTarget(uint8_t target_id, const Position2D& pos,
                                    const Eigen::Vector2d& vel) {
    auto it = shared_targets_.find(target_id);
    if (it != shared_targets_.end()) {
        it->second.position = pos;
        it->second.velocity = vel;
        it->second.last_update_ms = getCurrentTimeMs();
    }
}

std::vector<SharedTarget> SwarmCoordinator::getSharedTargets() const {
    std::vector<SharedTarget> targets;
    for (const auto& [id, target] : shared_targets_) {
        targets.push_back(target);
    }
    return targets;
}

void SwarmCoordinator::allocateTargets() {
    if (!isLeader()) {
        return;  // Sadece lider tahsis yapabilir
    }
    
    // Saldırıcı araçları topla
    std::vector<uint8_t> attackers;
    for (const auto& member : members_) {
        if (member.has_value() && member->isActive() &&
            (member->role == SwarmRole::ATTACKER || member->role == SwarmRole::LEADER)) {
            if (!member->assigned_target.has_value()) {
                attackers.push_back(member->id);
            }
        }
    }
    
    // Kendimizi de ekle
    if ((own_role_ == SwarmRole::ATTACKER || own_role_ == SwarmRole::LEADER) &&
        own_state_.isActive() && !own_state_.assigned_target.has_value()) {
        attackers.push_back(own_id_);
    }
    
    if (attackers.empty()) {
        return;
    }
    
    // Tahsis edilmemiş hedefleri topla
    std::vector<uint8_t> targets;
    for (const auto& [id, target] : shared_targets_) {
        if (!target.engaged_by.has_value()) {
            targets.push_back(id);
        }
    }
    
    if (targets.empty()) {
        return;
    }
    
    // Hungarian algoritması ile optimal tahsis
    auto assignment = hungarianAssignment(attackers, targets);
    
    // Tahsisleri uygula (komut gönder)
    for (const auto& [member_id, target_id] : assignment) {
        SwarmCommand cmd;
        cmd.type = SwarmCommand::Type::ASSIGN_TARGET;
        cmd.source_id = own_id_;
        cmd.target_member_id = member_id;
        cmd.data.target_assign.member_id = member_id;
        cmd.data.target_assign.target_id = target_id;
        cmd.timestamp_ms = getCurrentTimeMs();
        cmd.sequence_num = ++command_sequence_;
        
        sendCommand(cmd);
        
        // Hedefi güncelle
        if (shared_targets_.count(target_id)) {
            shared_targets_[target_id].engaged_by = member_id;
        }
    }
}

std::optional<SharedTarget> SwarmCoordinator::getAssignedTarget() const {
    if (!own_state_.assigned_target.has_value()) {
        return std::nullopt;
    }
    
    auto it = shared_targets_.find(*own_state_.assigned_target);
    if (it != shared_targets_.end()) {
        return it->second;
    }
    
    return std::nullopt;
}

// ============================================================================
// Formasyon
// ============================================================================

void SwarmCoordinator::setFormation(FormationType formation) {
    current_formation_ = formation;
    
    switch (formation) {
        case FormationType::CRUISE:
            formation_slots_ = FormationTemplates::getCruiseFormation();
            break;
        case FormationType::SEARCH:
            formation_slots_ = FormationTemplates::getSearchFormation();
            break;
        case FormationType::ATTACK:
            formation_slots_ = FormationTemplates::getAttackFormation();
            break;
        default:
            formation_slots_ = FormationTemplates::getCruiseFormation();
            break;
    }
    
    // Lider isek, formasyon değişikliği komutu gönder
    if (isLeader()) {
        SwarmCommand cmd;
        cmd.type = SwarmCommand::Type::CHANGE_FORMATION;
        cmd.source_id = own_id_;
        cmd.target_member_id = 0;  // Tüm sürü
        cmd.data.new_formation = formation;
        cmd.timestamp_ms = getCurrentTimeMs();
        cmd.sequence_num = ++command_sequence_;
        
        sendCommand(cmd);
    }
}

Position2D SwarmCoordinator::getFormationPosition() const {
    // Bu araç için slot'u bul
    for (const auto& slot : formation_slots_) {
        if (slot.member_id == own_id_) {
            // Offset'i referans noktasına ekle
            Position2D target_pos;
            target_pos.north = formation_reference_.north + slot.offset.north;
            target_pos.east = formation_reference_.east + slot.offset.east;
            return target_pos;
        }
    }
    
    // Slot bulunamadı, referans noktasını döndür
    return formation_reference_;
}

void SwarmCoordinator::setFormationReference(const Position2D& ref) {
    formation_reference_ = ref;
}

void SwarmCoordinator::updateFormationSlots() {
    // Lider değiştiyse formasyon referansını güncelle
    if (current_leader_id_.has_value()) {
        auto leader = getMember(*current_leader_id_);
        if (leader.has_value()) {
            // Lider pozisyonunu merkez olarak kullanma seçeneği
            // formation_reference_ = leader->position;
        }
    }
}

// ============================================================================
// Çarpışma Önleme
// ============================================================================

bool SwarmCoordinator::checkCollisionRisk(const Position2D& planned_pos) const {
    for (const auto& member : members_) {
        if (member.has_value() && member->isActive() && member->id != own_id_) {
            double dist = planned_pos.distanceTo(member->position);
            if (dist < MIN_SEPARATION_M) {
                return true;  // Çarpışma riski var
            }
        }
    }
    return false;
}

Eigen::Vector2d SwarmCoordinator::computeSafeVelocity(
    const Eigen::Vector2d& desired_vel) const {
    
    Eigen::Vector2d safe_vel = desired_vel;
    
    for (const auto& member : members_) {
        if (!member.has_value() || !member->isActive() || member->id == own_id_) {
            continue;
        }
        
        // Göreli pozisyon ve hız
        Eigen::Vector2d rel_pos(
            member->position.north - own_state_.position.north,
            member->position.east - own_state_.position.east
        );
        
        double dist = rel_pos.norm();
        
        if (dist < SAFE_ZONE_M) {
            // Velocity Obstacle yöntemi (basitleştirilmiş)
            Eigen::Vector2d rel_vel = desired_vel - member->velocity;
            
            // Çarpışma yönündeki hız bileşenini azalt
            Eigen::Vector2d dir = rel_pos.normalized();
            double vel_toward = rel_vel.dot(dir);
            
            if (vel_toward > 0) {
                // Yaklaşıyoruz, bu bileşeni azalt
                double factor = (dist - MIN_SEPARATION_M) / (SAFE_ZONE_M - MIN_SEPARATION_M);
                factor = std::max(0.0, std::min(1.0, factor));
                
                safe_vel -= (1.0 - factor) * vel_toward * dir;
            }
        }
    }
    
    return safe_vel;
}

// ============================================================================
// Komutlar
// ============================================================================

bool SwarmCoordinator::sendCommand(const SwarmCommand& cmd) {
    // Sadece lider komut gönderebilir (bazı istisnalar hariç)
    if (cmd.type != SwarmCommand::Type::ABORT && !isLeader()) {
        return false;
    }
    
    // Callback ile komutu ilet (mesh network'e gönderilecek)
    if (command_callback_) {
        command_callback_(cmd);
    }
    
    // Kendi komutlarımızı da işle
    if (cmd.target_member_id == 0 || cmd.target_member_id == own_id_) {
        processCommand(cmd);
    }
    
    return true;
}

void SwarmCoordinator::processCommand(const SwarmCommand& cmd) {
    switch (cmd.type) {
        case SwarmCommand::Type::CHANGE_FORMATION:
            setFormation(cmd.data.new_formation);
            break;
            
        case SwarmCommand::Type::ASSIGN_TARGET:
            if (cmd.data.target_assign.member_id == own_id_) {
                own_state_.assigned_target = cmd.data.target_assign.target_id;
                own_state_.current_task = TaskType::ATTACK;
            }
            break;
            
        case SwarmCommand::Type::CHANGE_ROLE:
            if (cmd.target_member_id == own_id_) {
                own_role_ = cmd.data.new_role;
            }
            break;
            
        case SwarmCommand::Type::ABORT:
            // Abort komutu - tüm görevleri iptal et
            own_state_.assigned_target = std::nullopt;
            own_state_.current_task = TaskType::IDLE;
            break;
            
        case SwarmCommand::Type::ENGAGE_ALL:
            // Tüm araçlar atanmış hedeflerine saldırsın
            if (own_state_.assigned_target.has_value()) {
                own_state_.current_task = TaskType::ATTACK;
            }
            break;
            
        case SwarmCommand::Type::RETREAT:
            setFormation(FormationType::RETREAT);
            own_state_.current_task = TaskType::NAVIGATE;
            break;
    }
}

// ============================================================================
// Durum
// ============================================================================

SwarmCoordinator::SwarmHealth SwarmCoordinator::getSwarmHealth() const {
    SwarmHealth health;
    health.total_members = SWARM_SIZE;
    health.active_members = 0;
    health.degraded_members = 0;
    health.lost_members = 0;
    health.leader_active = false;
    
    // Kendimizi say
    if (own_state_.status == MemberStatus::ACTIVE) {
        health.active_members++;
    } else if (own_state_.status == MemberStatus::DEGRADED) {
        health.degraded_members++;
    }
    
    // Diğer üyeleri say
    for (const auto& member : members_) {
        if (!member.has_value()) {
            health.lost_members++;
            continue;
        }
        
        switch (member->status) {
            case MemberStatus::ACTIVE:
                health.active_members++;
                break;
            case MemberStatus::DEGRADED:
                health.degraded_members++;
                break;
            case MemberStatus::LOST_COMMS:
            case MemberStatus::DESTROYED:
                health.lost_members++;
                break;
            default:
                break;
        }
    }
    
    // Lider kontrolü
    if (current_leader_id_.has_value()) {
        auto leader = getMember(*current_leader_id_);
        health.leader_active = leader.has_value() && leader->isActive();
    }
    
    // Genel sağlık skoru
    health.overall_health = static_cast<float>(health.active_members) / 
                            static_cast<float>(health.total_members);
    
    return health;
}

// ============================================================================
// Yardımcı Metodlar
// ============================================================================

void SwarmCoordinator::checkMemberTimeouts() {
    uint64_t now = getCurrentTimeMs();
    constexpr uint64_t MEMBER_TIMEOUT_MS = 5000;  // 5 saniye
    
    for (auto& member : members_) {
        if (member.has_value() && member->isActive()) {
            if (now - member->last_heartbeat_ms > MEMBER_TIMEOUT_MS) {
                member->status = MemberStatus::LOST_COMMS;
            }
        }
    }
}

std::map<uint8_t, uint8_t> SwarmCoordinator::hungarianAssignment(
    const std::vector<uint8_t>& attackers,
    const std::vector<uint8_t>& targets) const {
    
    std::map<uint8_t, uint8_t> assignment;
    
    if (attackers.empty() || targets.empty()) {
        return assignment;
    }
    
    // Basitleştirilmiş greedy tahsis (tam Hungarian yerine)
    // Gerçek implementasyonda Kuhn-Munkres algoritması kullanılmalı
    
    std::vector<bool> target_assigned(targets.size(), false);
    
    for (uint8_t attacker_id : attackers) {
        float best_cost = std::numeric_limits<float>::max();
        int best_target_idx = -1;
        
        for (size_t i = 0; i < targets.size(); i++) {
            if (target_assigned[i]) continue;
            
            float cost = calculateAssignmentCost(attacker_id, targets[i]);
            if (cost < best_cost) {
                best_cost = cost;
                best_target_idx = static_cast<int>(i);
            }
        }
        
        if (best_target_idx >= 0) {
            assignment[attacker_id] = targets[best_target_idx];
            target_assigned[best_target_idx] = true;
        }
    }
    
    return assignment;
}

float SwarmCoordinator::calculateAssignmentCost(uint8_t member_id,
                                                 uint8_t target_id) const {
    auto member = getMember(member_id);
    auto target_it = shared_targets_.find(target_id);
    
    if (!member.has_value() || target_it == shared_targets_.end()) {
        return std::numeric_limits<float>::max();
    }
    
    const auto& target = target_it->second;
    
    // Mesafe maliyeti (w=0.35)
    double distance = member->position.distanceTo(target.position);
    float distance_cost = static_cast<float>(distance / 10000.0);  // Normalize
    
    // Tehdit maliyeti - düşük tehdit = yüksek maliyet (w=0.30)
    float threat_cost = 1.0f - target.threat_level;
    
    // Açı sapması maliyeti (w=0.20)
    double bearing = member->position.bearingTo(target.position);
    double angle_diff = std::abs(bearing - member->heading);
    if (angle_diff > M_PI) angle_diff = 2 * M_PI - angle_diff;
    float angle_cost = static_cast<float>(angle_diff / M_PI);
    
    // Yakıt maliyeti (w=0.15)
    float fuel_cost = 1.0f - (member->fuel_percent / 100.0f);
    
    return 0.35f * distance_cost +
           0.30f * threat_cost +
           0.20f * angle_cost +
           0.15f * fuel_cost;
}

uint64_t SwarmCoordinator::getCurrentTimeMs() const {
    auto now = std::chrono::steady_clock::now();
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        now.time_since_epoch()
    );
    return static_cast<uint64_t>(ms.count());
}

} // namespace kamikaze::swarm
