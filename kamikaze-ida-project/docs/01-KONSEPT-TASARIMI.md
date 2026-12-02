# KAMİKAZE IDA - KONSEPT TASARIMI

## 1. REFERANS SİSTEMLER

### 1.1 ASELSAN ALBATROS-S (Kamikaze IDA - KİDA)
Türkiye'nin milli kamikaze insansız deniz aracı sistemi.

| Özellik | Değer |
|---------|-------|
| Üretici | ASELSAN |
| Platform Tipi | Kamikaze IDA (KİDA) |
| Uzunluk | 7.2 metre |
| Ağırlık | 2,200 kg |
| Savaş Başlığı | 200 kg patlayıcı |
| Menzil | 200+ deniz mili |
| Hız | 40+ knot |
| Operasyon Süresi | 10+ saat |
| Sürü Mimarisi | **MERKEZİ KONTROLDEN BAĞIMSIZ (DAĞITIK)** |
| Haberleşme | Örgü (Mesh) RF + Uydu + 4G/LTE |

**ALBATROS-S Temel Felsefesi:**
- **Merkezi kontrolden bağımsız** sürü formasyonu
- Görevlerin sürü unsurları arasında **otonom paylaşımı**
- Sürüdeki **eksilmelere karşı göreve devam** edebilme
- Homojen ve **heterojen dağıtık mimari** (ALBATROS-S + MİR IDA)

### 1.2 HAVELSAN SANCAR (Silahlı IDA - SİDA)
Silahlı insansız deniz aracı platformu.

| Özellik | Değer |
|---------|-------|
| Üretici | HAVELSAN |
| Platform Tipi | Silahlı IDA (SİDA) |
| Uzunluk | 12.7 metre |
| Ağırlık | 9 ton |
| Silah Sistemi | RCWS (Uzaktan Kumandalı) |
| Savaş Yönetimi | ADVENT ROTA |
| Navigasyon | BLUEVISION (görüntü tabanlı) |
| GNSS | GNSS-KASK (milli alıcı) |
| Sensör Veri Dağıtımı | SUBSTAR GVDS |

## 2. DAĞITIK SÜRÜ MİMARİSİ

### 2.1 Temel Prensip: Merkezi Kontrolden Bağımsızlık

```
╔══════════════════════════════════════════════════════════════════╗
║           ALBATROS-S DAĞITIK SÜRÜ MİMARİSİ                       ║
║                                                                   ║
║   • Merkezi kontrol birimi YOK                                    ║
║   • Her araç eşit karar yetkisine sahip                          ║
║   • Konsensüs tabanlı koordinasyon                               ║
║   • Bir veya birden fazla araç kaybında görev DEVAM EDER         ║
║   • Dinamik rol atama (görev bazlı)                              ║
╚══════════════════════════════════════════════════════════════════╝
```

### 2.2 Dağıtık vs Merkezi Mimari Karşılaştırması

| Özellik | Merkezi kontrol (eski model) | Dağıtık (ALBATROS-S) |
|---------|---------------------|----------------------|
| Karar verme | Merkezi kontrol birimi | Konsensüs |
| Tek nokta arızası | VAR | YOK |
| Kontrol birimi kaybı | Görev DURUR | Görev DEVAM EDER |
| Ölçeklenebilirlik | Zor | Kolay |
| Gecikme | Yüksek (merkezi darboğaz) | Düşük |
| Esneklik | Düşük | Yüksek |

### 2.3 Sürü Topolojisi (5 Araç)

```
                    KOMUTA MERKEZİ
                    (Görev Atama)
                         |
                         | (Başlangıç görevi)
                         v
    ╔════════════════════════════════════════════════╗
    ║            ÖRGÜ (MESH) AĞI                     ║
    ║                                                 ║
    ║      IDA-A ←────→ IDA-B ←────→ IDA-C          ║
    ║        ↑ ╲         ↑         ╱ ↑              ║
    ║        │   ╲       │       ╱   │              ║
    ║        │     ╲     │     ╱     │              ║
    ║        ↓       ╲   ↓   ╱       ↓              ║
    ║      IDA-D ←────→ IDA-E ←─────────            ║
    ║                                                 ║
    ║   Her düğüm diğer tüm düğümlerle iletişimde   ║
    ╚════════════════════════════════════════════════╝
```

