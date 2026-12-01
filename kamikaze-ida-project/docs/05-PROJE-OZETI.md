# Kamikaze IDA - Proje Özet Belgesi
## İnsansız Su Üstü Deniz Aracı (USV) - Yönetici Özeti

**Proje Kodu:** KMK-IDA-001  
**Versiyon:** 1.0  
**Tarih:** Aralık 2026

---

## 1. PROJE TANIMI

Kamikaze IDA, deniz üstü hedeflere karşı kullanılmak üzere tasarlanan, düşük maliyetli, yüksek hızlı ve otonom operasyon kabiliyetine sahip tek kullanımlık (expendable) insansız su üstü aracıdır (USV - Unmanned Surface Vehicle).

---

## 2. TEKNİK ÖZELLİKLER ÖZET

### 2.1 Fiziksel Özellikler

| Parametre | Değer |
|-----------|-------|
| **Boyutlar** | 4.5-5.5m (L) x 1.2-1.5m (W) x 0.4-0.6m (D) |
| **Ağırlık** | 350-450 kg |
| **Faydalı Yük** | 150-200 kg (patlayıcı) |
| **Gövde Malzemesi** | Karbon Fiber (CFRP) |
| **RCS** | < 0.1 m² |

### 2.2 Performans

| Parametre | Değer |
|-----------|-------|
| **Maksimum Hız** | 45-55 knot (83-102 km/s) |
| **Seyir Hızı** | 25-30 knot |
| **Menzil (Seyir)** | 150-200 deniz mili |
| **Dayanıklılık** | 6-8 saat |
| **Deniz Durumu** | Sea State 4 |

### 2.3 Tahrik Sistemi

| Parametre | Değer |
|-----------|-------|
| **Motor Tipi** | Yüksek performanslı dizel |
| **Güç** | 200-300 HP |
| **Yakıt Kapasitesi** | 120-150 litre |

---

## 3. SİSTEM MİMARİSİ ÖZET

```
┌─────────────────────────────────────────────────────────────────┐
│                      KAMİKAZE IDA SİSTEMİ                       │
├─────────────────────────────────────────────────────────────────┤
│                                                                 │
│  ┌───────────┐   ┌───────────┐   ┌───────────┐   ┌───────────┐ │
│  │Navigasyon │   │  Sensör   │   │   AI/ML   │   │ İletişim  │ │
│  │  (GNC)    │   │ Füzyonu   │   │  İşleme   │   │ Sistemleri│ │
│  └─────┬─────┘   └─────┬─────┘   └─────┬─────┘   └─────┬─────┘ │
│        │               │               │               │       │
│        └───────────────┴───────────────┴───────────────┘       │
│                              │                                 │
│                    ┌─────────▼─────────┐                       │
│                    │   MİSYON BİLG.    │                       │
│                    │   (ARM Cortex +   │                       │
│                    │   Jetson Orin)    │                       │
│                    └───────────────────┘                       │
│                                                                 │
└─────────────────────────────────────────────────────────────────┘
```

### 3.1 Alt Sistemler

1. **Navigasyon ve Kontrol (GNC)**
   - GPS/INS entegrasyonu
   - Otopilot sistemi
   - Terminal rehberlik (PN/APN)

2. **Algılama Sistemleri**
   - EO/IR kamera (soğutmalı, 10+ km)
   - X-Band radar (20+ km)
   - ESM/ELINT alıcı
   - AIS alıcı

3. **AI/ML Modülleri**
   - YOLO v8 nesne tespiti
   - Gemi sınıflandırma (ResNet)
   - Tehdit değerlendirme
   - Sürü koordinasyonu

4. **İletişim**
   - C-Band datalink (50 km LOS)
   - SATCOM (Ku-Band)
   - Mesh network (sürü operasyonları)

5. **Savaş Başlığı**
   - 150-200 kg PBXN-109
   - Çoklu fünye sistemi
   - Self-destruct mekanizması

---

## 4. YAZILIM MİMARİSİ ÖZET

### 4.1 Modül Yapısı

```
kamikaze-ida-software/
├── core/           # RTOS, HAL, Sürücüler
├── navigation/     # GNC, GPS, INS, Otopilot
├── perception/     # Sensör füzyonu, görüntü işleme
├── ai_ml/          # Nesne tespiti, sınıflandırma
├── mission/        # Misyon planlama, silah kontrol
├── communication/  # MAVLink, SATCOM, Mesh
├── safety/         # Sağlık izleme, güvenli mod
└── simulation/     # SITL, HIL test
```

### 4.2 Teknoloji Yığını

| Katman | Teknoloji |
|--------|-----------|
| RTOS | VxWorks 7 / FreeRTOS |
| Dil | C++ (GNC), Python (AI) |
| AI Framework | TensorRT, ONNX Runtime |
| İletişim | MAVLink v2, STANAG 4586 |
| Build | CMake, Bazel |
| Test | Google Test, HIL/SITL |

---

## 5. MALİYET ÖZET

### 5.1 Birim Maliyet (Seri Üretim - 100+ adet)

| Kategori | Maliyet ($) | Yüzde |
|----------|-------------|-------|
| Mekanik Sistemler | 23,300 | 36% |
| Elektronik/Aviyonik | 25,900 | 41% |
| Savaş Başlığı | 8,000 | 12% |
| Yazılım/Lisans | 2,500 | 4% |
| Montaj/Test | 4,400 | 7% |
| **BİRİM TOPLAM** | **$64,100** | 100% |

