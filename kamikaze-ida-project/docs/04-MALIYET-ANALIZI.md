# Kamikaze IDA - Maliyet Analizi
## Detaylı Maliyet ve Bütçe Belgesi

**Proje Kodu:** KMK-IDA-001  
**Versiyon:** 1.0  
**Tarih:** Aralık 2026

---

## 1. YÖNETİCİ ÖZETİ

Bu belge, Kamikaze IDA insansız su üstü aracının (USV) geliştirme, üretim ve operasyonel yaşam döngüsü maliyetlerini detaylı olarak analiz etmektedir. Analiz, prototip geliştirmeden seri üretime kadar tüm aşamaları kapsamaktadır.

### 1.1 Maliyet Özet Tablosu

| Kategori | Prototip (5 adet) | Seri Üretim (100 adet) | Birim Maliyet |
|----------|-------------------|------------------------|---------------|
| Ar-Ge ve Mühendislik | $8,500,000 | - | - |
| Üretim | $625,000 | $5,200,000 | $52,000 |
| Test ve Kalifikasyon | $1,200,000 | - | - |
| Yer Sistemleri | $450,000 | $450,000 | - |
| **TOPLAM** | **$10,775,000** | **$5,650,000** | **$52,000-65,000** |

---

## 2. AR-GE VE MÜHENDİSLİK MALİYETLERİ

### 2.1 Personel Maliyetleri

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                      AR-GE PERSONEL MALİYETLERİ                             │
├─────────────────────────────────────────────────────────────────────────────┤
│                                                                             │
│  Pozisyon              Sayı    Süre(ay)   Aylık($)   Toplam($)             │
│  ─────────────────────────────────────────────────────────────             │
│  Proje Müdürü           1        24        12,000     288,000              │
│  Sistem Mühendisi       2        24         9,000     432,000              │
│  Mekanik Müh.           3        18         8,000     432,000              │
│  Elektronik Müh.        4        20         8,500     680,000              │
│  Yazılım Müh. (GNC)     3        24         9,500     684,000              │
│  Yazılım Müh. (AI/ML)   2        18        10,000     360,000              │
│  Yazılım Müh. (Comms)   2        18         8,500     306,000              │
│  Test Mühendisi         2        12         7,500     180,000              │
│  Kalite Güvence         1        24         7,000     168,000              │
│  Teknik Ressam          1        12         5,000      60,000              │
│  ─────────────────────────────────────────────────────────────             │
│  TOPLAM                21                           $3,590,000              │
│                                                                             │
└─────────────────────────────────────────────────────────────────────────────┘
```

### 2.2 Ar-Ge Ekipman ve Altyapı

| Kalem | Maliyet ($) |
|-------|-------------|
| CAD/CAE Yazılım Lisansları | 150,000 |
| Simülasyon Altyapısı (HIL/SITL) | 350,000 |
| Prototip Atölyesi Ekipmanları | 200,000 |
| Test Laboratuvarı | 400,000 |
| Bilgisayar Donanımı (Sunucu, GPU) | 180,000 |
| Geliştirme Kitleri ve Araçları | 120,000 |
| **TOPLAM** | **$1,400,000** |

### 2.3 Dış Kaynak ve Danışmanlık

| Hizmet | Maliyet ($) |
|--------|-------------|
| Hidrodinamik Analiz (CFD) | 180,000 |
| EMC/EMI Test ve Sertifikasyon | 120,000 |
| Patlayıcı Sistemler Danışmanlığı | 250,000 |
| Askeri Standartlar Uyumluluk | 150,000 |
| Siber Güvenlik Denetimi | 80,000 |
| **TOPLAM** | **$780,000** |

### 2.4 Ar-Ge Malzeme ve Prototip

| Kalem | Maliyet ($) |
|-------|-------------|
| Prototip Gövde (5 adet) | 300,000 |
| Elektronik Geliştirme Kartları | 150,000 |
| Sensör Numuneleri | 200,000 |
| Motor ve Tahrik Prototipleri | 180,000 |
| Test Malzemeleri | 100,000 |
| **TOPLAM** | **$930,000** |

### 2.5 Toplam Ar-Ge Bütçesi

| Kategori | Maliyet ($) |
|----------|-------------|
| Personel | 3,590,000 |
| Ekipman/Altyapı | 1,400,000 |
| Dış Kaynak | 780,000 |
| Malzeme/Prototip | 930,000 |
| Beklenmeyen (%20) | 1,340,000 |
| **AR-GE TOPLAM** | **$8,040,000** |

---

## 3. BİRİM MALİYET ANALİZİ (SERİ ÜRETİM)

### 3.1 Mekanik Sistemler

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                     MEKANİK SİSTEMLER MALİYET DAĞILIMI                      │
├─────────────────────────────────────────────────────────────────────────────┤
│                                                                             │
│  3.1.1 Gövde ve Yapı                                                       │
│  ────────────────────────────────────────────                              │
│  - CFRP gövde üretimi               $8,500                                 │
│  - Yapısal bileşenler               $1,200                                 │
│  - Montaj ve kaynak                   $800                                 │
│  - Kaplama (RAM, boya)              $1,500                                 │
│  Alt Toplam:                       $12,000                                 │
│                                                                             │
│  3.1.2 Tahrik Sistemi                                                      │
│  ────────────────────────────────────────────                              │
│  - Dizel motor (200HP)              $6,000                                 │
│  - Pervane ve şaft                  $1,500                                 │
│  - Yakıt sistemi                      $800                                 │
│  - Soğutma sistemi                    $600                                 │
│  Alt Toplam:                        $8,900                                 │
│                                                                             │
│  3.1.3 Aktüatörler ve Mekanik                                              │
│  ────────────────────────────────────────────                              │
│  - Dümen servo                        $400                                 │
│  - Motor kontrol mekanizması          $300                                 │
│  - Sensör gimbal                    $1,200                                 │
│  - Çeşitli mekanik                    $500                                 │
│  Alt Toplam:                        $2,400                                 │
│                                                                             │
│  MEKANİK TOPLAM:                   $23,300                                 │
│                                                                             │
└─────────────────────────────────────────────────────────────────────────────┘
```

