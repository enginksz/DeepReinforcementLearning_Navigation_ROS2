/**
 * @file mavlink_handler.hpp
 * @brief Kamikaze IDA - MAVLink İletişim Protokolü İşleyici
 * @version 1.0
 * @date 2026-12
 * 
 * MAVLink v2 protokolü üzerinden GCS ile iletişim.
 * Özel mesaj tipleri ve STANAG 4586 uyumluluğu.
 */

#pragma once

#include <cstdint>
#include <queue>
#include <mutex>
#include <memory>
#include <functional>
#include <array>
#include <optional>

namespace kamikaze::comms {

// ============================================================================
// MAVLink Mesaj Yapıları
// ============================================================================

/**
 * @brief MAVLink mesaj başlığı (v2)
 */
#pragma pack(push, 1)
struct MAVLinkHeader {
    uint8_t magic;           ///< Başlangıç bayrağı (0xFD for v2)
    uint8_t len;             ///< Payload uzunluğu
    uint8_t incompat_flags;  ///< Uyumsuzluk bayrakları
    uint8_t compat_flags;    ///< Uyumluluk bayrakları
    uint8_t seq;             ///< Paket sıra numarası
    uint8_t sysid;           ///< Sistem ID
    uint8_t compid;          ///< Bileşen ID
    uint32_t msgid : 24;     ///< Mesaj ID (24-bit)
};
#pragma pack(pop)

static constexpr uint8_t MAVLINK_STX_V2 = 0xFD;
static constexpr size_t MAVLINK_MAX_PAYLOAD = 255;
static constexpr size_t MAVLINK_HEADER_SIZE = sizeof(MAVLinkHeader);
static constexpr size_t MAVLINK_CHECKSUM_SIZE = 2;
static constexpr size_t MAVLINK_SIGNATURE_SIZE = 13;

// ============================================================================
// Özel Mesaj ID'leri (MAVLink reserved: 180-229)
// ============================================================================

enum class CustomMessageId : uint32_t {
    MSG_TARGET_DESIGNATION = 180,   ///< Hedef atama
    MSG_ENGAGEMENT_STATUS = 181,    ///< Angajman durumu
    MSG_TERMINAL_GUIDANCE = 182,    ///< Terminal rehberlik verileri
    MSG_SWARM_COORDINATION = 183,   ///< Sürü koordinasyonu
    MSG_THREAT_ALERT = 184,         ///< Tehdit uyarısı
    MSG_WEAPON_STATUS = 185,        ///< Silah sistemi durumu
    MSG_SELF_DESTRUCT = 186,        ///< Self-destruct komutu
};

// ============================================================================
// Özel Mesaj Payload'ları
// ============================================================================

/**
 * @brief Hedef atama mesajı
 */
#pragma pack(push, 1)
struct TargetDesignation {
    uint8_t target_id;       ///< Hedef tanımlayıcı
    float latitude;          ///< Enlem (derece)
    float longitude;         ///< Boylam (derece)
    float altitude;          ///< Yükseklik (metre, USV için 0)
    float speed;             ///< Hedef hızı (m/s)
    float heading;           ///< Hedef rotası (derece)
    uint8_t target_type;     ///< Hedef tipi (ShipClass)
    uint8_t priority;        ///< Öncelik (1-10, 10 en yüksek)
    uint8_t command;         ///< Komut (0: Track, 1: Engage, 2: Abort)
    uint32_t timestamp;      ///< Zaman damgası (ms)
};
#pragma pack(pop)

/**
 * @brief Angajman durumu mesajı
 */
#pragma pack(push, 1)
struct EngagementStatus {
    uint8_t vehicle_id;          ///< Araç ID
    uint8_t target_id;           ///< Hedef ID
    uint8_t status;              ///< Durum enum
    float range_to_target;       ///< Hedefe mesafe (m)
    float bearing_to_target;     ///< Hedefe kerteriz (derece)
    float time_to_impact;        ///< Tahmini çarpma süresi (s)
    float closing_velocity;      ///< Kapanış hızı (m/s)
    float confidence;            ///< Güven seviyesi (0-1)
    uint8_t guidance_mode;       ///< Rehberlik modu
};
#pragma pack(pop)

/**
 * @brief Angajman durum enum
 */
enum class EngagementState : uint8_t {
    IDLE = 0,            ///< Boşta
    SEARCHING = 1,       ///< Hedef arıyor
    TRACKING = 2,        ///< Hedef takibi
    APPROACHING = 3,     ///< Yaklaşma
    TERMINAL = 4,        ///< Terminal faz
    IMPACT = 5,          ///< Çarpma
    ABORTED = 6,         ///< İptal edildi
    LOST_TRACK = 7       ///< Hedef kaybedildi
};

/**
 * @brief Silah durumu mesajı
 */
#pragma pack(push, 1)
struct WeaponStatus {
    uint8_t armed_state;         ///< Silahlanma durumu
    uint8_t fuze_status;         ///< Fünye durumu
    uint8_t safety_interlocks;   ///< Güvenlik kilitleri (bitmap)
    float warhead_temp;          ///< Savaş başlığı sıcaklığı (°C)
    uint8_t battery_percent;     ///< Batarya yüzdesi
    uint8_t self_test_result;    ///< Öz-test sonucu
};
#pragma pack(pop)

/**
 * @brief Silahlanma durumu enum
 */
enum class ArmedState : uint8_t {
    SAFE = 0,            ///< Güvenli (silahsız)
    ARMING = 1,          ///< Silahlanıyor
    ARMED = 2,           ///< Silahlanmış
    TERMINAL = 3,        ///< Terminal (dönüş yok)
    DETONATED = 4        ///< Patladı
};

/**
 * @brief Sürü koordinasyon mesajı
 */
#pragma pack(push, 1)
struct SwarmCoordination {
    uint8_t swarm_id;            ///< Sürü ID
    uint8_t member_id;           ///< Üye ID
    uint8_t member_count;        ///< Toplam üye sayısı
    uint8_t role;                ///< Rol (lider, takipçi, vb.)
    float latitude;              ///< Mevcut enlem
    float longitude;             ///< Mevcut boylam
    float heading;               ///< Mevcut rota
    float speed;                 ///< Mevcut hız
    uint8_t assigned_target;     ///< Atanmış hedef ID
    uint8_t status;              ///< Durum
};
#pragma pack(pop)

// ============================================================================
// Callback Tipleri
// ============================================================================

using TargetDesignationCallback = std::function<void(const TargetDesignation&)>;
using CommandCallback = std::function<void(uint16_t cmd_id, const uint8_t* params, size_t len)>;
using SwarmCallback = std::function<void(const SwarmCoordination&)>;

// ============================================================================
// MAVLink Handler Sınıfı
// ============================================================================

/**
 * @brief MAVLink protokol işleyici
 * 
 * GCS ile çift yönlü iletişimi yönetir.
 * Thread-safe kuyruk yapısı kullanır.
 */
class MAVLinkHandler {
public:
    /**
     * @brief Constructor
     * @param system_id Bu aracın sistem ID'si
     * @param component_id Bu aracın bileşen ID'si
     */
    MAVLinkHandler(uint8_t system_id, uint8_t component_id);
    ~MAVLinkHandler();
    
