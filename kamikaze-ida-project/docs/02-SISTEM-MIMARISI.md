# Kamikaze IDA - Sistem Mimarisi
## Teknik Mimari Belgesi

**Proje Kodu:** KMK-IDA-001  
**Versiyon:** 1.0  
**Tarih:** Aralık 2026

---

## 1. GENEL SİSTEM MİMARİSİ

### 1.1 Üst Düzey Mimari Diyagramı

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                        KAMİKAZE IDA SİSTEM MİMARİSİ                         │
├─────────────────────────────────────────────────────────────────────────────┤
│                                                                             │
│  ┌─────────────────┐    ┌─────────────────┐    ┌─────────────────┐         │
│  │   YER KONTROL   │◄──►│   İLETİŞİM      │◄──►│   USV ARAÇ      │         │
│  │   İSTASYONU     │    │   ALT SİSTEMİ   │    │   PLATFORMU     │         │
│  │   (GCS)         │    │                 │    │                 │         │
│  └─────────────────┘    └─────────────────┘    └─────────────────┘         │
│         │                       │                      │                   │
│         │                       │                      │                   │
│         ▼                       ▼                      ▼                   │
│  ┌─────────────────┐    ┌─────────────────┐    ┌─────────────────┐         │
│  │ - Planlama      │    │ - RF Link       │    │ - Navigasyon    │         │
│  │ - Gözetleme     │    │ - SATCOM        │    │ - Sensörler     │         │
│  │ - Karar Destek  │    │ - Mesh Network  │    │ - Tahrik        │         │
│  │ - Lojistik      │    │ - Datalink      │    │ - Savaş Başlığı │         │
│  └─────────────────┘    └─────────────────┘    └─────────────────┘         │
│                                                                             │
└─────────────────────────────────────────────────────────────────────────────┘
```

---

## 2. ALT SİSTEM TANIMLARI

### 2.1 Ana Alt Sistemler

```
Kamikaze IDA
├── 1. Araç Platformu (Vehicle Platform)
│   ├── 1.1 Gövde Sistemi
│   ├── 1.2 Tahrik Sistemi
│   ├── 1.3 Güç Sistemi
│   └── 1.4 Yapısal Sistemler
│
├── 2. Navigasyon ve Kontrol (GNC)
│   ├── 2.1 GPS/INS Sistemi
│   ├── 2.2 Otopilot Sistemi
│   ├── 2.3 Yol Planlama
│   └── 2.4 Engel Algılama/Kaçınma
│
├── 3. Sensör Alt Sistemi
│   ├── 3.1 EO/IR Kamera
│   ├── 3.2 Deniz Radarı
│   ├── 3.3 ESM/ELINT
│   └── 3.4 Akustik Sensörler
│
├── 4. İletişim Alt Sistemi
│   ├── 4.1 Komuta Kontrol Datalink
│   ├── 4.2 Video Downlink
│   ├── 4.3 Mesh Networking
│   └── 4.4 SATCOM
│
├── 5. Savaş Başlığı Sistemi
│   ├── 5.1 Patlayıcı Yük
│   ├── 5.2 Fünye Sistemi
│   ├── 5.3 Güvenlik Mekanizması
│   └── 5.4 Self-Destruct
│
├── 6. Bilgi İşlem Sistemi
│   ├── 6.1 Ana İşlemci (Mission Computer)
│   ├── 6.2 AI/ML İşlemci
│   ├── 6.3 Sensör Füzyon Ünitesi
│   └── 6.4 Veri Kayıt Sistemi
│
└── 7. Yer Kontrol İstasyonu (GCS)
    ├── 7.1 Operatör Konsolları
    ├── 7.2 Görüntü İşleme
    ├── 7.3 Planlama Yazılımı
    └── 7.4 Lojistik Yönetim
