# Kamikaze IDA - Sürü Koordinasyon Sistemi
## 5 Araçlık Sürü Operasyonları Tasarım Belgesi

**Proje Kodu:** KMK-IDA-001  
**Versiyon:** 1.0  
**Tarih:** Aralık 2026

---

## 1. YÖNETİCİ ÖZETİ

Bu belge, 5 adet Kamikaze IDA aracından oluşan sürü (swarm) sisteminin koordinasyon, iletişim ve taktik operasyon özelliklerini tanımlar. Sürü sistemi, dağıtık karar verme, dinamik görev tahsisi ve koordineli saldırı yetenekleri ile donatılmıştır.

---

## 2. SÜRÜ YAPILANDIRMASI

### 2.1 Araç Tanımlamaları

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                     5 ARAÇLIK SÜRÜ YAPILANDIRMASI                           │
├─────────────────────────────────────────────────────────────────────────────┤
│                                                                             │
│                           ┌─────────┐                                       │
│                           │  IDA-1  │                                       │
│                           │ (LİDER) │                                       │
│                           │ SCOUT   │                                       │
│                           └────┬────┘                                       │
│                                │                                            │
│              ┌─────────────────┼─────────────────┐                          │
│              │                 │                 │                          │
│        ┌─────▼─────┐     ┌─────▼─────┐     ┌─────▼─────┐                   │
│        │   IDA-2   │     │   IDA-3   │     │   IDA-4   │                   │
│        │ ATTACKER  │     │ ATTACKER  │     │ ATTACKER  │                   │
│        │  (Sol)    │     │ (Merkez)  │     │  (Sağ)    │                   │
│        └───────────┘     └───────────┘     └───────────┘                   │
│                                │                                            │
│                          ┌─────▼─────┐                                      │
│                          │   IDA-5   │                                      │
│                          │   DECOY   │                                      │
│                          │  /RELAY   │                                      │
│                          └───────────┘                                      │
│                                                                             │
└─────────────────────────────────────────────────────────────────────────────┘
```

### 2.2 Araç Rolleri ve Görevleri

| Araç ID | Rol | Birincil Görev | İkincil Görev |
|---------|-----|----------------|---------------|
| **IDA-1** | Lider/Keşif | Hedef tespiti, sürü koordinasyonu | Saldırı (gerekirse) |
| **IDA-2** | Saldırı (Sol) | Birincil hedef angajmanı | Yedek keşif |
| **IDA-3** | Saldırı (Merkez) | Birincil hedef angajmanı | Lider yedeği |
| **IDA-4** | Saldırı (Sağ) | Birincil hedef angajmanı | Yedek keşif |
| **IDA-5** | Aldatma/Röle | Düşman savunmasını çekme | İletişim rölesi |

### 2.3 Rol Tanımları

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                           ROL ÖZELLİKLERİ                                   │
├─────────────────────────────────────────────────────────────────────────────┤
│                                                                             │
│  🔷 LİDER (LEADER)                                                          │
│  ├─ Sürü koordinasyon merkezi                                               │
│  ├─ Hedef önceliklendirme kararları                                         │
│  ├─ Formasyon komutları                                                     │
│  └─ GCS ile birincil iletişim                                               │
│                                                                             │
│  🎯 SALDIRICI (ATTACKER)                                                    │
│  ├─ Hedef angajmanı                                                         │
│  ├─ Terminal rehberlik                                                      │
│  ├─ Hedef takibi                                                            │
│  └─ Çoklu hedef senaryolarında bağımsız operasyon                           │
│                                                                             │
│  🔍 KEŞİF (SCOUT)                                                           │
│  ├─ İleri keşif                                                             │
│  ├─ Hedef tespiti ve sınıflandırma                                          │
│  ├─ Sensör verisi paylaşımı                                                 │
│  └─ Erken uyarı                                                             │
│                                                                             │
│  🎭 ALDATMA (DECOY)                                                         │
│  ├─ Radar yansıtıcı ile büyük imza                                          │
│  ├─ Düşman savunma sistemlerini çekme                                       │
│  ├─ ECM/jamming (opsiyonel)                                                 │
│  └─ Feda edilebilir rol                                                     │
│                                                                             │
│  📡 RÖLE (RELAY)                                                            │
│  ├─ İletişim mesafesi uzatma                                                │
│  ├─ Veri aktarımı                                                           │
│  └─ Yedek komuta bağlantısı                                                 │
│                                                                             │
└─────────────────────────────────────────────────────────────────────────────┘
```

