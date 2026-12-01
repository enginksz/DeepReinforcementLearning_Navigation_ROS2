/**
 * @file terminal_guidance.hpp
 * @brief Kamikaze IDA - Terminal Rehberlik Sistemi
 * @version 1.0
 * @date 2026-12
 * 
 * Terminal faz rehberlik algoritmaları:
 * - Proportional Navigation (PN)
 * - Augmented Proportional Navigation (APN)
 * - Optimal Guidance Law
 * - Predictive Guidance
 */

#pragma once

#include <cmath>
#include <memory>
#include <optional>
#include <Eigen/Dense>
#include "../navigation/gnc_controller.hpp"

namespace kamikaze::guidance {

/**
 * @brief Hedef durum bilgisi
 */
struct TargetState {
    Eigen::Vector2d position;      ///< NED koordinatları (metre)
    Eigen::Vector2d velocity;      ///< Hız vektörü (m/s)
    Eigen::Vector2d acceleration;  ///< İvme tahmini (m/s²)
    double heading;                ///< Baş açısı (radyan)
    double length;                 ///< Hedef uzunluğu (metre, opsiyonel)
    
    uint64_t last_update_ms;       ///< Son güncelleme zamanı
    float confidence;              ///< Güven seviyesi (0-1)
    bool is_maneuvering;           ///< Hedef manevra yapıyor mu
};

/**
 * @brief Rehberlik komutu çıktısı
 */
struct GuidanceCommand {
    double heading_rate;       ///< Dönüş hızı komutu (rad/s)
    double acceleration_cmd;   ///< İleri ivme komutu (m/s²)
    
    double time_to_impact;     ///< Tahmini çarpma zamanı (saniye)
    double miss_distance;      ///< Tahmini kaçırma mesafesi (metre)
    double range_to_target;    ///< Hedefe mesafe (metre)
    double closing_velocity;   ///< Kapanış hızı (m/s)
    
    Eigen::Vector2d predicted_impact_point;  ///< Tahmini çarpma noktası
    
    bool is_valid;             ///< Komut geçerli mi
    bool terminal_phase;       ///< Terminal fazda mı
    bool impact_imminent;      ///< Çarpma yakın mı (< 5 saniye)
};

/**
 * @brief Rehberlik yasası seçenekleri
 */
enum class GuidanceLaw {
    PURE_PURSUIT,              ///< Saf takip (basit)
    PROPORTIONAL_NAV,          ///< Oransal navigasyon (standart)
    AUGMENTED_PN,              ///< Artırılmış PN (manevralı hedefler)
    OPTIMAL_GUIDANCE,          ///< Optimal rehberlik yasası
    PREDICTIVE                 ///< Tahmine dayalı rehberlik
};

/**
 * @brief Terminal rehberlik yapılandırması
 */
struct GuidanceConfig {
    GuidanceLaw law = GuidanceLaw::PROPORTIONAL_NAV;
    
    double nav_constant = 4.0;         ///< Navigasyon sabiti (N), tipik: 3-5
    double min_engagement_range = 100.0; ///< Minimum angajman mesafesi (m)
    double max_turn_rate = 0.5;        ///< Maksimum dönüş hızı (rad/s)
    double max_acceleration = 15.0;    ///< Maksimum ivme (m/s²)
    
    double terminal_range = 500.0;     ///< Terminal faz başlangıç mesafesi (m)
    double impact_threshold = 5.0;     ///< Çarpma algılama eşiği (m)
    
    bool enable_impact_point_prediction = true;
    bool enable_target_maneuver_compensation = true;
    
    double prediction_horizon = 5.0;   ///< Tahmin ufku (saniye)
};

/**
 * @brief Terminal Rehberlik Ana Sınıfı
 * 
 * Bu sınıf, hedef gemiye terminal fazda yönlenme için gerekli
 * rehberlik hesaplamalarını yapar.
 */
class TerminalGuidance {
public:
    /**
     * @brief Constructor
     * @param config Yapılandırma parametreleri
     */
    explicit TerminalGuidance(const GuidanceConfig& config = GuidanceConfig());
    ~TerminalGuidance() = default;
    
    // Kopyalama engellendi (durum tutulduğu için)
    TerminalGuidance(const TerminalGuidance&) = delete;
    TerminalGuidance& operator=(const TerminalGuidance&) = delete;
    
