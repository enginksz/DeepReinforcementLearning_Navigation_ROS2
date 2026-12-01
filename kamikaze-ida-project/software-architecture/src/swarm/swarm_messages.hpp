/**
 * @file swarm_messages.hpp
 * @brief Kamikaze IDA - Sürü İletişim Mesaj Yapıları
 * @version 1.0
 * @date 2026-12
 * 
 * 5 araçlık sürü koordinasyonu için mesh network mesaj formatları.
 */

#pragma once

#include <cstdint>
#include <array>

namespace kamikaze::swarm::messages {

// ============================================================================
// Mesaj Tipleri
// ============================================================================

enum class MessageType : uint8_t {
    HEARTBEAT = 0x01,          ///< Periyodik durum yayını
    TARGET_SHARE = 0x02,       ///< Hedef paylaşımı
    TASK_ASSIGN = 0x03,        ///< Görev atama
    FORMATION_CMD = 0x04,      ///< Formasyon komutu
    ALERT = 0x05,              ///< Uyarı/alarm
    ACK = 0x06,                ///< Alındı onayı
    LEADER_ELECT = 0x07,       ///< Lider seçimi
    SYNC_REQUEST = 0x08,       ///< Senkronizasyon talebi
    ENGAGE_CMD = 0x09,         ///< Angajman komutu
    ABORT_CMD = 0x0A           ///< İptal komutu
};

// ============================================================================
// Mesaj Başlığı (Tüm mesajlarda ortak)
// ============================================================================

#pragma pack(push, 1)

/**
 * @brief Ortak mesaj başlığı (12 byte)
 */
struct MessageHeader {
    uint8_t sync_byte;         ///< Senkronizasyon (0xAA)
    uint8_t version;           ///< Protokol versiyonu (0x01)
    MessageType msg_type;      ///< Mesaj tipi
    uint8_t source_id;         ///< Gönderen araç ID (1-5)
    uint8_t dest_id;           ///< Hedef araç ID (0 = broadcast)
    uint8_t hop_count;         ///< Atlama sayısı (mesh routing)
    uint16_t sequence;         ///< Sıra numarası
    uint32_t timestamp_ms;     ///< Zaman damgası (ms)
};

static constexpr uint8_t SYNC_BYTE = 0xAA;
static constexpr uint8_t PROTOCOL_VERSION = 0x01;
static constexpr uint8_t BROADCAST_ID = 0x00;

// ============================================================================
// Heartbeat Mesajı (10 Hz)
// ============================================================================

/**
 * @brief Periyodik durum yayını (40 byte payload)
 */
struct HeartbeatMessage {
    MessageHeader header;
    
    // Pozisyon (12 byte)
    float latitude;            ///< Enlem (derece)
    float longitude;           ///< Boylam (derece)
    float altitude;            ///< Yükseklik (metre)
    
    // Hareket (12 byte)
    float heading;             ///< Baş açısı (derece)
    float speed;               ///< Hız (m/s)
    float turn_rate;           ///< Dönüş hızı (deg/s)
    
    // Durum (8 byte)
    uint8_t role;              ///< SwarmRole enum
    uint8_t status;            ///< MemberStatus enum
    uint8_t current_task;      ///< TaskType enum
    uint8_t assigned_target;   ///< Atanmış hedef ID (0 = yok)
    uint8_t fuel_percent;      ///< Yakıt seviyesi (0-100)
    uint8_t battery_percent;   ///< Batarya seviyesi (0-100)
    uint8_t sensor_status;     ///< Sensör durumu bitmap
    uint8_t comms_quality;     ///< İletişim kalitesi (0-100)
    
    // Lider bilgisi (4 byte)
    float leader_score;        ///< Lider skoru
    
    // Checksum (2 byte)
    uint16_t checksum;
};

// ============================================================================
// Hedef Paylaşım Mesajı
// ============================================================================

/**
 * @brief Hedef bilgisi paylaşımı (36 byte payload)
 */
struct TargetShareMessage {
    MessageHeader header;
    
    // Hedef kimliği (2 byte)
    uint8_t target_id;         ///< Hedef ID
    uint8_t target_type;       ///< Gemi tipi (ShipClass)
    