---

## 3. İLETİŞİM MİMARİSİ

### 3.1 Mesh Network Topolojisi

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                      MESH NETWORK TOPOLOJİSİ                                │
├─────────────────────────────────────────────────────────────────────────────┤
│                                                                             │
│                              ☁️ SATCOM                                      │
│                                 │                                           │
│                                 │                                           │
│                           ┌─────▼─────┐                                     │
│                           │    GCS    │                                     │
│                           │ (Kontrol) │                                     │
│                           └─────┬─────┘                                     │
│                                 │ C-Band (50km)                             │
│                                 │                                           │
│         ┌───────────────────────┼───────────────────────┐                   │
│         │                       │                       │                   │
│    ┌────▼────┐             ┌────▼────┐             ┌────▼────┐             │
│    │  IDA-1  │◄───────────►│  IDA-3  │◄───────────►│  IDA-5  │             │
│    │ (Lider) │   Mesh      │(Merkez) │    Mesh     │ (Röle)  │             │
│    └────┬────┘  (10km)     └────┬────┘   (10km)    └────┬────┘             │
│         │                       │                       │                   │
│         │    ┌──────────────────┼──────────────────┐    │                   │
│         │    │                  │                  │    │                   │
│    ┌────▼────▼────┐        ┌────▼────┐        ┌────▼────▼────┐             │
│    │    IDA-2     │◄──────►│  IDA-3  │◄──────►│    IDA-4     │             │
│    │   (Sol)      │        │         │        │   (Sağ)      │             │
│    └──────────────┘        └─────────┘        └──────────────┘             │
│                                                                             │
│  Bağlantı Tipi:                                                            │
│  ═══════ Mesh P2P (Wi-Fi 6, 10km, 50 Mbps)                                │
│  ─────── C-Band Datalink (50km, 10 Mbps)                                   │
│  ─ ─ ─ ─ SATCOM Yedek (Global, 2 Mbps)                                     │
│                                                                             │
└─────────────────────────────────────────────────────────────────────────────┘
```

### 3.2 İletişim Protokolleri

| Protokol | Kullanım | Frekans | Menzil | Veri Hızı |
|----------|----------|---------|--------|-----------|
| **Mesh P2P** | Araç-araç | 5.8 GHz | 10 km | 50 Mbps |
| **C-Band** | GCS bağlantısı | 5 GHz | 50 km | 10 Mbps |
| **SATCOM** | Yedek/uzak | Ku-Band | Global | 2 Mbps |
| **UHF Beacon** | Acil durum | 400 MHz | 100 km | 9.6 kbps |

### 3.3 Mesaj Tipleri

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                        SÜRÜ MESAJ TİPLERİ                                   │
├─────────────────────────────────────────────────────────────────────────────┤
│                                                                             │
│  📍 HEARTBEAT (10 Hz)                                                       │
│  ├─ Araç ID, Pozisyon, Hız, Heading                                        │
│  ├─ Durum (sağlık, yakıt, silah)                                           │
│  └─ Rol ve atanmış hedef                                                   │
│                                                                             │
│  🎯 TARGET_SHARE (Olay bazlı)                                              │
│  ├─ Hedef ID, Pozisyon, Hız, Tip                                           │
│  ├─ Tehdit seviyesi                                                        │
│  └─ Sensör kaynağı ve güven                                                │
│                                                                             │
│  📋 TASK_ASSIGN (Olay bazlı)                                               │
│  ├─ Kaynak araç, Hedef araç                                                │
│  ├─ Görev tipi (ATTACK, TRACK, DECOY)                                      │
│  └─ Hedef ID ve parametreler                                               │
│                                                                             │
│  🔄 FORMATION_CMD (1 Hz)                                                   │
│  ├─ Formasyon tipi                                                         │
│  ├─ Referans pozisyon                                                      │
│  └─ Araç bazlı offset                                                      │
│                                                                             │
│  ⚠️ ALERT (Olay bazlı)                                                     │
│  ├─ Uyarı tipi (tehdit, arıza, kayıp)                                      │
│  ├─ Kaynak ve şiddet                                                       │
│  └─ Önerilen aksiyon                                                       │
│                                                                             │
│  ✅ ACK (Her kritik mesaj için)                                            │
│  ├─ Orijinal mesaj ID                                                      │
│  └─ Alım durumu                                                            │
│                                                                             │
└─────────────────────────────────────────────────────────────────────────────┘
```