**Not:** Araçlar A, B, C, D, E olarak adlandırılır (numerik sıra ima etmeden).

### 2.4 Dinamik Rol Atama

**Sabit araç rolleri yoktur.** Hiçbir araç "komuta" veya "üst" konumunda değildir.
Roller görev ve duruma göre sürü içinde konsensüsle **dinamik** atanır:

| Araç | Statü | Olası dinamik roller |
|------|-------|----------------------|
| IDA-A | Eşit üye | SCOUT / ENGAGE / RELAY / DECOY / RESERVE |
| IDA-B | Eşit üye | SCOUT / ENGAGE / RELAY / DECOY / RESERVE |
| IDA-C | Eşit üye | SCOUT / ENGAGE / RELAY / DECOY / RESERVE |
| IDA-D | Eşit üye | SCOUT / ENGAGE / RELAY / DECOY / RESERVE |
| IDA-E | Eşit üye | SCOUT / ENGAGE / RELAY / DECOY / RESERVE |

```
┌─────────────────────────────────────────────────────────────┐
│                  DİNAMİK ROL HAVUZU                         │
├─────────────────────────────────────────────────────────────┤
│  ANGAJMAN     : Hedefe en yakın/uygun araç(lar)            │
│  KEŞİF        : Sensör kapasitesi yüksek araç(lar)         │
│  RELAY        : İletişim köprüsü gereken araç              │
│  ALDATMA      : CIWS dikkatini dağıtacak araç(lar)         │
│  YEDEK        : Kayıp durumunda devreye girecek araç       │
└─────────────────────────────────────────────────────────────┘

Rol ataması KRİTERLERİ:
  • Hedefe mesafe
  • Mevcut batarya/yakıt durumu
  • Sensör sağlığı
  • Silah durumu (armed/safe)
  • İletişim kalitesi
```

### 2.5 Konsensüs Mekanizması

```
┌──────────────────────────────────────────────────────────┐
│              KONSENSÜS TABANLI KARAR VERME               │
├──────────────────────────────────────────────────────────┤
│                                                          │
│  1. HERHANGİ BİR ARAÇ hedef tespit eder                 │
│                    ↓                                     │
│  2. Hedef bilgisini TÜM SÜRÜYE yayınlar                 │
│                    ↓                                     │
│  3. Her araç KENDİ UYGUNLUĞUNU hesaplar                 │
│     (mesafe, durum, kapasite)                           │
│                    ↓                                     │
│  4. Uygunluk skorları PAYLAŞILIR                        │
│                    ↓                                     │
│  5. EN UYGUN ARAÇ(LAR) otomatik belirlenir              │
│     (Byzantine Fault Tolerant konsensüs)                │
│                    ↓                                     │
│  6. Seçilen araç(lar) ANGAJMANA geçer                   │
│     Diğerleri DESTEK rolü alır                          │
│                                                          │
└──────────────────────────────────────────────────────────┘
```

## 3. PLATFORM TASARIMI

### 3.1 Fiziksel Özellikler

```
+------------------------------------------+
|           KAMİKAZE IDA (KİDA)            |
+------------------------------------------+
| Uzunluk        : 7.2 m                   |
| Genişlik       : 2.0 m                   |
| Yükseklik      : 1.8 m (su üstü)         |
| Deplasman      : 2,200 kg                |
| Savaş Başlığı  : 200 kg (HE/Tandem)      |
| Faydalı Yük    : ≥ 250 kg                |
+------------------------------------------+
| PERFORMANS                               |
+------------------------------------------+
| Max Hız        : ≥ 40 knot               |
| Seyir Hızı     : 30 knot                 |
| Saldırı Hızı   : 40+ knot                |
| Operasyon      : ≥ 10 saat               |
| Menzil         : 200+ NM                 |
| Tahrik         : Dizel + Su Jeti         |
+------------------------------------------+
```

### 3.2 Gövde Tasarımı