### 5.2 Proje Toplam Maliyet

| Kategori | Maliyet ($M) |
|----------|--------------|
| Ar-Ge ve Mühendislik | 8.0 |
| Test ve Kalifikasyon | 1.5 |
| İlk Üretim (100 adet) | 6.4 |
| Yer Sistemleri | 0.5 |
| **TOPLAM** | **$16.4M** |

### 5.3 Maliyet Karşılaştırması

| Sistem | Birim Maliyet | Karşılaştırma |
|--------|---------------|---------------|
| **Kamikaze IDA** | **$65,000** | **Referans** |
| Konvansiyonel deniz füzesi | $1,500,000+ | 23x daha pahalı |
| Benzer USV sistemleri | $500,000+ | 8x daha pahalı |
| Shahed-136 (hava) | $20,000 | 0.3x (ama farklı platform) |

---

## 6. OPERASYONEL MODLAR

### 6.1 Otonomi Seviyeleri

| Mod | Tanım | Kullanım |
|-----|-------|----------|
| L0 - Manuel | Operatör kontrolü | Test, bakım |
| L2 - Yarı Otonom | Waypoint + operatör onayı | Standart misyon |
| L4 - Yüksek Otonom | AI karar, otonom hedefleme | Gelişmiş misyon |
| L5 - Sürü | Çoklu araç koordinasyonu | Saturation attack |

### 6.2 Misyon Profili

```
Fırlatma → Seyir → Arama → Tespit → Takip → Terminal → Çarpma
   │         │        │        │        │        │        │
   │         │        │        │        │        │        └─ 50+ knot
   │         │        │        │        │        └─ PN/APN rehberlik
   │         │        │        │        └─ Hedef kilidi
   │         │        │        └─ AI sınıflandırma
   │         │        └─ Radar + EO/IR
   │         └─ 25-30 knot, waypoint
   └─ Rampa veya gemi
```

---

## 7. KARŞILAŞTIRMALI ÜSTÜNLÜKLERİ

### 7.1 Avantajlar

1. **Düşük Maliyet**: Konvansiyonel füzelerin %5'i
2. **Yüksek Menzil**: 200+ nm seyir kapasitesi
3. **Büyük Faydalı Yük**: 200 kg patlayıcı
4. **Otonom Operasyon**: GPS reddedilen ortamda çalışabilir
5. **Sürü Yeteneği**: Çoklu koordineli saldırı
6. **Düşük Gözlenebilirlik**: <0.1 m² RCS
7. **Çok Modlu Sensörler**: EO/IR + Radar + ESM

### 7.2 Dezavantajlar

1. **Tek Kullanım**: Her misyonda kayıp
2. **Hız Limiti**: Füzelere göre yavaş (~100 km/s vs 900+ km/s)
3. **Deniz Durumu Bağımlılığı**: Sea State 4 üzeri sorunlu
4. **Savunmasızlık**: Yakın savunma sistemlerine karşı

---

## 8. PROJE TAKVİMİ

| Faz | Süre | Çıktı |
|-----|------|-------|
| Faz 1: Konsept | 6 ay | Tasarım belgesi |
| Faz 2: Detay Tasarım | 12 ay | Üretim çizimleri |
| Faz 3: Prototip | 12 ay | 5 prototip |
| Faz 4: Test | 6 ay | Kalifikasyon |
| Faz 5: Seri Üretim | Devam | İlk parti 100 adet |
| **TOPLAM** | **36 ay** | Operasyonel yetenek |

---

## 9. BELGE LİSTESİ

Bu proje kapsamında hazırlanan belgeler:

| No | Belge | Dosya |
|----|-------|-------|
| 1 | Konsept Tasarım | `01-KONSEPT-TASARIMI.md` |
| 2 | Sistem Mimarisi | `02-SISTEM-MIMARISI.md` |
| 3 | Yazılım Mimarisi | `03-YAZILIM-MIMARISI.md` |
| 4 | Maliyet Analizi | `04-MALIYET-ANALIZI.md` |
| 5 | Proje Özeti | `05-PROJE-OZETI.md` |

### Kaynak Kod Dosyaları

| Modül | Dosya | Dil |
|-------|-------|-----|
| GNC Controller | `gnc_controller.hpp` | C++ |
| Ship Detector | `ship_detector.py` | Python |
| Terminal Guidance | `terminal_guidance.hpp` | C++ |
| MAVLink Handler | `mavlink_handler.hpp` | C++ |

---

## 10. SONUÇ

Kamikaze IDA projesi, modern deniz savaşında asimetrik avantaj sağlayacak maliyet-etkin bir çözüm sunmaktadır. Birim maliyeti $65,000 civarında olan sistem, konvansiyonel deniz füzelerinin bir kesri fiyatına karşılaştırılabilir etkinlik sağlamaktadır.

Proje, yerli tasarım ve üretim kabiliyetleri ile stratejik bağımsızlık, düşük maliyet ile yüksek adet tedarik imkanı ve sürü operasyonları ile savunma sistemlerini doyurma kapasitesi sunmaktadır.

---

**Belge Durumu:** Taslak  
**Gizlilik Seviyesi:** [Belirtilecek]  
**Onay:** [İmza]

---

*Belge Sonu - Proje Özeti v1.0*