    // Pozisyon (12 byte)
    float latitude;
    float longitude;
    float altitude;
    
    // Hareket (8 byte)
    float heading;
    float speed;
    
    // Değerlendirme (6 byte)
    float threat_level;        ///< Tehdit seviyesi (0-1)
    uint8_t confidence;        ///< Güven seviyesi (0-100)
    uint8_t tracking_count;    ///< Takip eden araç sayısı
    
    // Kaynak (4 byte)
    uint8_t source_sensor;     ///< Tespit eden sensör tipi
    uint8_t reserved[3];
    
    // Checksum (2 byte)
    uint16_t checksum;
};

// ============================================================================
// Görev Atama Mesajı
// ============================================================================

/**
 * @brief Görev atama komutu (20 byte payload)
 */
struct TaskAssignMessage {
    MessageHeader header;
    
    uint8_t assignee_id;       ///< Atanan araç ID
    uint8_t task_type;         ///< TaskType enum
    uint8_t target_id;         ///< Hedef ID (varsa)
    uint8_t priority;          ///< Öncelik (1-10)
    
    // Görev parametreleri (12 byte)
    float param1;              ///< Görev parametresi 1
    float param2;              ///< Görev parametresi 2
    float param3;              ///< Görev parametresi 3
    
    // Checksum (2 byte)
    uint16_t checksum;
};

// ============================================================================
// Formasyon Komutu Mesajı
// ============================================================================

/**
 * @brief Formasyon değişiklik komutu (28 byte payload)
 */
struct FormationCmdMessage {
    MessageHeader header;
    
    uint8_t formation_type;    ///< FormationType enum
    uint8_t transition_time;   ///< Geçiş süresi (saniye)
    uint8_t reserved[2];
    
    // Referans noktası (8 byte)
    float ref_latitude;
    float ref_longitude;
    
    // Formasyon heading (4 byte)
    float formation_heading;
    
    // Checksum (2 byte)
    uint16_t checksum;
};

// ============================================================================
// Uyarı Mesajı
// ============================================================================

/**
 * @brief Uyarı/alarm mesajı (16 byte payload)
 */
struct AlertMessage {
    MessageHeader header;
    
    uint8_t alert_type;        ///< Uyarı tipi
    uint8_t severity;          ///< Şiddet (1-5)
    uint8_t related_target;    ///< İlgili hedef ID
    uint8_t related_member;    ///< İlgili araç ID
    
    float alert_param1;        ///< Parametre 1
    float alert_param2;        ///< Parametre 2
    
    uint16_t checksum;
};

/**
 * @brief Uyarı tipleri
 */
enum class AlertType : uint8_t {
    THREAT_DETECTED = 0x01,    ///< Yeni tehdit tespit edildi
    MEMBER_LOST = 0x02,        ///< Üye iletişimi kesildi
    LOW_FUEL = 0x03,           ///< Düşük yakıt
    SENSOR_FAILURE = 0x04,     ///< Sensör arızası
    COLLISION_WARNING = 0x05,  ///< Çarpışma uyarısı
    MISSION_COMPLETE = 0x06,   ///< Görev tamamlandı
    ABORT_RECOMMENDED = 0x07   ///< İptal önerisi
};

// ============================================================================
// Onay Mesajı
// ============================================================================

/**
 * @brief Alındı onayı (8 byte payload)
 */
struct AckMessage {
    MessageHeader header;
    
    uint16_t acked_sequence;   ///< Onaylanan mesaj sıra no
    uint8_t ack_status;        ///< Onay durumu (0=OK, diğer=hata)
    uint8_t reserved;
    
    uint16_t checksum;
};

// ============================================================================
// Lider Seçim Mesajı
// ============================================================================

/**
 * @brief Lider seçimi mesajı (12 byte payload)
 */
struct LeaderElectMessage {
    MessageHeader header;
    
    uint8_t candidate_id;      ///< Aday ID
    uint8_t election_round;    ///< Seçim turu
    uint8_t vote_for;          ///< Oy verilen ID
    uint8_t reserved;
    
    float candidate_score;     ///< Aday skoru
    