```

---

## 3. DONANIM MİMARİSİ

### 3.1 Ana Elektronik Üniteler

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                         ELEKTRONİK SİSTEM MİMARİSİ                          │
├─────────────────────────────────────────────────────────────────────────────┤
│                                                                             │
│   ┌───────────────────────────────────────────────────────────────┐         │
│   │                    ANA VERİ YOLU (MIL-STD-1553B)              │         │
│   └───────────────────────────────────────────────────────────────┘         │
│       │          │          │          │          │          │             │
│       ▼          ▼          ▼          ▼          ▼          ▼             │
│   ┌──────┐   ┌──────┐   ┌──────┐   ┌──────┐   ┌──────┐   ┌──────┐         │
│   │ MPC  │   │ GNC  │   │ SNS  │   │ COM  │   │ PWR  │   │ WPN  │         │
│   │      │   │      │   │      │   │      │   │      │   │      │         │
│   │Mission│  │Navi- │   │Sensor│   │Comms │   │Power │   │Weapon│         │
│   │Comp  │   │gation│   │Suite │   │Unit  │   │Mgmt  │   │Ctrl  │         │
│   └──────┘   └──────┘   └──────┘   └──────┘   └──────┘   └──────┘         │
│       │          │          │                                              │
│       ▼          ▼          ▼                                              │
│   ┌───────────────────────────────────────┐                                │
│   │        ETHERNET YÜKSEK HIZ            │                                │
│   │        (Gigabit - Video/AI)           │                                │
│   └───────────────────────────────────────┘                                │
│           │              │                                                 │
│           ▼              ▼                                                 │
│       ┌──────┐       ┌──────┐                                              │
│       │ GPU  │       │ FPGA │                                              │
│       │ AI   │       │ IMG  │                                              │
│       │ Unit │       │ Proc │                                              │
│       └──────┘       └──────┘                                              │
│                                                                             │
└─────────────────────────────────────────────────────────────────────────────┘
```

### 3.2 İşlemci Seçimi

| Ünite | İşlemci | Özellikler |
|-------|---------|------------|
| Mission Computer | Intel Xeon D-1500 veya AMD EPYC Embedded | Askeri sınıf, -40°C/+85°C |
| AI İşlemci | NVIDIA Jetson AGX Orin | 275 TOPS, nesne tanıma |
| GNC İşlemci | ARM Cortex-R52 (Dual) | Gerçek zamanlı, DO-178C |
| Sensör Füzyon | Xilinx Zynq UltraScale+ | FPGA+ARM hibrit |
| İletişim | TI TMS320C6678 DSP | SDR (Software Defined Radio) |

### 3.3 Sensör Spesifikasyonları

| Sensör | Model/Tip | Performans |
|--------|-----------|------------|
| EO/IR Kamera | Dual-band Cooled | 640x512, NETD < 25mK |
| Navigasyon Radarı | X-Band FMCW | 20km, 0.1° çözünürlük |
| GPS/GNSS | Dual-frequency, Anti-Jam | 0.1m CEP (RTK mode) |
| IMU | Tactical Grade MEMS | 1°/hr drift, 100μg bias |
| Lidar | Solid-state 905nm | 200m menzil, 0.1° |

---

## 4. GÜÇ SİSTEMİ MİMARİSİ

