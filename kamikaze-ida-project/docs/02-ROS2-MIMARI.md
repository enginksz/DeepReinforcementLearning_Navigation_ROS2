# KAMİKAZE IDA - ROS2 YAZILIM MİMARİSİ

## 1. GENEL BAKIŞ

Bu doküman, ASELSAN ALBATROS-S sisteminden referans alınarak tasarlanan 
**DAĞITIK (merkezi kontrolden bağımsız)** sürü sisteminin ROS2 mimarisini detaylandırır.

### 1.1 Temel Prensip: MERKEZİ KONTROL YOK

```
╔══════════════════════════════════════════════════════════════════╗
║                ALBATROS-S DAĞITIK MİMARİ                         ║
╠══════════════════════════════════════════════════════════════════╣
║  • Merkezi kontrol birimi YOK                                     ║
║  • Her araç EŞİT karar yetkisine sahip                          ║
║  • Konsensüs tabanlı koordinasyon                                ║
║  • Bir veya birden fazla araç kaybında görev DEVAM EDER         ║
║  • Dinamik rol atama (görev bazlı, sabit değil)                 ║
╚══════════════════════════════════════════════════════════════════╝
```

### 1.2 Teknoloji Yığını

| Katman | Teknoloji |
|--------|-----------|
| İşletim Sistemi | Ubuntu 22.04 LTS |
| Middleware | ROS2 Iron Irwini |
| DDS | Fast-DDS / Cyclone DDS |
| Build | CMake / Colcon |
| Dil | C++17, Python 3.10 |
| Gerçek Zamanlı | PREEMPT_RT Kernel |

## 2. DAĞITIK MİMARİ

### 2.1 Node Mimarisi (Her Araçta Aynı)

```
┌─────────────────────────────────────────────────────────────────┐
│                    HER ARAÇTA ÇALIŞAN NODE'LAR                  │
│                    (Hepsi eşit, tüm üyeler eşit)                  │
├─────────────────────────────────────────────────────────────────┤
│                                                                 │
│  ┌─────────────────┐    ┌─────────────────┐                    │
│  │   navigation    │    │   perception    │                    │
│  │   (100 Hz)      │    │   (10 Hz)       │                    │
│  └────────┬────────┘    └────────┬────────┘                    │
│           │                      │                              │
│           └──────────┬───────────┘                              │
│                      │                                          │
│           ┌──────────▼───────────┐                              │
│           │ distributed_swarm_   │                              │
│           │ coordinator (10 Hz)  │  <-- Dağıtık koordinasyon   │
│           │                      │      Konsensüs mekanizması   │
│           └──────────┬───────────┘                              │
│                      │                                          │
│           ┌──────────▼───────────┐                              │
│           │   guidance (50 Hz)   │                              │
│           │   Terminal PN        │                              │
│           └──────────────────────┘                              │
│                                                                 │
└─────────────────────────────────────────────────────────────────┘
```

### 2.2 Mesh İletişim Topolojisi

```
           ┌─────────────────────────────────────────┐
           │         ÖRGÜ (MESH) NETWORK             │
           │                                         │
           │    IDA-A ◄────────► IDA-B              │
           │      ▲ ╲              ╱ ▲              │
           │      │   ╲          ╱   │              │
           │      │     ╲      ╱     │              │
           │      │       ╲  ╱       │              │
           │      ▼         ╳         ▼              │
           │    IDA-D ◄────────► IDA-C              │
           │      ▲ ╲              ╱ ▲              │
           │      │   ╲          ╱   │              │
           │      │     ╲      ╱     │              │
           │      └───────► IDA-E ◄──┘              │
           │                                         │
           │   Her düğüm diğer tüm düğümlerle       │
           │   doğrudan veya dolaylı iletişimde     │
           └─────────────────────────────────────────┘
```

## 3. PAKET YAPISI

```
ros2_ws/
└── src/
    ├── kamikaze_ida_msgs/           # Mesaj/Servis/Action
    │   ├── msg/
    │   │   ├── VehicleState.msg
    │   │   ├── NavigationPVT.msg
    │   │   ├── TargetTrack.msg
    │   │   ├── SwarmMember.msg      # Dinamik roller
    │   │   ├── SwarmFormation.msg   # Konsensüs bilgisi
    │   │   ├── GuidanceCommand.msg
    │   │   ├── EngagementStatus.msg
    │   │   └── SensorStatus.msg
    │   ├── srv/
    │   │   ├── SetFormation.srv     # Yerel formasyon talebi
    │   │   ├── AssignTarget.srv
    │   │   └── EngageTarget.srv
    │   └── action/
    │       └── ExecuteMission.action
    │
    ├── kamikaze_ida_navigation/     # GPS/INS füzyon
    ├── kamikaze_ida_perception/     # Sensör füzyon
    ├── kamikaze_ida_swarm/          # DAĞITIK koordinasyon
    ├── kamikaze_ida_guidance/       # Terminal PN
    └── kamikaze_ida_bringup/        # Launch dosyaları
```

