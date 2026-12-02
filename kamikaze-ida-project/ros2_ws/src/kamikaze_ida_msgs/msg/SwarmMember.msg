# Kamikaze IDA - Sürü Üyesi Durum Mesajı
# ALBATROS-S DAĞITIK MİMARİ - Merkezi kontrol YOK

std_msgs/Header header

uint8 vehicle_id              # Araç kimliği (tüm üyeler eşit)

# DİNAMİK ROL (sabit değil, görev bazlı atanır)
uint8 ROLE_IDLE = 0           # Beklemede
uint8 ROLE_SCOUT = 1          # Keşif/tarama
uint8 ROLE_ENGAGE = 2         # Angajman (hedefe atanmış)
uint8 ROLE_RELAY = 3          # İletişim köprüsü
uint8 ROLE_DECOY = 4          # Aldatma/CIWS çekme
uint8 ROLE_RESERVE = 5        # Yedek (kayıp telafisi)
uint8 role

# Pozisyon
float64 latitude
float64 longitude
float32 heading               # derece
float32 speed                 # knot

# Durum
bool is_active
bool is_armed
float32 battery_percent       # 0-100
uint32 assigned_target_id     # 0 = hedef yok

# Mesh ağı durumu (dağıtık iletişim)
float32 mesh_quality          # 0-1 (sürü ağı)
uint8 connected_peers         # Bağlı peer sayısı
float32 gcs_link_quality      # 0-1 (komuta merkezi - opsiyonel)

# Konsensüs durumu
bool consensus_participant    # Konsensüs oylamasına katılıyor mu
uint8 current_formation       # Mevcut formasyon tipi
