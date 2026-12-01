# Kamikaze IDA - İnsansız Su Üstü Deniz Aracı (USV)

## Proje Açıklaması

Kamikaze IDA, deniz üstü hedeflere karşı kullanılmak üzere tasarlanan, düşük maliyetli, yüksek hızlı ve otonom operasyon kabiliyetine sahip tek kullanımlık (expendable) insansız su üstü aracıdır. **5 araçlık sürü (swarm) koordinasyonu** ile çoklu hedef angajmanı ve doyurma saldırısı (saturation attack) kapasitesine sahiptir.

## 5 Araçlık Sürü Yapısı

```
        IDA-1 (Lider/Keşif)
              │
    ┌─────────┼─────────┐
    │         │         │
  IDA-2    IDA-3    IDA-4
(Sol Kanat) (Merkez) (Sağ Kanat)
              │
           IDA-5
        (Aldatma/Röle)
```

| Araç | Rol | Görev |
|------|-----|-------|
| IDA-1 | Lider | Koordinasyon, keşif, hedef tespiti |
| IDA-2 | Saldırıcı | Sol kanat saldırısı |
| IDA-3 | Saldırıcı | Merkez saldırısı (ana darbe) |
| IDA-4 | Saldırıcı | Sağ kanat saldırısı |
| IDA-5 | Aldatma/Röle | CIWS aldatma, iletişim rölesi |

## Proje Yapısı

```
kamikaze-ida-project/
├── docs/                           # Teknik Dokümantasyon
│   ├── 01-KONSEPT-TASARIMI.md      # Konsept tasarım belgesi
│   ├── 02-SISTEM-MIMARISI.md       # Sistem mimarisi
│   ├── 03-YAZILIM-MIMARISI.md      # Yazılım mimarisi
│   ├── 04-MALIYET-ANALIZI.md       # Maliyet analizi
│   ├── 05-PROJE-OZETI.md           # Yönetici özeti
│   └── 06-SURU-KOORDINASYON.md     # Sürü koordinasyon sistemi
│
├── software-architecture/          # Yazılım Kaynak Kodları
│   └── src/
│       ├── navigation/             # Navigasyon ve Kontrol
│       │   └── gnc_controller.hpp
│       ├── ai/                     # AI/ML Modülleri
│       │   └── ship_detector.py
│       ├── terminal_guidance/      # Terminal Rehberlik
│       │   └── terminal_guidance.hpp
│       ├── communication/          # İletişim Protokolleri
│       │   └── mavlink_handler.hpp
│       └── swarm/                  # Sürü Koordinasyon
│           ├── swarm_coordinator.hpp
│           ├── swarm_coordinator.cpp
│           └── swarm_messages.hpp
│
├── diagrams/                       # Diyagramlar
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
- **5 Araçlık Sürü Operasyonu**: Mesh network ile koordineli saldırı
- **Düşük Gözlenebilirlik**: <0.1 m² radar kesit alanı
- **Doyurma Saldırısı**: CIWS/RAM sistemlerini aşma kapasitesi

## Sürü Özellikleri

| Özellik | Değer |
|---------|-------|
| Sürü Boyutu | 5 araç |
| Mesh Menzili | 10 km (araç-araç) |
| Formasyon Tipleri | Seyir, Arama, Saldırı |
| Lider Seçimi | Otomatik (skor tabanlı) |
| Hedef Tahsisi | Hungarian algoritması |
| Çarpışma Önleme | Velocity Obstacle yöntemi |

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
6. [Sürü Koordinasyon](docs/06-SURU-KOORDINASYON.md) - 5 araçlık sürü operasyonları

## Sürü Maliyet Özeti (5 Araç)

| Kalem | Maliyet |
|-------|---------|
| 5 Araç (standart) | $320,500 |
| Mesh network modülleri | $7,500 |
| Sürü yazılım lisansı | $10,000 |
| Ek sensör (lider) | $3,000 |
| Decoy paketi | $2,500 |
| **TOPLAM** | **$343,500** |

*Karşılaştırma: 2 Harpoon füzesi = $2,800,000*

## Lisans

Bu proje kavramsal bir çalışmadır. Tüm hakları saklıdır.

---

**Proje Kodu:** KMK-IDA-001  
**Versiyon:** 1.0  
**Tarih:** Aralık 2026