## 4. DİNAMİK ROL SİSTEMİ

### 4.1 Roller (Sabit Değil, Görev Bazlı)

```
┌────────────────────────────────────────────────────────────────┐
│                    DİNAMİK ROL HAVUZU                          │
├────────────────────────────────────────────────────────────────┤
│                                                                │
│  IDLE (0)     : Beklemede, görev bekleniyor                   │
│  SCOUT (1)    : Keşif/tarama görevi                           │
│  ENGAGE (2)   : Hedefe angajman (en uygun araç seçilir)       │
│  RELAY (3)    : İletişim köprüsü                              │
│  DECOY (4)    : Aldatma, CIWS dikkatini çekme                 │
│  RESERVE (5)  : Yedek, kayıp durumunda devreye girer          │
│                                                                │
│  Rol ataması KRİTERLERİ:                                       │
│    • Hedefe mesafe (yakın = yüksek öncelik)                   │
│    • Batarya/yakıt durumu                                      │
│    • Sensör sağlığı                                           │
│    • Silah durumu                                              │
│    • İletişim kalitesi                                        │
│                                                                │
│  Atama yöntemi: KONSENSÜS (çoğunluk oylaması)                 │
└────────────────────────────────────────────────────────────────┘
```

### 4.2 Rol Atama Akışı

```
┌──────────────────────────────────────────────────────────────┐
│              DAĞITIK GÖREV ATAMA                              │
├──────────────────────────────────────────────────────────────┤
│                                                              │
│  1. HERHANGİ BİR ARAÇ hedef tespit eder                     │
│                    ↓                                         │
│  2. Hedef bilgisini TÜM SÜRÜYE yayınlar (mesh)              │
│                    ↓                                         │
│  3. Her araç KENDİ UYGUNLUK SKORUNU hesaplar                │
│     fitness = 0.5*(1/mesafe) + 0.3*batarya + 0.2*sensör     │
│                    ↓                                         │
│  4. Skorlar mesh üzerinden PAYLAŞILIR                       │
│                    ↓                                         │
│  5. EN YÜKSEK SKORLU ARAÇ otomatik belirlenir               │
│     (Aynı algoritma, aynı sonuç - merkezi karar YOK)        │
│                    ↓                                         │
│  6. Seçilen araç ENGAGE rolü alır                           │
│     Diğerleri DESTEK rolü alır (RELAY, DECOY, RESERVE)      │
│                                                              │
└──────────────────────────────────────────────────────────────┘
```

## 5. KONSENSÜS MEKANİZMASI

### 5.1 Formasyon Değişikliği Konsensüsü

```
┌──────────────────────────────────────────────────────────────┐
│              KONSENSÜS TABANLI FORMASYON                     │
├──────────────────────────────────────────────────────────────┤
│                                                              │
│  Tetikleyici: Herhangi bir araç formasyon değişikliği önerir │
│                                                              │
│  IDA-A: "ATTACK formasyonu öneriyorum"  ──┐                 │
│  IDA-B: "ATTACK"  ────────────────────────┤                 │
│  IDA-C: "ATTACK"  ────────────────────────┼──► MESH        │
│  IDA-D: "SCATTER" ────────────────────────┤                 │
│  IDA-E: "ATTACK"  ────────────────────────┘                 │
│                                                              │
│  Sonuç: 4/5 = %80 > %60 (threshold)                         │
│         KONSENSÜS SAĞLANDI → ATTACK formasyonuna geçiş      │
│                                                              │
│  Timeout: 3 saniye içinde konsensüs yoksa mevcut kal        │
│                                                              │
└──────────────────────────────────────────────────────────────┘
```

### 5.2 Konsensüs Parametreleri

| Parametre | Değer | Açıklama |
|-----------|-------|----------|
| consensus_threshold | 0.6 | %60 çoğunluk gerekli |
| heartbeat_timeout | 2.0s | Peer kaybı algılama |
| consensus_timeout | 1.0s | Oylama timeout |
| vote_ttl | 3.0s | Oy geçerlilik süresi |

## 6. KAYIP TOLERANSI (Self-Healing)

### 6.1 Peer Sağlık Kontrolü

```cpp
void check_peer_health() {
    for (auto& peer : peers_) {
        if ((now - peer.last_seen) > HEARTBEAT_TIMEOUT) {
            peer.is_active = false;
            // Kayıp algılandı - görev DEVAM EDER
            redistribute_roles();
        }
    }
}
```

### 6.2 Kayıp Tolerans Matrisi

| Kayıp | Durum | Aksiyon |
|-------|-------|---------|
| 0 araç | Normal | Standart operasyon |
| 1 araç | Degraded | Roller yeniden dağıtılır, görev devam |
| 2 araç | Degraded | Kapasite azalır, görev devam |
| 3 araç | Minimum | 2 araç ile görev devam eder |
| 4 araç | Kritik | Tek araç bağımsız görev tamamlar |
| 5 araç | Başarısız | Tüm sürü kaybı |

