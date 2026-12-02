# Kamikaze IDA - Sensör Durumu
# SUBSTAR GVDS (SANCAR) benzeri sensör veri dağıtımı

std_msgs/Header header

# GPS/GNSS
bool gnss_operational
uint8 gnss_satellites
float32 gnss_hdop
uint8 gnss_fix_type

# INS/IMU
bool ins_operational
bool ins_aligned
float32 ins_drift_rate        # Derece/saat

# Radar
bool radar_operational
uint8 radar_mode              # 0=Off, 1=Search, 2=Track
float32 radar_range_max       # Metre
uint16 radar_tracks_count

# EO/IR Kamera
bool eoir_operational
float32 eoir_azimuth          # Gimbal azimut (derece)
float32 eoir_elevation        # Gimbal elevasyon (derece)
float32 eoir_zoom
bool eoir_tracking            # Hedef takip modu aktif

# ESM (Elektronik Destek)
bool esm_operational
uint8 esm_emitters_detected

# İletişim
bool datalink_connected       # GCS bağlantısı
bool mesh_connected           # Sürü mesh ağı
bool satcom_connected         # Uydu bağlantısı
float32 link_quality          # 0-1

# Fiber omurga (SUBSTAR GVDS referans)
bool fiber_primary_ok
bool fiber_backup_ok
float32 fiber_bandwidth_used  # Mbps