    /**
     * @brief Terminal rehberlik hesaplaması
     * 
     * @param own_state Araç durumu
     * @param target Hedef durumu
     * @return Rehberlik komutu
     */
    GuidanceCommand compute(const navigation::VehicleState& own_state,
                           const TargetState& target);
    
    /**
     * @brief Rehberlik yasasını değiştir
     * @param law Yeni rehberlik yasası
     */
    void setGuidanceLaw(GuidanceLaw law);
    
    /**
     * @brief Mevcut rehberlik yasası
     */
    GuidanceLaw getGuidanceLaw() const { return config_.law; }
    
    /**
     * @brief Yapılandırma güncelle
     */
    void setConfig(const GuidanceConfig& config);
    
    /**
     * @brief Çarpma noktası tahmini
     * 
     * @param own_state Araç durumu
     * @param target Hedef durumu
     * @return Tahmini çarpma noktası (NED koordinatları)
     */
    Eigen::Vector2d predictImpactPoint(const navigation::VehicleState& own_state,
                                       const TargetState& target) const;
    
    /**
     * @brief Hedef manevra tespiti
     * 
     * Hedefin son hareketlerini analiz ederek manevra yapıp yapmadığını belirler.
     * 
     * @param target Hedef durumu
     * @return true eğer hedef manevra yapıyorsa
     */
    bool detectTargetManeuver(const TargetState& target) const;
    
    /**
     * @brief Angajman durumu kontrolü
     * 
     * @return true eğer terminal rehberlik aktifse
     */
    bool isEngaged() const { return engaged_; }
    
    /**
     * @brief Angajmanı başlat
     */
    void engage() { engaged_ = true; }
    
    /**
     * @brief Angajmanı iptal et
     */
    void disengage() { engaged_ = false; }

private:
    GuidanceConfig config_;
    bool engaged_ = false;
    
    // Önceki durum (türev hesaplamaları için)
    std::optional<double> prev_los_angle_;
    std::optional<uint64_t> prev_timestamp_;
    
    // Hedef manevra geçmişi
    static constexpr size_t MANEUVER_HISTORY_SIZE = 10;
    std::array<Eigen::Vector2d, MANEUVER_HISTORY_SIZE> target_accel_history_;
    size_t history_index_ = 0;
    
    /**
     * @brief Saf Takip (Pure Pursuit)
     * 
     * En basit rehberlik: doğrudan hedefe yönel.
     * Manevralı hedeflere karşı etkisiz.
     */
    GuidanceCommand purePursuit(const Eigen::Vector2d& relative_pos,
                                double own_heading,
                                double own_speed);
    
    /**
     * @brief Oransal Navigasyon (Proportional Navigation)
     * 
     * Klasik PN yasası:
     * a_cmd = N * Vc * (dλ/dt)
     * 
     * N: Navigasyon sabiti (tipik 3-5)
     * Vc: Kapanış hızı
     * dλ/dt: LOS (Line of Sight) açısal hızı
     * 
     * Sabit hızlı veya düşük manevralı hedeflere karşı etkili.
     */
    GuidanceCommand proportionalNavigation(const Eigen::Vector2d& relative_pos,
                                           const Eigen::Vector2d& relative_vel,
                                           double own_speed);
    
    /**
     * @brief Artırılmış Oransal Navigasyon (Augmented PN)
     * 
     * APN yasası:
     * a_cmd = N * Vc * (dλ/dt) + (N/2) * a_target_normal
     * 
     * Hedef ivmesini kompanze ederek manevralı hedeflere
     * karşı daha etkili.
     */
    GuidanceCommand augmentedPN(const Eigen::Vector2d& relative_pos,
                                const Eigen::Vector2d& relative_vel,
                                const Eigen::Vector2d& target_accel,
                                double own_speed);
    
    /**
     * @brief Optimal Rehberlik Yasası
     * 
     * Zaman-enerji optimal kontrol:
     * a_cmd = -3*Vc²/R * (θ - θ_f) - 2*Vc*θ_dot
     * 
     * Zero-effort miss (ZEM) minimizasyonu.
     */
    GuidanceCommand optimalGuidance(const Eigen::Vector2d& relative_pos,
                                    const Eigen::Vector2d& relative_vel,
                                    double own_speed);
    
    /**
     * @brief Tahmine Dayalı Rehberlik
     * 
     * Hedefin gelecek konumunu tahmin ederek çarpma noktasına yönelik.
     */
    GuidanceCommand predictiveGuidance(const Eigen::Vector2d& relative_pos,
                                       const Eigen::Vector2d& relative_vel,
                                       const Eigen::Vector2d& target_accel,
                                       double own_speed);
    
