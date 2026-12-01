# Kamikaze IDA - İnsansız Su Üstü Deniz Aracı (USV)

## Proje Açıklaması

Kamikaze IDA, deniz üstü hedeflere karşı kullanılmak üzere tasarlanan, düşük maliyetli, yüksek hızlı ve otonom operasyon kabiliyetine sahip tek kullanımlık (expendable) insansız su üstü aracıdır.

## Proje Yapısı

```
kamikaze-ida-project/
├── docs/                           # Teknik Dokümantasyon
│   ├── 01-KONSEPT-TASARIMI.md      # Konsept tasarım belgesi
│   ├── 02-SISTEM-MIMARISI.md       # Sistem mimarisi
│   ├── 03-YAZILIM-MIMARISI.md      # Yazılım mimarisi
│   ├── 04-MALIYET-ANALIZI.md       # Maliyet analizi
│   └── 05-PROJE-OZETI.md           # Yönetici özeti
│
├── software-architecture/          # Yazılım Kaynak Kodları
│   └── src/
│       ├── navigation/             # Navigasyon ve Kontrol
│       │   └── gnc_controller.hpp  # GNC ana kontrolcü
│       ├── ai/                     # AI/ML Modülleri
│       │   └── ship_detector.py    # Gemi algılama sistemi
│       ├── terminal_guidance/      # Terminal Rehberlik
│       │   └── terminal_guidance.hpp
│       └── communication/          # İletişim Protokolleri
│           └── mavlink_handler.hpp
│
├── diagrams/                       # Diyagramlar (placeholder)
└── README.md                       # Bu dosya
```

## Teknik Özellikler

| Parametre | Değer |
|-----------|-------|
| Uzunluk | 4.5-5.5 m |
| Ağırlık | 350-450 kg |
| Faydalı Yük | 150-200 kg |
| Maksimum Hız | 45-55 knot |
| Menzil | 150-200 deniz mili |
| Birim Maliyet | ~$65,000 |

## Temel Özellikler

- **Otonom Navigasyon**: GPS/INS entegrasyonu, waypoint navigasyonu
- **AI Hedef Tanıma**: YOLO v8 tabanlı gemi tespiti ve sınıflandırma
- **Terminal Rehberlik**: Proportional Navigation (PN) ve Augmented PN
- **Sürü Operasyonu**: Mesh network ile çoklu araç koordinasyonu
- **Düşük Gözlenebilirlik**: <0.1 m² radar kesit alanı

## Yazılım Teknolojileri

- **Diller**: C++ (GNC, iletişim), Python (AI/ML)
- **RTOS**: VxWorks 7 / FreeRTOS
- **AI Framework**: TensorRT, ONNX Runtime
- **İletişim**: MAVLink v2, STANAG 4586
- **Build**: CMake, Bazel

## Belgeler

Detaylı belgeler için `docs/` klasörüne bakınız:

1. [Konsept Tasarımı](docs/01-KONSEPT-TASARIMI.md) - Fiziksel özellikler, misyon profili
2. [Sistem Mimarisi](docs/02-SISTEM-MIMARISI.md) - Donanım ve alt sistemler
3. [Yazılım Mimarisi](docs/03-YAZILIM-MIMARISI.md) - Modüller, protokoller, kod yapısı
4. [Maliyet Analizi](docs/04-MALIYET-ANALIZI.md) - Ar-Ge, üretim ve operasyonel maliyetler
5. [Proje Özeti](docs/05-PROJE-OZETI.md) - Yönetici özeti

## Lisans

Bu proje kavramsal bir çalışmadır. Tüm hakları saklıdır.

---

**Proje Kodu:** KMK-IDA-001  
**Versiyon:** 1.0  
**Tarih:** Aralık 2026
