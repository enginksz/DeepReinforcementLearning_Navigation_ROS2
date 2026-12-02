# Kamikaze IDA - Terminal Rehberlik Komutu
# Proportional Navigation (PN) / Augmented PN çıktısı

std_msgs/Header header

# Hedef bilgisi
uint32 target_id
float64 target_latitude
float64 target_longitude

# Rehberlik çıktıları
float32 commanded_heading       # Hedef baş açısı (derece)
float32 heading_rate            # Dönüş hızı komutu (derece/s)
float32 commanded_speed         # Hedef hız (knot)
float32 acceleration            # İvme komutu (m/s²)

# Durum bilgisi
float32 range_to_target         # Hedefe mesafe (m)
float32 bearing_to_target       # Hedefe kerteriz (derece)
float32 closing_velocity        # Kapanış hızı (m/s)
float32 time_to_impact          # Tahmini çarpma süresi (s)
float32 miss_distance           # Tahmini kaçırma mesafesi (m)

# Rehberlik modu
uint8 MODE_PURSUIT = 0          # Saf takip
uint8 MODE_PN = 1               # Proportional Navigation
uint8 MODE_APN = 2              # Augmented PN
uint8 MODE_OPTIMAL = 3          # Optimal Guidance
uint8 guidance_mode

# Faz
uint8 PHASE_APPROACH = 0        # Yaklaşma
uint8 PHASE_TERMINAL = 1        # Terminal
uint8 PHASE_IMPACT = 2          # Çarpma
uint8 phase

# Navigasyon sabiti (PN için)
float32 nav_constant            # N (tipik 3-5)

# Geçerlilik
bool is_valid
bool terminal_phase_active
bool impact_imminent            # < 5 saniye