### 3.2 Elektronik ve Aviyonik Sistemler

| Bileşen | Birim Fiyat ($) | Adet | Toplam ($) |
|---------|-----------------|------|------------|
| **İşlem Birimleri** |
| Mission Computer (Intel Xeon D) | 2,500 | 1 | 2,500 |
| AI İşlemci (Jetson Orin) | 1,500 | 1 | 1,500 |
| GNC İşlemci (ARM Cortex) | 400 | 2 | 800 |
| FPGA Modülü (Xilinx) | 1,200 | 1 | 1,200 |
| **Navigasyon Sensörleri** |
| GPS/GNSS Alıcı (Dual) | 800 | 1 | 800 |
| IMU (Taktik Grade) | 1,500 | 1 | 1,500 |
| Dijital Pusula | 200 | 1 | 200 |
| Doppler Hız Logu | 600 | 1 | 600 |
| **Algılama Sensörleri** |
| EO/IR Kamera (Soğutmalı) | 4,500 | 1 | 4,500 |
| X-Band Radar | 3,000 | 1 | 3,000 |
| ESM Alıcısı | 1,500 | 1 | 1,500 |
| AIS Alıcısı | 300 | 1 | 300 |
| **İletişim** |
| C-Band Datalink | 1,200 | 1 | 1,200 |
| SATCOM Terminal | 2,000 | 1 | 2,000 |
| Mesh Network Modülü | 400 | 1 | 400 |
| Anten Sistemleri | 500 | 1 | 500 |
| **Güç Elektroniği** |
| Jeneratör (3kW) | 800 | 1 | 800 |
| Batarya (Li-Ion 50Ah) | 600 | 1 | 600 |
| Güç Dağıtım Ünitesi | 400 | 1 | 400 |
| DC/DC Konvertörler | 300 | 1 | 300 |
| **Kabloaj ve Konnektörler** | 800 | 1 | 800 |
| **ELEKTRONİK TOPLAM** | | | **$25,900** |