    // Kopyalama engellendi
    MAVLinkHandler(const MAVLinkHandler&) = delete;
    MAVLinkHandler& operator=(const MAVLinkHandler&) = delete;
    
    // ========================================================================
    // Mesaj Gönderme
    // ========================================================================
    
    /**
     * @brief Heartbeat mesajı gönder
     * @param system_status Sistem durumu
     * @return Başarılı mı
     */
    bool sendHeartbeat(uint8_t system_status);
    
    /**
     * @brief Pozisyon mesajı gönder
     * @param lat Enlem (derece)
     * @param lon Boylam (derece)
     * @param alt Yükseklik (metre)
     * @param vx Kuzey hızı (m/s)
     * @param vy Doğu hızı (m/s)
     * @param vz Aşağı hızı (m/s)
     * @param heading Baş açısı (derece)
     */
    bool sendPosition(double lat, double lon, double alt,
                     float vx, float vy, float vz, float heading);
    
    /**
     * @brief Hedef atama bilgisi gönder
     */
    bool sendTargetDesignation(const TargetDesignation& target);
    
    /**
     * @brief Angajman durumu gönder
     */
    bool sendEngagementStatus(const EngagementStatus& status);
    
    /**
     * @brief Silah durumu gönder
     */
    bool sendWeaponStatus(const WeaponStatus& status);
    
    /**
     * @brief Sürü koordinasyon mesajı gönder
     */
    bool sendSwarmCoordination(const SwarmCoordination& coord);
    
    /**
     * @brief Telemetri paketi gönder (toplu)
     */
    bool sendTelemetryBundle();
    
    // ========================================================================
    // Mesaj Alma ve İşleme
    // ========================================================================
    
    /**
     * @brief Gelen veriyi işle
     * @param buffer Veri tamponu
     * @param len Veri uzunluğu
     * @return İşlenen bayt sayısı
     */
    size_t parseIncoming(const uint8_t* buffer, size_t len);
    