## 7. MESAJ TANIMLARI

### 7.1 SwarmMember.msg (Güncellenmiş)

```
std_msgs/Header header

uint8 vehicle_id              # Araç kimliği (tüm üyeler eşit)

# DİNAMİK ROL
uint8 ROLE_IDLE = 0
uint8 ROLE_SCOUT = 1
uint8 ROLE_ENGAGE = 2
uint8 ROLE_RELAY = 3
uint8 ROLE_DECOY = 4
uint8 ROLE_RESERVE = 5
uint8 role

# Pozisyon
float64 latitude
float64 longitude
float32 heading
float32 speed

# Durum
bool is_active
float32 battery_percent
uint32 assigned_target_id

# Mesh durumu
float32 mesh_quality
uint8 connected_peers
bool consensus_participant
```

### 7.2 SwarmFormation.msg (Güncellenmiş)

```
std_msgs/Header header

# Formasyon tipi
uint8 FORMATION_CRUISE = 0
uint8 FORMATION_SEARCH = 1
uint8 FORMATION_ATTACK = 2
uint8 FORMATION_SCATTER = 3
uint8 FORMATION_REGROUP = 4
uint8 formation_type

# Referans: SÜRÜ MERKEZİ (tüm araçların ortalaması)
float64 reference_latitude
float64 reference_longitude

# Offset'ler
float32[10] offset_north
float32[10] offset_east
float32 spacing

# KONSENSÜS BİLGİSİ
bool is_consensus_vote
uint8 vote_count
uint8 required_votes
bool consensus_reached
```

## 8. TOPIC YAPISI

### 8.1 Araç Bazlı Topic'ler

| Topic | Tipi | Frekans |
|-------|------|---------|
| /ida_X/swarm_member | SwarmMember | 10 Hz |
| /ida_X/nav_pvt | NavigationPVT | 100 Hz |
| /ida_X/guidance_cmd | GuidanceCommand | 50 Hz |
| /ida_X/formation_cmd | SwarmFormation | 1 Hz |

### 8.2 Sürü Geneli Topic'ler

| Topic | Tipi | Açıklama |
|-------|------|----------|
| /swarm/detected_targets | TargetTrack | Paylaşılan hedef bilgisi |
| /swarm/consensus_votes | SwarmFormation | Formasyon oyları |

## 9. LAUNCH KULLANIMI

### 9.1 Tek Araç (Dağıtık Eşit Üyeler)

```bash
# Her araç eşit - dağıtık mimari
ros2 launch kamikaze_ida_bringup single_vehicle.launch.py vehicle_id:=0
```

### 9.2 5 Araçlık Dağıtık Sürü

```bash
ros2 launch kamikaze_ida_bringup swarm_5_vehicles.launch.py

# Çıktı:
# ============================================================
#   ALBATROS-S DAĞITIK SÜRÜ SİSTEMİ
#   Merkezi kontrol YOK - Her araç EŞİT
#   Konsensüs tabanlı koordinasyon
# ============================================================
#   IDA-A (id:0) başlatıldı
#   IDA-B (id:1) başlatıldı
#   IDA-C (id:2) başlatıldı
#   IDA-D (id:3) başlatıldı
#   IDA-E (id:4) başlatıldı
```

## 10. QoS VE DDS KONFİGÜRASYONU

### 10.1 Mesh İletişim QoS

```yaml
# Dağıtık koordinasyon için QoS
swarm_qos:
  reliability: BEST_EFFORT    # Mesh'te düşük gecikme
  durability: VOLATILE
  history: KEEP_LAST
  depth: 10
  deadline: 100ms

# Konsensüs mesajları için QoS
consensus_qos:
  reliability: RELIABLE       # Oylar kaybolmamalı
  durability: TRANSIENT_LOCAL
  history: KEEP_ALL
  deadline: 1000ms
```

## 11. FARKLAR: MERKEZİ vs DAĞITIK

| Özellik | Merkezi kontrol (eski model) | Dağıtık (ALBATROS-S) |
|---------|---------------------|----------------------|
| Karar verme | Merkezi kontrol birimi | Konsensüs |
| Tek nokta arızası | VAR | YOK |
| Kontrol birimi kaybı | Görev DURUR | Görev DEVAM |
| Ölçeklenebilirlik | Zor | Kolay |
| Gecikme | Yüksek | Düşük |
| Kod karmaşıklığı | Düşük | Orta |
| Rol atama | Statik | Dinamik |

## 12. KAYNAKLAR

1. ASELSAN ALBATROS-S - "Merkezi kontrolden bağımsız sürü formasyonu"
2. SSB Sürü İDA Projesi - "Homojen ve heterojen dağıtık mimari"
3. ROS2 Iron Irwini Documentation
4. Byzantine Fault Tolerant Consensus Algorithms