### 3.3 Savaş Başlığı Sistemi

| Bileşen | Maliyet ($) |
|---------|-------------|
| Patlayıcı madde (150kg PBXN-109) | 3,500 |
| Şekilli yük mekanizması | 1,500 |
| Fünye sistemi (çoklu) | 1,200 |
| Güvenlik mekanizması | 800 |
| Self-destruct sistemi | 600 |
| Muhafaza ve montaj | 400 |
| **SAVAŞ BAŞLIĞI TOPLAM** | **$8,000** |

### 3.4 Yazılım ve Lisanslar

| Bileşen | Birim Maliyet ($) |
|---------|-------------------|
| Gömülü yazılım (amortisman) | 1,500 |
| AI modelleri lisansı | 500 |
| Şifreleme modülleri | 300 |
| RTOS lisansı | 200 |
| **YAZILIM TOPLAM** | **$2,500** |

### 3.5 Montaj ve Test

| İşlem | Maliyet ($) |
|-------|-------------|
| Mekanik montaj (işçilik) | 1,500 |
| Elektronik entegrasyon | 1,200 |
| Sistem testi | 800 |
| Kalibrasyon | 500 |
| Kalite kontrol | 400 |
| **MONTAJ/TEST TOPLAM** | **$4,400** |

### 3.6 Birim Maliyet Özeti

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                      BİRİM MALİYET ÖZET TABLOSU                             │
├─────────────────────────────────────────────────────────────────────────────┤
│                                                                             │
│  Kategori                          Maliyet ($)      Yüzde (%)              │
│  ───────────────────────────────────────────────────────────               │
│  Mekanik Sistemler                   23,300           36.4%                │
│  Elektronik/Aviyonik                 25,900           40.5%                │
│  Savaş Başlığı                        8,000           12.5%                │
│  Yazılım/Lisans                       2,500            3.9%                │
│  Montaj/Test                          4,400            6.9%                │
│  ───────────────────────────────────────────────────────────               │
│  BİRİM ÜRETİM MALİYETİ              $64,100          100.0%                │
│                                                                             │
│  + Genel Giderler (%8)               $5,128                                │
│  + Kar Marjı (%15)                   $9,615                                │
│  ───────────────────────────────────────────────────────────               │
│  SATIŞ FİYATI (tahmini)             $78,843                                │
│                                                                             │
└─────────────────────────────────────────────────────────────────────────────┘
```

---

## 4. ÖLÇEĞİN EKONOMİSİ ANALİZİ

### 4.1 Üretim Miktarına Göre Birim Maliyet

| Üretim Adedi | Birim Maliyet ($) | Toplam ($) | Tasarruf (%) |
|--------------|-------------------|------------|--------------|
| 10 adet | 95,000 | 950,000 | - |
| 50 adet | 72,000 | 3,600,000 | 24% |
| 100 adet | 64,100 | 6,410,000 | 32% |
| 250 adet | 58,000 | 14,500,000 | 39% |
| 500 adet | 52,000 | 26,000,000 | 45% |
| 1000 adet | 48,000 | 48,000,000 | 49% |

### 4.2 Maliyet Düşüş Faktörleri

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                   ÖĞRENİM EĞRİSİ VE TOPLU ALIM ETKİSİ                       │
├─────────────────────────────────────────────────────────────────────────────┤
│                                                                             │
│  Birim                                                                     │
│  Maliyet($)                                                                │
│     │                                                                      │
│ 100K├─●                                                                    │
│     │   ╲                                                                  │
│  80K├─────●                                                                │
│     │       ╲                                                              │
│  60K├─────────●─────●                                                      │
│     │               ╲                                                      │
│  40K├───────────────────●─────●─────●                                      │
│     │                                                                      │
│  20K├                                                                      │
│     │                                                                      │
│    0└─────┬─────┬─────┬─────┬─────┬─────►                                 │
│           10    50   100   250   500  1000  Adet                          │
│                                                                             │
│  Öğrenim Eğrisi Parametreleri:                                             │
│  - Öğrenim oranı: %85                                                      │
│  - Her iki katında maliyet: %85 önceki birim                               │
│  - Minimum maliyet eşiği: ~$45,000 (500+ adet)                             │
│                                                                             │
└─────────────────────────────────────────────────────────────────────────────┘
```