### 4.1 Güç Dağıtım Şeması

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                           GÜÇ SİSTEMİ MİMARİSİ                              │
├─────────────────────────────────────────────────────────────────────────────┤
│                                                                             │
│   ┌───────────┐      ┌───────────┐      ┌───────────┐                      │
│   │ DİZEL     │      │ JENERATÖR │      │ ANA GÜÇ   │                      │
│   │ MOTOR     │─────►│ 28V/3kW   │─────►│ DAĞITICI  │                      │
│   │ 250HP     │      │           │      │ (PDU)     │                      │
│   └───────────┘      └───────────┘      └───────────┘                      │
│                             │                  │                           │
│                             ▼                  │                           │
│                      ┌───────────┐             │                           │
│                      │ YEDEK     │             │                           │
│                      │ BATARYA   │◄────────────┤                           │
│                      │ Li-Ion    │             │                           │
│                      │ 28V/50Ah  │             │                           │
│                      └───────────┘             │                           │
│                                                │                           │
│         ┌──────────────────────────────────────┼──────────────────┐        │
│         │                                      │                  │        │
│         ▼                                      ▼                  ▼        │
│   ┌───────────┐                         ┌───────────┐      ┌───────────┐  │
│   │ DC/DC     │                         │ DC/DC     │      │ DC/DC     │  │
│   │ 28V→12V   │                         │ 28V→5V    │      │ 28V→3.3V  │  │
│   │ (Sensör)  │                         │ (Dijital) │      │ (Lojik)   │  │
│   └───────────┘                         └───────────┘      └───────────┘  │
│         │                                      │                  │        │
│         ▼                                      ▼                  ▼        │
│   ┌───────────┐                         ┌───────────┐      ┌───────────┐  │
│   │ EO/IR     │                         │ Mission   │      │ Sensör    │  │
│   │ Radar     │                         │ Computer  │      │ Lojik     │  │
│   │ Aktüatör  │                         │ GPU, FPGA │      │ I/O       │  │
│   └───────────┘                         └───────────┘      └───────────┘  │
│                                                                             │
└─────────────────────────────────────────────────────────────────────────────┘
```

### 4.2 Güç Bütçesi

| Alt Sistem | Güç Tüketimi (W) | Yüzde |
|------------|------------------|-------|
| Tahrik Sistemi | 150,000 (peak) | - |
| Navigasyon/GNC | 50 | 5% |
| Sensörler (EO/IR/Radar) | 300 | 30% |
| İletişim | 150 | 15% |
| Bilgi İşlem (AI dahil) | 350 | 35% |
| Aktüatörler | 100 | 10% |
| Diğer (Aydınlatma, vb.) | 50 | 5% |
| **TOPLAM (Elektronik)** | **1000W** | 100% |

---

## 5. İLETİŞİM MİMARİSİ

### 5.1 Çoklu Link Mimarisi

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                        İLETİŞİM SİSTEM MİMARİSİ                             │
├─────────────────────────────────────────────────────────────────────────────┤
│                                                                             │
│      ┌─────────────────────────────────────────────────────────────┐       │
│      │                    KAMİKAZE IDA                              │       │
│      │  ┌─────────┐ ┌─────────┐ ┌─────────┐ ┌─────────┐           │       │
│      │  │  LOS    │ │ SATCOM  │ │  MESH   │ │  EW     │           │       │
│      │  │ Datalink│ │  Link   │ │ Network │ │ Passive │           │       │
│      │  │ C-Band  │ │ Ku-Band │ │ 2.4GHz  │ │ ESM     │           │       │
│      │  └────┬────┘ └────┬────┘ └────┬────┘ └────┬────┘           │       │
│      └───────┼──────────┼──────────┼──────────┼───────────────────┘       │
│              │          │          │          │                            │
│              ▼          │          │          │                            │
│      ┌──────────────┐   │          │          │                            │
│      │    GCS       │   │          │          │                            │
│      │ Yer Kontrol  │◄──┘          │          │                            │
│      │  İstasyonu   │              │          │                            │
│      └──────────────┘              │          │                            │
│              │                     │          │                            │
│              │                     ▼          │                            │
│              │          ┌──────────────┐      │                            │
│              │          │   UYDU       │      │                            │
│              │          │ (Starlink/   │      │                            │
│              │          │  TURKSAT)    │      │                            │
│              │          └──────────────┘      │                            │
│              │                     │          │                            │
│              ▼                     ▼          ▼                            │
│      ┌───────────────────────────────────────────────────┐                │
│      │            MERKEZİ KOMUTA KONTROL                 │                │
│      │       (Deniz Kuvvetleri Komutanlığı)              │                │
│      └───────────────────────────────────────────────────┘                │
│                                                                             │
└─────────────────────────────────────────────────────────────────────────────┘
```

### 5.2 Datalink Özellikleri

| Parametre | LOS Link | SATCOM | Mesh |
|-----------|----------|--------|------|
| Frekans | C-Band (5 GHz) | Ku-Band (14 GHz) | 2.4/5.8 GHz |
| Veri Hızı | 10 Mbps | 2 Mbps | 50 Mbps |
| Menzil | 50 km (LOS) | Global | 10 km (araç arası) |
| Gecikme | < 50 ms | 500-800 ms | < 20 ms |
| Şifreleme | AES-256 | AES-256 | AES-256 |
| Protokol | STANAG 4586 | DVB-S2 | 802.11ax/Wi-Fi 6 |

---

## 6. YEDEKLİLİK VE GÜVENİLİRLİK

### 6.1 Yedeklilik Stratejisi