    /**
     * @brief Kuyrukta bekleyen komut var mı
     */
    bool hasIncomingCommand() const;
    
    /**
     * @brief Sonraki komutu al
     * @return Komut verisi (opsiyonel)
     */
    std::optional<std::vector<uint8_t>> getNextCommand();
    
    // ========================================================================
    // Callback Kayıt
    // ========================================================================
    
    /**
     * @brief Hedef atama callback'i kaydet
     */
    void setTargetDesignationCallback(TargetDesignationCallback cb);
    
    /**
     * @brief Komut callback'i kaydet
     */
    void setCommandCallback(CommandCallback cb);
    
    /**
     * @brief Sürü callback'i kaydet
     */
    void setSwarmCallback(SwarmCallback cb);
    
    // ========================================================================
    // İstatistikler
    // ========================================================================
    
    struct Statistics {
        uint64_t packets_sent;
        uint64_t packets_received;
        uint64_t parse_errors;
        uint64_t checksum_errors;
        uint64_t sequence_errors;
        float packet_loss_rate;      ///< Son 100 paket için
    };
    
    /**
     * @brief İletişim istatistikleri
     */
    Statistics getStatistics() const;
    
    /**
     * @brief İstatistikleri sıfırla
     */
    void resetStatistics();
    
    // ========================================================================
    // Yapılandırma
    // ========================================================================
    
    /**
     * @brief Şifreleme etkinleştir
     * @param key 32-byte AES anahtarı
     */
    void enableEncryption(const std::array<uint8_t, 32>& key);
    
    /**
     * @brief Şifrelemeyi devre dışı bırak
     */
    void disableEncryption();
    
    /**
     * @brief Mesaj imzalama etkinleştir
     */
    void enableSigning(const std::array<uint8_t, 32>& secret);

private:
    uint8_t sys_id_;
    uint8_t comp_id_;
    uint8_t sequence_;
    
    std::queue<std::vector<uint8_t>> command_queue_;
    mutable std::mutex queue_mutex_;
    
    TargetDesignationCallback target_callback_;
    CommandCallback command_callback_;
    SwarmCallback swarm_callback_;
    
    Statistics stats_;
    
    bool encryption_enabled_ = false;
    std::array<uint8_t, 32> encryption_key_;
    
    bool signing_enabled_ = false;
    std::array<uint8_t, 32> signing_secret_;
    
    // Parse durumu
    enum class ParseState {
        IDLE,
        GOT_STX,
        GOT_LENGTH,
        GOT_PAYLOAD,
        GOT_CHECKSUM
    };
    ParseState parse_state_ = ParseState::IDLE;
    std::vector<uint8_t> parse_buffer_;
    
    // İç metodlar
    std::vector<uint8_t> buildPacket(uint32_t msg_id, 
                                     const uint8_t* payload, 
                                     size_t payload_len);
    uint16_t calculateChecksum(const uint8_t* data, size_t len, uint8_t crc_extra) const;
    bool validateChecksum(const std::vector<uint8_t>& packet) const;
    void processMessage(uint32_t msg_id, const uint8_t* payload, size_t len);
    
    void handleTargetDesignation(const uint8_t* payload, size_t len);
    void handleCommand(const uint8_t* payload, size_t len);
    void handleSwarmMessage(const uint8_t* payload, size_t len);
};

// ============================================================================
// Yardımcı Fonksiyonlar
// ============================================================================

/**
 * @brief CRC-16/MCRF4XX hesaplama (MAVLink checksum)
 */
inline uint16_t crc16_mcrf4xx(const uint8_t* data, size_t len, uint16_t crc = 0xFFFF) {
    while (len--) {
        uint8_t tmp = *data++ ^ (crc & 0xFF);
        tmp ^= (tmp << 4);
        crc = (crc >> 8) ^ (tmp << 8) ^ (tmp << 3) ^ (tmp >> 4);
    }
    return crc;
}

/**
 * @brief MAVLink mesaj CRC extra byte'ları
 * Her mesaj tipi için sabit değer
 */
inline uint8_t getMsgCrcExtra(uint32_t msg_id) {
    switch (msg_id) {
        case 0:   return 50;   // HEARTBEAT
        case 33:  return 104;  // GLOBAL_POSITION_INT
        case 74:  return 20;   // VFR_HUD
        case 180: return 123;  // TARGET_DESIGNATION (custom)
        case 181: return 87;   // ENGAGEMENT_STATUS (custom)
        case 185: return 142;  // WEAPON_STATUS (custom)
        default:  return 0;
    }
}

} // namespace kamikaze::comms
