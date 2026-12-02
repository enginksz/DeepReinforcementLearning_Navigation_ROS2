# Kamikaze IDA - Sürü Formasyon Mesajı
# ALBATROS-S DAĞITIK MİMARİ - Konsensüs tabanlı

std_msgs/Header header

# Formasyon tipi (konsensüsle belirlenir)
uint8 FORMATION_CRUISE = 0      # Seyir formasyonu (V) - enerji verimli
uint8 FORMATION_SEARCH = 1      # Arama formasyonu (çizgi) - geniş tarama
uint8 FORMATION_ATTACK = 2      # Saldırı formasyonu (ok) - saturasyon
uint8 FORMATION_SCATTER = 3     # Dağılma (rastgele) - CIWS kaçınma
uint8 FORMATION_REGROUP = 4     # Yeniden gruplama
uint8 formation_type

# Referans noktası (sürü merkezi - TÜM ARAÇLARIN ORTALAMASI)
float64 reference_latitude
float64 reference_longitude
float32 reference_heading       # Sürü yönü (derece)

# Her araç için offset (NED, metre)
# Diziler dinamik boyutta olabilir, max 10 araç
float32[10] offset_north
float32[10] offset_east

# Formasyon parametreleri
float32 spacing                 # Araç arası mesafe (m)
float32 speed                   # Formasyon hızı (knot)

# Konsensüs bilgisi
bool is_consensus_vote          # Bu mesaj bir oy mu?
uint8 vote_count                # Toplam oy sayısı
uint8 required_votes            # Gerekli çoğunluk
bool consensus_reached          # Konsensüs sağlandı mı

# Geçiş
bool is_transitioning           # Formasyon değişimi devam ediyor
float32 transition_progress     # 0-1
