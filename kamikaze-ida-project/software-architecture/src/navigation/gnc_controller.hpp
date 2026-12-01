/**
 * @file gnc_controller.hpp
 * @brief Kamikaze IDA - Navigasyon, Rehberlik ve Kontrol (GNC) Ana Kontrolcü
 * @version 1.0
 * @date 2026-12
 * 
 * Bu dosya, insansız su üstü aracının navigasyon ve kontrol sisteminin
 * ana sınıflarını ve arayüzlerini tanımlar.
 */

#pragma once

#include <cstdint>
#include <memory>
#include <vector>
#include <array>
#include <optional>
#include <Eigen/Dense>

namespace kamikaze::navigation {

/**
 * @brief Araç durum bilgisi
 */
struct VehicleState {
    double latitude;      ///< Enlem (derece, WGS84)
    double longitude;     ///< Boylam (derece, WGS84)
    double altitude;      ///< Yükseklik (metre, MSL) - USV için 0
    double heading;       ///< Baş açısı (radyan, kuzeyden saat yönünde)
    double speed;         ///< Toplam hız (m/s)
    double roll;          ///< Yalpa açısı (radyan)
    double pitch;         ///< Yunuslama açısı (radyan)
    double yaw_rate;      ///< Sapma açısal hızı (rad/s)
    
    Eigen::Vector3d velocity_ned;    ///< Hız vektörü (NED frame, m/s)
    Eigen::Vector3d acceleration;    ///< İvme vektörü (body frame, m/s²)
    
    uint64_t timestamp_ms;  ///< Unix timestamp (millisaniye)
    
    bool gps_valid;         ///< GPS verisi geçerli mi
    bool ins_valid;         ///< INS verisi geçerli mi
    uint8_t gps_satellites; ///< Görülen GPS uydu sayısı
    float hdop;             ///< Yatay hassasiyet değeri
};

/**
 * @brief Waypoint tanımı
 */
struct Waypoint {
    double latitude;      ///< Hedef enlem
    double longitude;     ///< Hedef boylam
    double altitude;      ///< Hedef yükseklik (USV için 0)
    double speed;         ///< Hedef hız (m/s)
    double acceptance_radius; ///< Waypoint kabul yarıçapı (metre)
    
    enum class Type {
        NAVIGATE,         ///< Normal navigasyon
        LOITER,           ///< Bekleme/daire
        SEARCH,           ///< Arama paterni
        ATTACK,           ///< Saldırı noktası
        TERMINAL          ///< Terminal faz başlangıcı
    } type;
    
    std::optional<double> loiter_time;    ///< Bekleme süresi (saniye)
    std::optional<double> loiter_radius;  ///< Bekleme yarıçapı (metre)
};

/**
 * @brief Navigasyon modu
 */
enum class NavigationMode {
    MANUAL,           ///< Manuel uzaktan kumanda
    WAYPOINT,         ///< Waypoint navigasyonu
    LOITER,           ///< Sabit nokta bekleme
    TRACK,            ///< Hedef takibi
    TERMINAL,         ///< Terminal rehberlik
    RETURN_HOME,      ///< Eve dönüş
    EMERGENCY         ///< Acil durum modu
};

/**
 * @brief Kontrol çıktıları
 */
struct ControlOutput {
    double rudder;        ///< Dümen komutu (-1.0 ile 1.0 arası)
    double throttle;      ///< Gaz komutu (0.0 ile 1.0 arası)
    
    bool valid;           ///< Çıktı geçerli mi
    uint64_t timestamp;   ///< Çıktı zaman damgası
};

/**
 * @brief PID kontrolcü parametreleri
 */
struct PIDParams {
    double kp;            ///< Oransal kazanç
    double ki;            ///< İntegral kazanç
    double kd;            ///< Türev kazanç
    double integral_limit; ///< İntegral sınırı
    double output_limit;  ///< Çıktı sınırı
};

/**
 * @brief PID kontrolcü sınıfı
 */
class PIDController {
public:
    PIDController(const PIDParams& params);
    
    /**
     * @brief PID hesaplaması
     * @param error Hata değeri
     * @param dt Zaman adımı (saniye)
     * @return Kontrol çıktısı
     */
    double compute(double error, double dt);
    
    /**
     * @brief İntegral terimini sıfırla
     */
    void reset();
    
    /**
     * @brief Parametreleri güncelle
     */
    void setParams(const PIDParams& params);

private:
    PIDParams params_;
    double integral_;
    double prev_error_;
    bool first_run_;
};

/**
 * @brief Extended Kalman Filter (EKF) sensör füzyonu
 */
class EKFFilter {
public:
    static constexpr int STATE_DIM = 9;  // [x, y, z, vx, vy, vz, roll, pitch, yaw]
    
    using StateVector = Eigen::Matrix<double, STATE_DIM, 1>;
    using CovMatrix = Eigen::Matrix<double, STATE_DIM, STATE_DIM>;
    
    EKFFilter();
    