    uint16_t checksum;
};

// ============================================================================
// Angajman Komutu
// ============================================================================

/**
 * @brief Angajman başlatma komutu (20 byte payload)
 */
struct EngageMessage {
    MessageHeader header;
    
    uint8_t engage_type;       ///< 0=tek hedef, 1=tüm hedefler
    uint8_t coordination;      ///< 0=bağımsız, 1=eşzamanlı
    uint16_t delay_ms;         ///< Gecikme (ms)
    
    // Eşzamanlı saldırı için
    uint32_t engage_time_ms;   ///< Hedef angajman zamanı
    
    uint8_t target_ids[5];     ///< Hedef ID listesi
    uint8_t reserved;
    
    uint16_t checksum;
};

// ============================================================================
// İptal Komutu
// ============================================================================

/**
 * @brief Acil iptal komutu (8 byte payload)
 */
struct AbortMessage {
    MessageHeader header;
    
    uint8_t abort_type;        ///< 0=görev iptal, 1=tam abort, 2=RTB
    uint8_t affected_members;  ///< Bitmap (0xFF = tüm araçlar)
    uint16_t abort_code;       ///< İptal kodu
    
    uint16_t checksum;
};

#pragma pack(pop)

// ============================================================================
// Yardımcı Fonksiyonlar
// ============================================================================

/**
 * @brief CRC-16 checksum hesapla
 */
inline uint16_t calculateChecksum(const uint8_t* data, size_t len) {
    uint16_t crc = 0xFFFF;
    for (size_t i = 0; i < len; i++) {
        crc ^= data[i];
        for (int j = 0; j < 8; j++) {
            if (crc & 1) {
                crc = (crc >> 1) ^ 0xA001;
            } else {
                crc >>= 1;
            }
        }
    }
    return crc;
}

/**
 * @brief Mesaj başlığı oluştur
 */
inline MessageHeader createHeader(MessageType type, uint8_t src_id,
                                   uint8_t dest_id, uint16_t seq,
                                   uint32_t timestamp) {
    MessageHeader hdr;
    hdr.sync_byte = SYNC_BYTE;
    hdr.version = PROTOCOL_VERSION;
    hdr.msg_type = type;
    hdr.source_id = src_id;
    hdr.dest_id = dest_id;
    hdr.hop_count = 0;
    hdr.sequence = seq;
    hdr.timestamp_ms = timestamp;
    return hdr;
}

/**
 * @brief Mesaj tipinin string karşılığı
 */
inline const char* messageTypeToString(MessageType type) {
    switch (type) {
        case MessageType::HEARTBEAT: return "HEARTBEAT";
        case MessageType::TARGET_SHARE: return "TARGET_SHARE";
        case MessageType::TASK_ASSIGN: return "TASK_ASSIGN";
        case MessageType::FORMATION_CMD: return "FORMATION_CMD";
        case MessageType::ALERT: return "ALERT";
        case MessageType::ACK: return "ACK";
        case MessageType::LEADER_ELECT: return "LEADER_ELECT";
        case MessageType::SYNC_REQUEST: return "SYNC_REQUEST";
        case MessageType::ENGAGE_CMD: return "ENGAGE_CMD";
        case MessageType::ABORT_CMD: return "ABORT_CMD";
        default: return "UNKNOWN";
    }
}

// ============================================================================
// Mesaj Boyutları
// ============================================================================

static constexpr size_t HEADER_SIZE = sizeof(MessageHeader);
static constexpr size_t HEARTBEAT_SIZE = sizeof(HeartbeatMessage);
static constexpr size_t TARGET_SHARE_SIZE = sizeof(TargetShareMessage);
static constexpr size_t TASK_ASSIGN_SIZE = sizeof(TaskAssignMessage);
static constexpr size_t FORMATION_CMD_SIZE = sizeof(FormationCmdMessage);
static constexpr size_t ALERT_SIZE = sizeof(AlertMessage);
static constexpr size_t ACK_SIZE = sizeof(AckMessage);

static constexpr size_t MAX_MESSAGE_SIZE = 64;  // Maksimum mesaj boyutu

} // namespace kamikaze::swarm::messages
