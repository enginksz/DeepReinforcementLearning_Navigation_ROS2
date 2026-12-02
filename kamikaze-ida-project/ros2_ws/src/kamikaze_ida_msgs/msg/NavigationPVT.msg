# Kamikaze IDA - Navigasyon PVT (Position-Velocity-Time)
# GNSS-KASK (SANCAR) referanslı

std_msgs/Header header

# GPS zamanı
uint32 gps_week
uint64 gps_nanoseconds

# Pozisyon (WGS84)
float64 latitude          # Enlem (derece)
float64 longitude         # Boylam (derece)
float64 altitude          # Yükseklik (metre, MSL)

# Hız (NED frame)
float32 velocity_north    # Kuzey hızı (m/s)
float32 velocity_east     # Doğu hızı (m/s)
float32 velocity_down     # Aşağı hızı (m/s)

# Oryantasyon (INS)
float32 roll              # Yalpa (derece)
float32 pitch             # Yunuslama (derece)
float32 heading           # Baş açısı (derece, true north)

# Doğruluk
float32 horizontal_accuracy   # Yatay doğruluk (m, CEP)
float32 vertical_accuracy     # Dikey doğruluk (m)
float32 velocity_accuracy     # Hız doğruluğu (m/s)
float32 heading_accuracy      # Baş açısı doğruluğu (derece)

# Fix durumu
uint8 FIX_NONE = 0
uint8 FIX_2D = 1
uint8 FIX_3D = 2
uint8 FIX_DGPS = 3
uint8 FIX_RTK_FLOAT = 4
uint8 FIX_RTK_FIXED = 5
uint8 fix_type

# Uydu bilgisi
uint8 satellites_used
uint8 satellites_visible
float32 hdop
float32 pdop

# INS durumu
bool ins_initialized
bool ins_valid
float32 ins_alignment_progress  # 0-1