```
     [RADAR/EO-IR]
          |
    ======|======    <-- Sensör Mast
   /      |      \
  /   +-------+   \
 /    |  INS  |    \
|     | GNSS  |     |
|  +--+-------+--+  |
|  |   AVIYONIK  |  |   <-- Elektronik Kompartıman
|  |   HABERLEŞME|  |       (Dağıtık işlem ünitesi)
|  +-------------+  |
|  |             |  |
|  |   YAKIT    |  |   <-- Dizel
|  |             |  |
|  +-------------+  |
|  |   SAVAŞ    |  |
|  |   BAŞLIĞI  |  |   <-- 200 kg HE
|  |   (200kg)  |  |
|  +-------------+  |
   \             /
    \===========/ 
         ||
    [SU JETİ]          <-- Tahrik Sistemi
```

## 4. FORMASYON YÖNETİMİ

### 4.1 Otonom Formasyon Değişimi

Formasyonlar **merkezi komut olmadan**, sürü içi konsensüsle değişir:

```
SEYİR FORMASYONU                ARAMA FORMASYONU
(Enerji verimli)                (Geniş tarama)

      ●                    ●────●────●────●────●
     / \                   
    ●   ●                  Tetikleyici: Arama bölgesine giriş
   / \   \                 
  ●   ●   ●                


SALDIRI FORMASYONU              DAĞILMA (CIWS Kaçınma)
(Saturasyon)                    (Rastgele dağılım)

    ● ● ●                           ●
      |                        ●         ●
      ●                             ●
      |                                  ●
      ●                        
                               Tetikleyici: CIWS radarı algılandı
Tetikleyici: Hedef teyidi      (ESM uyarısı)
```

### 4.2 Formasyon Geçiş Kuralları

| Mevcut Durum | Tetikleyici | Yeni Formasyon |
|--------------|-------------|----------------|
| Seyir | Arama bölgesine giriş | Arama (çizgi) |
| Arama | Hedef tespiti | Saldırı (ok) |
| Saldırı | CIWS radarı algılandı | Dağılma |
| Herhangi | %50+ kayıp | Yeniden gruplama |
| Herhangi | Görev iptali | Geri çekilme |

## 5. KAYIP TOLERANSI

### 5.1 Degraded Mode Operasyonu

```
┌─────────────────────────────────────────────────────────┐
│              KAYIP TOLERANS MATRİSİ                     │
├──────────┬──────────────────────────────────────────────┤
│ Kayıp    │ Sistem Davranışı                             │
├──────────┼──────────────────────────────────────────────┤
│ 1 araç   │ Görev %100 devam, roller yeniden dağıtılır  │
│ 2 araç   │ Görev %100 devam, kapasite azalır           │
│ 3 araç   │ Görev DEVAM (minimum 2 araç yeterli)        │
│ 4 araç   │ Tek araç bağımsız görev tamamlar            │
│ 5 araç   │ Görev başarısız (tüm sürü kaybı)            │
└──────────┴──────────────────────────────────────────────┘
```

### 5.2 Self-Healing Mekanizması

```
   Normal Durum              Araç Kaybı              Yeniden Yapılanma
                                  
   A ←→ B ←→ C              A ←→ [X] ←→ C            A ←←←←←←←→ C
   ↑         ↑              ↑           ↑            ↑           ↑
   ↓         ↓              ↓           ↓            ↓           ↓
   D ←→ E                   D ←→ E                   D ←←←←←←←→ E
                                  
                            B kaybı algılandı       Mesh yeniden oluştu
                            (2 saniye timeout)       Görev devam ediyor
```

## 6. SENSÖR SİSTEMLERİ

### 6.1 Sensör Paketi

| Sensör | Tip | Menzil | Referans |
|--------|-----|--------|----------|
| Seyir Radarı | X-band | 20 NM | ASELSAN |
| EO Kamera | Full HD | 5 km | - |
| IR Kamera | Termal | 3 km | - |
| GNSS | Anti-jam, çift frekans | - | GNSS-KASK |
| INS | Fiber Optik Jiroskop | - | - |
| ESM | 2-18 GHz | 50 km | - |

### 6.2 Dağıtık Sensör Füzyonu