---

## 4. FORMASYON TİPLERİ

### 4.1 Seyir Formasyonu (Cruise Formation)

```
                    Hareket Yönü
                        ▲
                        │
                   ┌────┴────┐
                   │  IDA-1  │  (Lider, +2000m önde)
                   │  SCOUT  │
                   └─────────┘
                        │
                        │ 1500m
                        │
        ┌───────────────┼───────────────┐
        │               │               │
   ┌────┴────┐    ┌────┴────┐    ┌────┴────┐
   │  IDA-2  │    │  IDA-3  │    │  IDA-4  │
   │ ATTACKER│    │ ATTACKER│    │ ATTACKER│
   └─────────┘    └─────────┘    └─────────┘
        │               │               │
        └───────500m────┴────500m───────┘
                        │
                        │ 1000m
                        │
                   ┌────┴────┐
                   │  IDA-5  │  (Arkada, röle pozisyonu)
                   │ RELAY   │
                   └─────────┘

Parametreler:
- Araç arası minimum mesafe: 500m
- Lider-ana grup mesafesi: 1500m
- Röle-ana grup mesafesi: 1000m
- Toplam derinlik: ~4500m
- Toplam genişlik: ~1000m
```

### 4.2 Arama Formasyonu (Search Formation)

```
                    Tarama Yönü
                        ▲
                        │

   ┌─────────┐    ┌─────────┐    ┌─────────┐    ┌─────────┐    ┌─────────┐
   │  IDA-1  │    │  IDA-2  │    │  IDA-3  │    │  IDA-4  │    │  IDA-5  │
   │  SCOUT  │    │ ATTACKER│    │ ATTACKER│    │ ATTACKER│    │  SCOUT  │
   └─────────┘    └─────────┘    └─────────┘    └─────────┘    └─────────┘
        │              │              │              │              │
        └──── 2km ─────┴──── 2km ─────┴──── 2km ─────┴──── 2km ─────┘

Parametreler:
- Hat formasyonu
- Araç arası mesafe: 2000m
- Toplam tarama genişliği: 8000m
- Radar kapsama örtüşmesi: %20
```

### 4.3 Saldırı Formasyonu (Attack Formation)

```
                    HEDEF
                      🚢
                      │
                      │
        ──────────────┼──────────────
                     ╱│╲
                    ╱ │ ╲
                   ╱  │  ╲
                  ╱   │   ╲
           ┌────╱────┐│┌────╲────┐
           │  IDA-2  │││  IDA-4  │
           │LEFT FLANK│││RIGHT FLANK
           └─────────┘│└─────────┘
                 ╲    │    ╱
                  ╲   │   ╱
              ┌────╲──┴──╱────┐
              │     IDA-3     │
              │    CENTER     │
              └───────────────┘
                      │
                      │
              ┌───────┴───────┐
              │     IDA-1     │  (Koordinasyon, yedek)
              │   COMMANDER   │
              └───────────────┘
                      │
              ┌───────┴───────┐
              │     IDA-5     │  (Aldatma, önden)
              │     DECOY     │
              └───────────────┘
                      │
                      ▼
              Düşman Savunması

Saldırı Açıları:
- IDA-5 (Decoy): 0° (doğrudan, ilk)
- IDA-2: -30° (sol kanat)
- IDA-3: 0° (merkez, ana saldırı)
- IDA-4: +30° (sağ kanat)
- Zaman farkı: 5-10 saniye aralıklarla
```

### 4.4 Çoklu Hedef Formasyonu