---

## 5. YER SİSTEMLERİ MALİYETLERİ

### 5.1 Yer Kontrol İstasyonu (GCS)

| Bileşen | Maliyet ($) |
|---------|-------------|
| Operatör konsolları (2 adet) | 80,000 |
| Yüksek çözünürlük ekranlar | 15,000 |
| Görüntü işleme sunucusu | 25,000 |
| İletişim rafları | 40,000 |
| Anten sistemleri | 30,000 |
| UPS ve güç altyapısı | 10,000 |
| Klima ve çevre kontrolü | 8,000 |
| Konteyner/shelter | 50,000 |
| Yazılım ve lisanslar | 35,000 |
| Kurulum ve eğitim | 20,000 |
| **GCS TOPLAM** | **$313,000** |

### 5.2 Fırlatma ve Geri Alma Sistemi

| Bileşen | Maliyet ($) |
|---------|-------------|
| Mobil fırlatma rampası | 45,000 |
| Taşıma treyleri (2 adet) | 30,000 |
| Vinç ve kaldırma ekipmanı | 25,000 |
| Yakıt ikmal sistemi | 15,000 |
| Bakım araç seti | 12,000 |
| **FIRLATMA SİSTEMİ TOPLAM** | **$127,000** |

### 5.3 Toplam Yer Sistemleri

| Kategori | Maliyet ($) |
|----------|-------------|
| GCS | 313,000 |
| Fırlatma Sistemi | 127,000 |
| Yedek parça seti (%10) | 44,000 |
| **YER SİSTEMLERİ TOPLAM** | **$484,000** |

---

## 6. OPERASYONEL MALİYETLER

### 6.1 Yıllık Operasyonel Maliyet (100 araçlık filo)

| Kalem | Yıllık Maliyet ($) |
|-------|-------------------|
| **Personel** |
| Operatörler (10 kişi) | 480,000 |
| Teknisyenler (5 kişi) | 180,000 |
| Yönetim (2 kişi) | 120,000 |
| **Bakım** |
| Koruyucu bakım | 150,000 |
| Yedek parça | 200,000 |
| Patlayıcı yenileme* | Değişken |
| **Lojistik** |
| Yakıt (eğitim) | 50,000 |
| Depolama | 80,000 |
| Taşıma | 40,000 |
| **Eğitim** |
| Simülatör kullanımı | 60,000 |
| Personel eğitimi | 100,000 |
| **SİSTEM DESTEK** |
| Yazılım güncelleme | 120,000 |
| Teknik destek | 80,000 |
| **YILLIK TOPLAM** | **$1,660,000** |

*Not: Patlayıcı yenileme maliyeti misyon sayısına bağlıdır.

### 6.2 Misyon Başına Maliyet

| Senaryo | Maliyet ($) |
|---------|-------------|
| Eğitim misyonu (geri dönüşlü) | 500 |
| Keşif misyonu (geri dönüşlü) | 800 |
| Saldırı misyonu (tek kullanım) | 64,100 + 500 |
| Sürü saldırısı (5 araç) | 325,000 |

---

## 7. YAŞAM DÖNGÜSÜ MALİYETİ (LCC)

### 7.1 20 Yıllık LCC Analizi (100 araçlık sistem)