```
┌────────────────────────────────────────────────────────┐
│          DAĞITIK SENSÖR FÜZYONU                        │
├────────────────────────────────────────────────────────┤
│                                                        │
│  IDA-A: Radar tespiti ──┐                             │
│                         │                              │
│  IDA-B: EO tespiti ─────┼──→ MESH üzerinden paylaşım  │
│                         │           │                  │
│  IDA-C: ESM tespiti ────┘           ↓                  │
│                              ┌──────────────┐          │
│                              │ HER ARAÇTA   │          │
│                              │ YEREL FÜZYON │          │
│                              └──────────────┘          │
│                                     │                  │
│                                     ↓                  │
│                              Ortak Hedef Resmi         │
│                              (Consensus Track)         │
└────────────────────────────────────────────────────────┘
```

## 7. HABERLEŞME SİSTEMİ

### 7.1 Örgü (Mesh) Haberleşme

```
┌──────────────────────────────────────────────────────┐
│              ÖRGÜ TOPOLOJİSİ                         │
├──────────────────────────────────────────────────────┤
│                                                      │
│  • Her araç hem DÜĞÜM hem ROUTER                    │
│  • Çoklu yol (multi-path) redundancy                │
│  • Otomatik rota keşfi                              │
│  • Self-healing (düğüm kaybında yeniden rotalama)   │
│                                                      │
│  Protokol: Taktik Örgüsel Haberleşme (ASELSAN)      │
│  Yedek: Uydu (Dar bant) + 4G/LTE                    │
│                                                      │
└──────────────────────────────────────────────────────┘
```

### 7.2 Haberleşme Modları

| Mod | Kullanım | Bant | Menzil |
|-----|----------|------|--------|
| Mesh RF | Sürü içi, birincil | UHF/L | 20 km |
| Uydu | Ufuk ötesi, komuta | Ku/Ka | Global |
| 4G/LTE | Kıyı yakını, yedek | LTE | 10 km |

## 8. MİSYON PROFİLİ

### 8.1 Dağıtık Görev Akışı

```
[T+0]   FIRLATMA
        • 5 araç bağımsız fırlatılır
        • Mesh ağı otomatik kurulur
              ↓
[T+30]  SÜRÜ OLUŞUMU
        • Araçlar birbirini keşfeder
        • Konsensüs ile formasyon belirlenir
        • Seyir formasyonuna geçiş
              ↓
[T+120] ARAMA BÖLGESİ
        • Çizgi formasyonuna geçiş (konsensüs)
        • Dağıtık sensör taraması
              ↓
[T+150] HEDEF TESPİTİ
        • Tespit eden araç bilgiyi paylaşır
        • Tüm araçlar hedefi doğrular
        • Konsensüs ile hedef teyidi
              ↓
[T+160] GÖREV DAĞITIMI
        • Her araç uygunluk skoru hesaplar
        • En uygun araç(lar) belirlenir (konsensüs)
        • Angajman rolleri atanır
              ↓
[T+170] SALDIRI
        • Saldırı formasyonu (otomatik)
        • Saturasyon için çoklu angajman
        • CIWS algılanırsa → Dağılma
              ↓
[T+180] TERMİNAL
        • Her araç bağımsız PN rehberlik
        • Çarpma zamanlaması koordineli
              ↓
[T+185] ÇARPMA
        • 200 kg x N savaş başlığı
```

## 9. STANAG 4817 UYUMLULUĞU

NATO insansız deniz sistemleri interoperabilite standardı:

| Seviye | Tanım | ALBATROS-S |
|--------|-------|------------|
| 1 | Temel durum raporlama | ✓ |
| 2 | Waypoint navigasyonu | ✓ |
| 3 | Sensör görevleri | ✓ |
| 4 | Otonom karar | ✓ |
| 5 | Sürü koordinasyonu | ✓ (Dağıtık) |

## 10. KAYNAKLAR

1. ASELSAN ALBATROS-S Resmi Sayfası
2. ASELSAN ALBATROS-S Broşürü (03.2026)
3. SSB Sürü İDA Projesi Açıklamaları
4. HAVELSAN SANCAR SİDA Platformu
5. STANAG 4817 - USV Interoperability Standard