    /**
     * @brief Tahmin adımı
     * @param dt Zaman adımı
     * @param accel İvme ölçümü (body frame)
     * @param gyro Açısal hız ölçümü
     */
    void predict(double dt, 
                 const Eigen::Vector3d& accel,
                 const Eigen::Vector3d& gyro);
    
    /**
     * @brief GPS güncelleme
     * @param lat Enlem
     * @param lon Boylam
     * @param alt Yükseklik
     * @param vel_ned Hız (NED)
     */
    void updateGPS(double lat, double lon, double alt,
                   const Eigen::Vector3d& vel_ned);
    
    /**
     * @brief Manyetometre güncelleme
     * @param heading Manyetik baş açısı
     */
    void updateMag(double heading);
    
    /**
     * @brief Mevcut durum tahmini
     */
    VehicleState getState() const;
    
    /**
     * @brief Kovaryans matrisi
     */
    CovMatrix getCovariance() const;

private:
    StateVector x_;           // Durum vektörü
    CovMatrix P_;             // Kovaryans matrisi
    CovMatrix Q_;             // Proses gürültüsü
    
    Eigen::Vector3d origin_;  // NED orijin (ilk GPS pozisyonu)
    bool origin_set_;
    
    void initializeOrigin(double lat, double lon, double alt);
    Eigen::Vector3d gpsToNED(double lat, double lon, double alt) const;
};

/**
 * @brief Ana GNC kontrolcü sınıfı
 */
class GNCController {
public:
    /**
     * @brief Constructor
     * @param update_rate Kontrol döngüsü frekansı (Hz)
     */
    explicit GNCController(double update_rate = 100.0);
    ~GNCController();
    
    // Kopyalama engellendi
    GNCController(const GNCController&) = delete;
    GNCController& operator=(const GNCController&) = delete;
    
    /**
     * @brief Ana kontrol döngüsü güncelleme
     * @param dt Zaman adımı (saniye)
     */
    void update(double dt);
    
    /**
     * @brief Navigasyon modunu ayarla
     * @param mode Yeni mod
     */
    void setMode(NavigationMode mode);
    
    /**
     * @brief Mevcut navigasyon modu
     */
    NavigationMode getMode() const { return current_mode_; }
    
    /**
     * @brief Misyon waypoint'lerini yükle
     * @param waypoints Waypoint listesi
     */
    void loadMission(const std::vector<Waypoint>& waypoints);
    
    /**
     * @brief Hedef pozisyon ayarla (track modu için)
     * @param lat Hedef enlem
     * @param lon Hedef boylam
     */
    void setTargetPosition(double lat, double lon);
    
    /**
     * @brief Manuel kontrol komutları
     * @param rudder Dümen komutu (-1 ile 1)
     * @param throttle Gaz komutu (0 ile 1)
     */
    void setManualControl(double rudder, double throttle);
    
    /**
     * @brief Mevcut araç durumu
     */
    VehicleState getState() const { return current_state_; }
    
    /**
     * @brief Kontrol çıktıları
     */
    ControlOutput getControlOutput() const { return control_output_; }
    
    /**
     * @brief Mevcut waypoint indeksi
     */
    size_t getCurrentWaypointIndex() const { return current_wp_index_; }
    
    /**
     * @brief Hedefe kalan mesafe (metre)
     */
    double getDistanceToTarget() const;
    
    /**
     * @brief Cross-track hatası (metre)
     */
    double getCrossTrackError() const;
    
    // Sensör girişleri
    void inputGPS(double lat, double lon, double alt,
                  double vn, double ve, double vd,
                  uint8_t satellites, float hdop);
    void inputIMU(const Eigen::Vector3d& accel,
                  const Eigen::Vector3d& gyro,
                  uint64_t timestamp);
    void inputCompass(double heading);

private:
    double update_rate_;
    NavigationMode current_mode_;
    
    std::unique_ptr<EKFFilter> ekf_;
    
    PIDController heading_pid_;
    PIDController speed_pid_;
    PIDController cross_track_pid_;
    
    VehicleState current_state_;
    ControlOutput control_output_;
    
    std::vector<Waypoint> mission_;
    size_t current_wp_index_;
    
    struct ManualInput {
        double rudder;
        double throttle;
        uint64_t timestamp;
    } manual_input_;
    
    struct TargetState {
        double latitude;
        double longitude;
        bool valid;
    } target_;
    
    // İç metodlar
    void updateWaypointNavigation(double dt);
    void updateLoiter(double dt);
    void updateTrack(double dt);
    void updateEmergency(double dt);
    
    double calculateBearingTo(double lat, double lon) const;
    double calculateDistanceTo(double lat, double lon) const;
    double calculateCrossTrackError() const;
    
    bool isWaypointReached() const;
    void advanceWaypoint();
    
    void computeControlOutputs(double heading_error,
                               double speed_error,
                               double cross_track_error,
                               double dt);
};

} // namespace kamikaze::navigation