| Kritik Sistem | Yedeklilik | Failover Süresi |
|---------------|------------|-----------------|
| GPS | Dual + INS yedek | < 100 ms |
| İletişim | 3 bağımsız link | Otomatik |
| Güç | Batarya yedek | Kesintisiz |
| GNC İşlemci | Hot standby | < 50 ms |
| Aktüatörler | Mekanik yedek | < 500 ms |

### 6.2 FMEA Özeti

| Arıza Modu | Olasılık | Şiddet | RPN | Önlem |
|------------|----------|--------|-----|-------|
| GPS kaybı | Düşük | Orta | 48 | INS yedek |
| Motor arızası | Çok Düşük | Yüksek | 36 | Drift modu |
| Komut kaybı | Orta | Yüksek | 72 | Otonom devir |
| Sensör arızası | Düşük | Orta | 36 | Çoklu sensör |
| Yazılım çökmesi | Düşük | Kritik | 60 | Watchdog, restart |

---

## 7. TEST VE DOĞRULAMA MİMARİSİ

### 7.1 Test Seviyeleri

```
┌─────────────────────────────────────────────────────────────────┐
│                    TEST PİRAMİDİ                                │
├─────────────────────────────────────────────────────────────────┤
│                                                                 │
│                       ▲                                         │
│                      /│\    Kabul Testleri (Deniz)             │
│                     / │ \   - Gerçek ortam                     │
│                    /  │  \  - Tam entegrasyon                  │
│                   /   │   \                                     │
│                  /────┼────\                                    │
│                 /     │     \  Sistem Entegrasyon              │
│                /      │      \ - HIL simülasyon                │
│               /       │       \- Subsistem etkileşimi          │
│              /────────┼────────\                                │
│             /         │         \ Alt Sistem Test              │
│            /          │          \- Birim entegrasyonu         │
│           /           │           \- Fonksiyonel test          │
│          /────────────┼────────────\                            │
│         /             │             \ Birim Test               │
│        /              │              \- Yazılım modülleri      │
│       /               │               \- Donanım kartları      │
│      /────────────────┴────────────────\                        │
│                                                                 │
└─────────────────────────────────────────────────────────────────┘
```

---

## 8. SİBER GÜVENLİK MİMARİSİ

### 8.1 Güvenlik Katmanları

```
┌─────────────────────────────────────────────────────────────────┐
│                   SİBER GÜVENLİK MİMARİSİ                       │
├─────────────────────────────────────────────────────────────────┤
│                                                                 │
│  ┌─────────────────────────────────────────────────────────┐   │
│  │ KATMAN 5: Fiziksel Güvenlik                              │   │
│  │ - Tamper-resistant donanım                               │   │
│  │ - Şifreli bellek                                         │   │
│  └─────────────────────────────────────────────────────────┘   │
│  ┌─────────────────────────────────────────────────────────┐   │
│  │ KATMAN 4: İletişim Güvenliği                             │   │
│  │ - End-to-end şifreleme (AES-256)                         │   │
│  │ - Frekans atlamalı yayın                                 │   │
│  └─────────────────────────────────────────────────────────┘   │
│  ┌─────────────────────────────────────────────────────────┐   │
│  │ KATMAN 3: Yazılım Güvenliği                              │   │
│  │ - Secure boot                                            │   │
│  │ - Code signing                                           │   │
│  │ - Runtime integrity check                                │   │
│  └─────────────────────────────────────────────────────────┘   │
│  ┌─────────────────────────────────────────────────────────┐   │
│  │ KATMAN 2: Veri Güvenliği                                 │   │
│  │ - Şifreli depolama                                       │   │
│  │ - Secure delete                                          │   │
│  └─────────────────────────────────────────────────────────┘   │
│  ┌─────────────────────────────────────────────────────────┐   │
│  │ KATMAN 1: Erişim Kontrolü                                │   │
│  │ - Çok faktörlü kimlik doğrulama                          │   │
│  │ - Rol tabanlı erişim (RBAC)                              │   │
│  └─────────────────────────────────────────────────────────┘   │
│                                                                 │
└─────────────────────────────────────────────────────────────────┘
```

---

*Belge Sonu - Sistem Mimarisi v1.0*