```
┌─────────────────────────────────────────────────────────────────────────────┐
│               YAŞAM DÖNGÜSÜ MALİYETİ (20 YIL - 100 ARAÇ)                   │
├─────────────────────────────────────────────────────────────────────────────┤
│                                                                             │
│  YATIRIM MALİYETLERİ                                                       │
│  ─────────────────────────────────────────────                             │
│  Ar-Ge ve geliştirme                    $8,040,000                         │
│  Test ve kalifikasyon                   $1,500,000                         │
│  İlk üretim (100 adet)                  $6,410,000                         │
│  Yer sistemleri                           $484,000                         │
│  ───────────────────────────────────────────────────                       │
│  Alt Toplam (Yatırım):                 $16,434,000                         │
│                                                                             │
│  OPERASYONEL MALİYETLER (20 yıl)                                           │
│  ─────────────────────────────────────────────                             │
│  Yıllık operasyon (x20)                $33,200,000                         │
│  Yedek araç üretimi (50 adet)           $3,205,000                         │
│  Sistem modernizasyonu                  $4,000,000                         │
│  Decommissioning                        $1,000,000                         │
│  ───────────────────────────────────────────────────                       │
│  Alt Toplam (Operasyon):               $41,405,000                         │
│                                                                             │
│  ═══════════════════════════════════════════════════                       │
│  TOPLAM LCC:                           $57,839,000                         │
│  ═══════════════════════════════════════════════════                       │
│                                                                             │
│  Araç başına LCC (150 araç üzerinden): $385,593                            │
│  Yıllık sistem maliyeti:               $2,891,950                          │
│                                                                             │
└─────────────────────────────────────────────────────────────────────────────┘
```

### 7.2 LCC Dağılımı (Pasta Grafiği)

```
                    YAŞAM DÖNGÜSÜ MALİYET DAĞILIMI
                    
                           Ar-Ge (14%)
                              ╱╲
                             ╱  ╲
                            ╱    ╲
                           ╱      ╲
                          ╱        ╲
           Test (3%) ───►│          │◄─── Üretim (17%)
                         │          │
                         │          │
              Operasyon  │          │  Yer Sistemleri
              (57%) ────►│          │◄─── (1%)
                         │          │
                          ╲        ╱
                           ╲      ╱
                            ╲    ╱
                             ╲  ╱
                              ╲╱
                       Modernizasyon (7%)
                       Diğer (1%)
```

---

## 8. KARŞILAŞTIRMALI ANALİZ

### 8.1 Benzer Sistemlerle Maliyet Karşılaştırması

| Sistem | Ülke | Birim Maliyet ($) | Menzil (km) | Faydalı Yük (kg) |
|--------|------|-------------------|-------------|------------------|
| **Kamikaze IDA** | TR | **65,000** | 370 | 200 |
| ULAQ | TR | 2,000,000+ | 400 | 200 |
| Shahed-136 | IR | 20,000 | 2,000 | 50 |
| Switchblade 600 | US | 55,000 | 80 | 23 |
| Hero-120 | IL | 50,000 | 60 | 4.5 |
| NSM (Füze) | NO | 2,000,000 | 185 | 125 |
| Harpoon (Füze) | US | 1,400,000 | 280 | 221 |

### 8.2 Maliyet-Etkinlik Analizi

| Metrik | Kamikaze IDA | Konvansiyonel Füze |
|--------|--------------|-------------------|
| Birim maliyet | $65,000 | $1,500,000+ |
| Maliyet/kg patlayıcı | $325 | $6,800 |
| Maliyet/km menzil | $176 | $5,400 |
| Saturation attack (20 hedef) | $1,300,000 | $30,000,000 |
| Yenileme süresi | 1 hafta | 6+ ay |

---

## 9. FİNANSAL ANALİZ

### 9.1 Yatırım Getirisi (ROI) Senaryoları

**Senaryo A: İhracat Odaklı**
- 500 adet üretim hedefi
- Birim satış fiyatı: $95,000
- Brüt gelir: $47,500,000
- Toplam maliyet: $34,000,000
- Net kar: $13,500,000
- ROI: 40%

**Senaryo B: Yalnızca Milli Savunma**
- 200 adet üretim
- Birim maliyet: $60,000
- Toplam maliyet: $20,000,000 (Ar-Ge dahil)
- Konvansiyonel alternatif: $200,000,000
- Tasarruf: $180,000,000

