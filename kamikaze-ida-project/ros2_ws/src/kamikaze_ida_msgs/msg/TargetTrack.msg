# Kamikaze IDA - Hedef Track Mesajı
# Radar/EO-IR sensör füzyonu sonucu

std_msgs/Header header

# Track kimliği
uint32 track_id
uint8 source_vehicle_id   # Tespit eden araç (1-5)

# Pozisyon (WGS84)
float64 latitude
float64 longitude
float32 altitude

# Hız
float32 velocity_north
float32 velocity_east
float32 speed
float32 course            # Rota (derece)

# Hedef sınıflandırma (ALBATROS-S/SANCAR referans)
uint8 CLASS_UNKNOWN = 0
uint8 CLASS_SMALL_BOAT = 1
uint8 CLASS_FISHING = 2
uint8 CLASS_MERCHANT = 3
uint8 CLASS_WARSHIP_SMALL = 4
uint8 CLASS_WARSHIP_MEDIUM = 5
uint8 CLASS_WARSHIP_LARGE = 6
uint8 CLASS_CARRIER = 7
uint8 target_class

# Özellikler
float32 rcs_dbsm          # Radar kesit alanı (dBsm)
float32 length_estimate   # Tahmini uzunluk (m)
float32 confidence        # Güven seviyesi (0-1)

# Tehdit değerlendirmesi
float32 threat_level      # 0-1
bool is_maneuvering
bool is_approaching

# Track durumu
uint8 TRACK_TENTATIVE = 0
uint8 TRACK_CONFIRMED = 1
uint8 TRACK_COASTING = 2
uint8 TRACK_LOST = 3
uint8 track_status

# Angajman durumu
bool is_assigned          # Bir araca atandı mı
uint8 assigned_vehicle_id # Atanan araç (0 = atanmamış)
bool is_engaged           # Aktif angajman var mı