```
                HEDEF-1 🚢              HEDEF-2 🚢
                    │                       │
                    │                       │
              ┌─────┴─────┐           ┌─────┴─────┐
              │   IDA-2   │           │   IDA-4   │
              │ ATTACKER  │           │ ATTACKER  │
              └───────────┘           └───────────┘
                    │                       │
                    └───────────┬───────────┘
                                │
                          ┌─────┴─────┐
                          │   IDA-3   │  (Yüksek öncelikli hedefe)
                          │ ATTACKER  │
                          └───────────┘
                                │
                          ┌─────┴─────┐
                          │   IDA-1   │  (Koordinasyon)
                          │  LEADER   │
                          └───────────┘
                                │
                          ┌─────┴─────┐
                          │   IDA-5   │  (İletişim rölesi)
                          │   RELAY   │
                          └───────────┘

Hedef Tahsisi:
- 2 hedef senaryosu: 2+2+1 (koordinatör)
- 3 hedef senaryosu: 1+1+1+1 (koordinatör) + 1 (yedek)
```

---

## 5. KOORDİNASYON ALGORİTMALARI

### 5.1 Lider Seçimi (Leader Election)

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                      LİDER SEÇİM ALGORİTMASI                                │
├─────────────────────────────────────────────────────────────────────────────┤
│                                                                             │
│  Öncelik Kriterleri (ağırlıklı):                                           │
│  ───────────────────────────────                                           │
│  1. Sensör Kapasitesi (w=0.30)                                             │
│     - Radar aktif ve çalışır: +100                                         │
│     - EO/IR aktif: +50                                                     │
│                                                                             │
│  2. İletişim Kalitesi (w=0.25)                                             │
│     - GCS bağlantı gücü: 0-100                                             │
│     - Diğer araçlara bağlantı sayısı: x20                                  │
│                                                                             │
│  3. Kaynak Durumu (w=0.20)                                                 │
│     - Yakıt seviyesi: 0-100 (%)                                            │
│     - Batarya seviyesi: 0-100 (%)                                          │
│                                                                             │
│  4. Pozisyon (w=0.15)                                                      │
│     - Merkeze yakınlık: 0-100                                              │
│     - Hedefe uygun açı: 0-100                                              │
│                                                                             │
│  5. Araç ID (w=0.10)                                                       │
│     - Düşük ID tercih (tie-breaker)                                        │
│                                                                             │
│  Lider Skoru = Σ (kriter × ağırlık)                                        │
│                                                                             │
│  Seçim Kuralları:                                                          │
│  ────────────────                                                          │
│  - Her 5 saniyede skor yayını                                              │
│  - En yüksek skorlu araç lider                                             │
│  - Lider kaybında 2 saniye içinde yeni seçim                               │
│  - Minimum 3 araç onayı gerekli                                            │
│                                                                             │
└─────────────────────────────────────────────────────────────────────────────┘
```

### 5.2 Hedef Tahsisi (Task Allocation)

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                   HUNGARIAN ALGORİTMASI İLE HEDEF TAHSİSİ                   │
├─────────────────────────────────────────────────────────────────────────────┤
│                                                                             │
│  Maliyet Matrisi Hesaplama:                                                │
│  ─────────────────────────                                                 │
│                                                                             │
│           │ Hedef-1  │ Hedef-2  │ Hedef-3  │                               │
│  ─────────┼──────────┼──────────┼──────────┤                               │
│  IDA-2    │   C(2,1) │   C(2,2) │   C(2,3) │                               │
│  IDA-3    │   C(3,1) │   C(3,2) │   C(3,3) │                               │
│  IDA-4    │   C(4,1) │   C(4,2) │   C(4,3) │                               │
│                                                                             │
│  Maliyet Fonksiyonu C(i,j):                                                │
│  ─────────────────────────                                                 │
│  C(i,j) = w₁×Mesafe + w₂×(1-Tehdit) + w₃×Açı_Sapması + w₄×Yakıt_Gereksinimi│
│                                                                             │
│  Ağırlıklar:                                                               │
│  - w₁ = 0.35 (mesafe)                                                      │
│  - w₂ = 0.30 (tehdit önceliği - düşük tehdit = yüksek maliyet)            │
│  - w₃ = 0.20 (yaklaşım açısı)                                              │
│  - w₄ = 0.15 (yakıt)                                                       │
│                                                                             │
│  Özel Kurallar:                                                            │
│  ─────────────                                                             │
│  - Yüksek değerli hedef (Carrier): minimum 2 araç                          │
│  - Destroyer: minimum 2 araç                                               │
│  - Fırkateyn: 1-2 araç                                                     │
│  - Küçük gemi: 1 araç                                                      │
│                                                                             │
└─────────────────────────────────────────────────────────────────────────────┘
```