### 9.2 Nakit Akış Projeksiyonu (5 yıl)

| Yıl | Harcama ($M) | Gelir ($M) | Net ($M) | Kümülatif ($M) |
|-----|--------------|------------|----------|----------------|
| 1 | -5.0 (Ar-Ge) | 0 | -5.0 | -5.0 |
| 2 | -4.5 (Ar-Ge + Prototip) | 0 | -4.5 | -9.5 |
| 3 | -3.0 (Üretim hazırlık) | 2.0 | -1.0 | -10.5 |
| 4 | -6.0 (Seri üretim) | 12.0 | 6.0 | -4.5 |
| 5 | -5.0 (Üretim) | 15.0 | 10.0 | +5.5 |

### 9.3 Başabaş Noktası Analizi

```
  Gelir/Maliyet
  ($M)
     │
  25 ├                                    ╱ Gelir
     │                                 ╱
  20 ├                              ╱
     │                           ╱
  15 ├                        ╱       ● Başabaş Noktası
     │                     ╱         ╱   (175 adet)
  10 ├──────────────────╱────────╱─────── Toplam Maliyet
     │               ╱       ╱
   5 ├            ╱      ╱
     │         ╱     ╱
   0 ├──────╱────╱────────────────────────────►
     0     50   100   150   200   250   300   Adet
     
  Başabaş: 175 adet @ $85,000 satış fiyatı
  Sabit maliyet: $10M (Ar-Ge + Altyapı)
  Değişken maliyet: $52,000/adet
```

---

## 10. RİSK VE DUYARLILIK ANALİZİ

### 10.1 Maliyet Riski Faktörleri

| Risk | Olasılık | Etki (%) | Risk Skoru | Azaltma |
|------|----------|----------|------------|---------|
| Malzeme fiyat artışı | Yüksek | +15% | 12 | Uzun vadeli sözleşmeler |
| Döviz kuru dalgalanması | Orta | +10% | 6 | Hedge mekanizması |
| Tedarik zinciri aksaklığı | Orta | +20% | 8 | Alternatif tedarikçi |
| Teknoloji gecikmesi | Düşük | +25% | 5 | Modüler tasarım |
| Mevzuat değişikliği | Düşük | +15% | 3 | Hukuki izleme |

### 10.2 Duyarlılık Analizi

| Parametre | -20% | Baz | +20% |
|-----------|------|-----|------|
| Malzeme maliyeti | $51,280 | $64,100 | $76,920 |
| İşçilik maliyeti | $61,220 | $64,100 | $66,980 |
| Sensör fiyatları | $60,180 | $64,100 | $68,020 |
| Üretim miktarı | $76,920 | $64,100 | $55,567 |

---

## 11. ÖNERİLER VE SONUÇ

### 11.1 Maliyet Optimizasyonu Önerileri

1. **Tedarik Zinciri**
   - Yerli sensör geliştirme programı (%15 tasarruf potansiyeli)
   - Stratejik ortaklıklar (motor, patlayıcı)
   - Toplu alım anlaşmaları

2. **Üretim**
   - Modüler tasarım ile üretim verimliliği
   - Otomasyon yatırımı (uzun vadede %20 işçilik tasarrufu)
   - Yalın üretim prensipleri

3. **Ar-Ge**
   - Açık kaynak yazılım kullanımı
   - Üniversite işbirlikleri
   - TÜBİTAK/SAYP destekleri

### 11.2 Sonuç

Kamikaze IDA projesi, birim maliyeti $52,000-$65,000 aralığında konumlanarak, benzer kabiliyetteki sistemlerden önemli ölçüde düşük maliyetli bir çözüm sunmaktadır. Seri üretimde 500+ adet üretilmesi durumunda $48,000 altına inilebilir. Proje, konvansiyonel deniz füzelerine kıyasla %95'e varan maliyet avantajı sağlamaktadır.

---

*Belge Sonu - Maliyet Analizi v1.0*
