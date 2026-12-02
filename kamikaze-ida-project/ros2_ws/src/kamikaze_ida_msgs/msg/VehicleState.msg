# Kamikaze IDA - Araç Durum Mesajı
# ALBATROS-S / SANCAR referanslı

std_msgs/Header header

# Araç kimliği (1-5 sürü içinde)
uint8 vehicle_id

# Pozisyon (WGS84)
float64 latitude      # Enlem (derece)
float64 longitude     # Boylam (derece)
float64 altitude      # Yükseklik (metre, MSL)

# Hız (NED frame)
float32 velocity_north  # Kuzey hızı (m/s)
float32 velocity_east   # Doğu hızı (m/s)
float32 velocity_down   # Aşağı hızı (m/s)
float32 speed           # Toplam hız (m/s)

# Oryantasyon
float32 roll            # Yalpa (derece)
float32 pitch           # Yunuslama (derece)
float32 heading         # Baş açısı (derece, true north)
float32 heading_rate    # Dönüş hızı (derece/s)

# Durum
uint8 STATUS_IDLE = 0
uint8 STATUS_TRANSIT = 1
uint8 STATUS_SEARCH = 2
uint8 STATUS_TRACK = 3
uint8 STATUS_TERMINAL = 4
uint8 STATUS_ABORT = 5
uint8 status

# Kaynak durumu
float32 fuel_percent      # Yakıt seviyesi (%)
float32 battery_percent   # Batarya seviyesi (%)

# Sensör durumu
bool gps_valid
bool ins_valid
bool radar_operational
bool eoir_operational
uint8 satellites_visible

# Zaman
uint64 gps_time_ns        # GPS nanosaniye