### 5.3 Çarpışma Önleme (Collision Avoidance)

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                      ÇARPIŞMA ÖNLEME SİSTEMİ                                │
├─────────────────────────────────────────────────────────────────────────────┤
│                                                                             │
│  Güvenlik Bölgeleri:                                                       │
│  ──────────────────                                                        │
│                                                                             │
│                    ┌─────────────────────┐                                 │
│                    │   UZAK BÖLGE        │  > 500m                         │
│                    │   (Normal operasyon)│                                 │
│                    │   ┌─────────────┐   │                                 │
│                    │   │ YAKIN BÖLGE │   │  200-500m                       │
│                    │   │ (Dikkat)    │   │                                 │
│                    │   │  ┌───────┐  │   │                                 │
│                    │   │  │KRİTİK │  │   │  < 200m                         │
│                    │   │  │(Kaçın)│  │   │                                 │
│                    │   │  │  🚤   │  │   │                                 │
│                    │   │  └───────┘  │   │                                 │
│                    │   └─────────────┘   │                                 │
│                    └─────────────────────┘                                 │
│                                                                             │
│  Kaçınma Kuralları:                                                        │
│  ─────────────────                                                         │
│  1. UZAK (>500m): Normal operasyon                                         │
│  2. YAKIN (200-500m): Hız ve yön izleme, uyarı                            │
│  3. KRİTİK (<200m): Otomatik kaçınma manevrası                            │
│                                                                             │
│  Kaçınma Önceliği:                                                         │
│  ────────────────                                                          │
│  - Düşük ID'li araç yoluna devam eder                                     │
│  - Yüksek ID'li araç sağa kaçınır                                         │
│  - Terminal fazdaki araç her zaman öncelikli                               │
│                                                                             │
│  Velocity Obstacle (VO) Yöntemi:                                           │
│  ───────────────────────────────                                           │
│  - Her araç için hız engel kümesi hesaplanır                              │
│  - Güvenli hız vektörü seçilir                                            │
│  - 10 Hz güncelleme                                                        │
│                                                                             │
└─────────────────────────────────────────────────────────────────────────────┘
```

---

## 6. TAKTİK SENARYOLAR

### 6.1 Senaryo 1: Tek Yüksek Değerli Hedef (HVT)

```
┌─────────────────────────────────────────────────────────────────────────────┐
│              SENARYO 1: TEK UÇAK GEMİSİ SALDIRISI                           │
├─────────────────────────────────────────────────────────────────────────────┤
│                                                                             │
│  Hedef: Uçak Gemisi (Carrier)                                              │
│  Tehdit Seviyesi: KRİTİK                                                   │
│  Savunma: CIWS, RAM, Eskort gemileri                                       │
│                                                                             │
│  Faz 1 - Tespit (T+0):                                                     │
│  ────────────────────                                                      │
│  - IDA-1 (Scout) hedefi tespit eder                                        │
│  - Pozisyon ve savunma bilgisi paylaşılır                                  │
│  - Saldırı formasyonuna geçiş komutu                                       │
│                                                                             │
│  Faz 2 - Yaklaşma (T+2dk):                                                 │
│  ───────────────────────                                                   │
│  - IDA-5 (Decoy) öne geçer, radar yansıtıcı aktif                          │
│  - Düşman radarı aldatmaya kilitlenir                                      │
│  - Ana saldırı grubu düşük profilde yaklaşır                               │
│                                                                             │
│  Faz 3 - Doyurma Saldırısı (T+5dk):                                        │
│  ─────────────────────────────────                                         │
│  T+5:00 - IDA-5 ilk dalış (decoy, CIWS'i meşgul eder)                      │
│  T+5:05 - IDA-2 sol kanat saldırısı (30° sol)                              │
│  T+5:08 - IDA-4 sağ kanat saldırısı (30° sağ)                              │
│  T+5:10 - IDA-3 merkez saldırısı (ana darbe)                               │
│  T+5:15 - IDA-1 yedek/değerlendirme                                        │
│                                                                             │
│  Beklenen Sonuç:                                                           │
│  ───────────────                                                           │
│  - CIWS maksimum 2-3 hedefi karşılayabilir                                │
│  - Minimum 2-3 isabet beklenir                                             │
│  - 400-600 kg patlayıcı ile kritik hasar                                   │
│                                                                             │
└─────────────────────────────────────────────────────────────────────────────┘
```

### 6.2 Senaryo 2: Çoklu Hedef

```
┌─────────────────────────────────────────────────────────────────────────────┐
│              SENARYO 2: FİLO SALDIRISI (3 GEMİ)                             │
├─────────────────────────────────────────────────────────────────────────────┤
│                                                                             │
│  Hedefler:                                                                 │
│  - Hedef A: Destroyer (Yüksek tehdit)                                      │
│  - Hedef B: Fırkateyn (Orta tehdit)                                        │
│  - Hedef C: Lojistik gemi (Düşük tehdit)                                   │
│                                                                             │
│  Tahsis Stratejisi:                                                        │
│  ─────────────────                                                         │
│                                                                             │
│       Hedef A (Destroyer)      Hedef B (Fırkateyn)                         │
│            🚢                       🚢                                      │
│           / \                       │                                       │
│          /   \                      │                                       │
│      IDA-2   IDA-3               IDA-4                                     │
│                                                                             │
│                        Hedef C (Lojistik)                                  │
│                             🚢                                              │
│                             │                                               │
│                           IDA-5                                             │
│                                                                             │
│                          IDA-1 (Koordinasyon + Yedek)                      │
│                                                                             │
│  Öncelik Sırası:                                                           │
│  ───────────────                                                           │
│  1. Destroyer (en büyük tehdit, 2 araç)                                    │
│  2. Fırkateyn (orta tehdit, 1 araç)                                        │
│  3. Lojistik (düşük tehdit, 1 araç)                                        │
│                                                                             │
│  Zamanlama:                                                                │
│  ──────────                                                                │
│  - Tüm saldırılar eşzamanlı (±3 saniye)                                    │
│  - Savunma sistemlerinin koordinasyonunu engeller                          │
│                                                                             │
└─────────────────────────────────────────────────────────────────────────────┘
```

### 6.3 Senaryo 3: Liman Ablukası

```
┌─────────────────────────────────────────────────────────────────────────────┐
│              SENARYO 3: LİMAN GİRİŞİ ABLUKASI                              │
├─────────────────────────────────────────────────────────────────────────────┤
│                                                                             │
│                          KARA                                              │
│         ════════════════════════════════════════                           │
│                    │         │                                             │
│                    │  LİMAN  │                                             │
│                    │         │                                             │
│         ───────────┘         └───────────                                  │
│                                                                             │
│              IDA-2 ←─────────────→ IDA-4                                   │
│                      Devriye Hattı                                         │
│                          │                                                 │
│                       IDA-3                                                │
│                     (Merkez)                                               │
│                          │                                                 │
│                       IDA-1                                                │
│                    (Koordinatör)                                           │
│                          │                                                 │
│                       IDA-5                                                │
│                      (Röle)                                                │
│                          │                                                 │
│                         GCS                                                │
│                                                                             │
│  Operasyon Modu:                                                           │
│  ───────────────                                                           │
│  - Devriye: IDA-2 ve IDA-4 yatay tarama                                   │
│  - Bekleme: IDA-1 ve IDA-3 loiter                                         │
│  - Hedef çıkışında: Otomatik angajman                                      │
│  - Dayanıklılık: 6+ saat                                                   │
│                                                                             │
└─────────────────────────────────────────────────────────────────────────────┘
```

---

## 7. ARIZA YÖNETİMİ

### 7.1 Araç Kaybı Senaryoları

| Kayıp Araç | Etki | Yeniden Yapılanma |
|------------|------|-------------------|
| **IDA-1 (Lider)** | Yüksek | IDA-3 liderliği devralır |
| **IDA-2 (Sol)** | Orta | IDA-3 veya IDA-4 görevi üstlenir |
| **IDA-3 (Merkez)** | Orta | IDA-2 ve IDA-4 paylaşır |
| **IDA-4 (Sağ)** | Orta | IDA-2 veya IDA-3 görevi üstlenir |
| **IDA-5 (Röle)** | Düşük | Doğrudan GCS iletişimine geçiş |

### 7.2 Degradasyon Modları

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                      DEGRADASYON MODLARI                                    │
├─────────────────────────────────────────────────────────────────────────────┤
│                                                                             │
│  5 Araç (Tam Kapasite):                                                    │
│  ─────────────────────                                                     │
│  - Tüm formasyonlar mümkün                                                 │
│  - Çoklu hedef kapasitesi: 3                                               │
│  - Rol çeşitliliği: Tam                                                    │
│                                                                             │
│  4 Araç (Degraded-1):                                                      │
│  ─────────────────────                                                     │
│  - Decoy rolü kaldırılır                                                   │
│  - Çoklu hedef kapasitesi: 2-3                                             │
│  - Saldırı etkinliği: %80                                                  │
│                                                                             │
│  3 Araç (Degraded-2):                                                      │
│  ─────────────────────                                                     │
│  - Hat formasyonu                                                          │
│  - Çoklu hedef kapasitesi: 2                                               │
│  - Saldırı etkinliği: %60                                                  │
│                                                                             │
│  2 Araç (Minimum):                                                         │
│  ────────────────                                                          │
│  - Yalnızca tek hedef                                                      │
│  - Basit koordinasyon                                                      │
│  - Saldırı etkinliği: %40                                                  │
│                                                                             │
│  1 Araç (Solo):                                                            │
│  ─────────────                                                             │
│  - Sürü modu devre dışı                                                    │
│  - Bağımsız operasyon                                                      │
│  - Standart USV davranışı                                                  │
│                                                                             │
└─────────────────────────────────────────────────────────────────────────────┘
```

---

## 8. PERFORMANS METRİKLERİ

### 8.1 Sürü Etkinlik Metrikleri

| Metrik | Hedef | Ölçüm |
|--------|-------|-------|
| **Senkronizasyon Hatası** | < 100 ms | Zaman farkı |
| **Pozisyon Hatası** | < 10 m | RMS sapma |
| **İletişim Gecikmesi** | < 50 ms | Round-trip time |
| **Hedef Tahsis Süresi** | < 2 s | Karar zamanı |
| **Formasyon Geçiş Süresi** | < 30 s | Kararlı duruma |
| **Paket Kayıp Oranı** | < 1% | Mesh network |

### 8.2 Taktik Performans

| Senaryo | Beklenen İsabet | Toplam Hasar |
|---------|-----------------|--------------|
| Tek HVT (5 araç) | 3-4 / 5 | 450-600 kg |
| Çoklu hedef (3 gemi) | 4-5 / 5 | Dağıtık |
| Doyurma saldırısı | 2-3 / 5 | CIWS aşımı |

---

## 9. MALİYET ANALİZİ (5 ARAÇLIK SÜRÜ)

### 9.1 Birim Maliyetler

| Kalem | Birim ($) | 5 Adet ($) |
|-------|-----------|------------|
| Araç (standart) | 64,100 | 320,500 |
| Mesh network modülü | 1,500 | 7,500 |
| Sürü yazılım lisansı | 2,000 | 10,000 |
| Ek sensör (lider) | 3,000 | 3,000 |
| Decoy paketi | 2,500 | 2,500 |
| **TOPLAM** | | **$343,500** |

### 9.2 Operasyonel Karşılaştırma

| Yöntem | Maliyet | Beklenen Hasar |
|--------|---------|----------------|
| 5 Kamikaze IDA sürüsü | $343,500 | Yüksek (3-4 isabet) |
| 2 Harpoon füzesi | $2,800,000 | Orta (1-2 isabet) |
| 1 NSM füzesi | $2,000,000 | Orta (1 isabet) |

---

## 10. SONUÇ

5 araçlık Kamikaze IDA sürüsü, koordineli saldırı yetenekleri ile modern deniz savunma sistemlerini doyurma kapasitesine sahiptir. Dağıtık mimari, tek nokta arızalarına karşı dayanıklılık sağlarken, düşük birim maliyeti yüksek adet kullanımını mümkün kılmaktadır.

---

*Belge Sonu - Sürü Koordinasyon v1.0*