    // Yardımcı hesaplamalar
    
    /**
     * @brief LOS (Line of Sight) açısı
     * @param relative_pos Göreli pozisyon vektörü
     * @return LOS açısı (radyan)
     */
    double calculateLOSAngle(const Eigen::Vector2d& relative_pos) const;
    
    /**
     * @brief LOS açısal hızı
     * @param relative_pos Göreli pozisyon
     * @param relative_vel Göreli hız
     * @return LOS açısal hızı (rad/s)
     */
    double calculateLOSRate(const Eigen::Vector2d& relative_pos,
                           const Eigen::Vector2d& relative_vel) const;
    
    /**
     * @brief Kapanış hızı (closing velocity)
     * @param relative_pos Göreli pozisyon
     * @param relative_vel Göreli hız
     * @return Kapanış hızı (m/s, pozitif = yaklaşma)
     */
    double calculateClosingVelocity(const Eigen::Vector2d& relative_pos,
                                    const Eigen::Vector2d& relative_vel) const;
    
    /**
     * @brief Zero-Effort Miss (ZEM) hesaplama
     * Mevcut durumda komut verilmezse kaçırma mesafesi
     */
    double calculateZEM(const Eigen::Vector2d& relative_pos,
                        const Eigen::Vector2d& relative_vel,
                        double time_to_go) const;
    
    /**
     * @brief Lateral ivmeyi dönüş hızına çevir
     */
    double lateralAccelToTurnRate(double lateral_accel, double speed) const;
    
    /**
     * @brief Çarpma zamanı tahmini
     */
    double estimateTimeToImpact(double range, double closing_vel) const;
    
    /**
     * @brief Araç durumunu NED pozisyona çevir
     */
    Eigen::Vector2d stateToNED(const navigation::VehicleState& state) const;
};

// ============================================================================
// Inline Implementasyonlar
// ============================================================================

inline double TerminalGuidance::calculateLOSAngle(
    const Eigen::Vector2d& relative_pos) const {
    return std::atan2(relative_pos.y(), relative_pos.x());
}

inline double TerminalGuidance::calculateLOSRate(
    const Eigen::Vector2d& relative_pos,
    const Eigen::Vector2d& relative_vel) const {
    
    double range = relative_pos.norm();
    if (range < 1.0) return 0.0;  // Sıfıra bölme koruması
    
    // LOS birim vektörü ve dik vektör
    Eigen::Vector2d los_unit = relative_pos.normalized();
    Eigen::Vector2d los_perp(-los_unit.y(), los_unit.x());
    
    // Dik hız bileşeni / mesafe = açısal hız
    double vel_perp = relative_vel.dot(los_perp);
    return vel_perp / range;
}

inline double TerminalGuidance::calculateClosingVelocity(
    const Eigen::Vector2d& relative_pos,
    const Eigen::Vector2d& relative_vel) const {
    
    if (relative_pos.norm() < 1.0) return 0.0;
    
    Eigen::Vector2d los_unit = relative_pos.normalized();
    // Negatif çünkü uzaklaşma pozitif, yaklaşma negatif relative_vel'de
    return -relative_vel.dot(los_unit);
}

inline double TerminalGuidance::estimateTimeToImpact(
    double range, double closing_vel) const {
    
    if (closing_vel <= 0.0) {
        return std::numeric_limits<double>::infinity();  // Uzaklaşıyor
    }
    return range / closing_vel;
}

inline double TerminalGuidance::lateralAccelToTurnRate(
    double lateral_accel, double speed) const {
    
    if (speed < 1.0) speed = 1.0;  // Minimum hız
    
    double turn_rate = lateral_accel / speed;
    return std::clamp(turn_rate, -config_.max_turn_rate, config_.max_turn_rate);
}

inline double TerminalGuidance::calculateZEM(
    const Eigen::Vector2d& relative_pos,
    const Eigen::Vector2d& relative_vel,
    double time_to_go) const {
    
    // ZEM = y + vy * tgo (basitleştirilmiş 2D)
    Eigen::Vector2d los_unit = relative_pos.normalized();
    Eigen::Vector2d los_perp(-los_unit.y(), los_unit.x());
    
    double y = relative_pos.dot(los_perp);  // Lateral offset
    double vy = relative_vel.dot(los_perp); // Lateral velocity
    
    return y + vy * time_to_go;
}

} // namespace kamikaze::guidance
