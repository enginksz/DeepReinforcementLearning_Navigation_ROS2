# Kamikaze IDA - Yazılım Mimarisi
## Detaylı Yazılım Tasarım Belgesi

**Proje Kodu:** KMK-IDA-001  
**Versiyon:** 1.0  
**Tarih:** Aralık 2026

---

## 1. YAZILIM MİMARİSİ GENEL BAKIŞ

### 1.1 Üst Düzey Mimari

Kamikaze IDA yazılım sistemi, modüler, katmanlı ve dağıtık bir mimari üzerine inşa edilmiştir. Sistem, gerçek zamanlı kritik görevler ile arka plan işlemlerini ayıran bir yapıda tasarlanmıştır.

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                     KAMİKAZE IDA YAZILIM MİMARİSİ                           │
├─────────────────────────────────────────────────────────────────────────────┤
│                                                                             │
│  ┌─────────────────────────────────────────────────────────────────────┐   │
│  │                    MİSYON YÖNETİM KATMANI                           │   │
│  │  ┌───────────┐ ┌───────────┐ ┌───────────┐ ┌───────────┐           │   │
│  │  │ Misyon    │ │ Hedef     │ │ Karar     │ │ İnsan     │           │   │
│  │  │ Planlama  │ │ Yönetimi  │ │ Destek    │ │ Arayüzü   │           │   │
│  │  └───────────┘ └───────────┘ └───────────┘ └───────────┘           │   │
│  └─────────────────────────────────────────────────────────────────────┘   │
│                                    │                                       │
│  ┌─────────────────────────────────▼───────────────────────────────────┐   │
│  │                     OTONOM KONTROL KATMANI                          │   │
│  │  ┌───────────┐ ┌───────────┐ ┌───────────┐ ┌───────────┐           │   │
│  │  │ Navigasyon│ │ Yol       │ │ Engel     │ │ Terminal  │           │   │
│  │  │ Kontrolü  │ │ Planlama  │ │ Kaçınma   │ │ Rehberlik │           │   │
│  │  └───────────┘ └───────────┘ └───────────┘ └───────────┘           │   │
│  └─────────────────────────────────────────────────────────────────────┘   │
│                                    │                                       │
│  ┌─────────────────────────────────▼───────────────────────────────────┐   │
│  │                      AI/ML İŞLEME KATMANI                           │   │
│  │  ┌───────────┐ ┌───────────┐ ┌───────────┐ ┌───────────┐           │   │
│  │  │ Nesne     │ │ Hedef     │ │ Tehdit    │ │ Davranış  │           │   │
│  │  │ Algılama  │ │ Tanıma    │ │ Değerl.   │ │ Tahmini   │           │   │
│  │  └───────────┘ └───────────┘ └───────────┘ └───────────┘           │   │
│  └─────────────────────────────────────────────────────────────────────┘   │
│                                    │                                       │
│  ┌─────────────────────────────────▼───────────────────────────────────┐   │
│  │                     SENSÖR FÜZYON KATMANI                           │   │
│  │  ┌───────────┐ ┌───────────┐ ┌───────────┐ ┌───────────┐           │   │
│  │  │ EO/IR     │ │ Radar     │ │ ESM/      │ │ Kalman    │           │   │
│  │  │ İşleme    │ │ İşleme    │ │ ELINT     │ │ Filtre    │           │   │
│  │  └───────────┘ └───────────┘ └───────────┘ └───────────┘           │   │
│  └─────────────────────────────────────────────────────────────────────┘   │
│                                    │                                       │
│  ┌─────────────────────────────────▼───────────────────────────────────┐   │
│  │                      DONANIM SOYUTLAMA (HAL)                        │   │
│  │  ┌───────────┐ ┌───────────┐ ┌───────────┐ ┌───────────┐           │   │
│  │  │ Sensör    │ │ Aktüatör  │ │ İletişim  │ │ Güç       │           │   │
│  │  │ Sürücüler │ │ Sürücüler │ │ Sürücüler │ │ Yönetimi  │           │   │
│  └───────────┘ └───────────┘ └───────────┘ └───────────┘           │   │
│  └─────────────────────────────────────────────────────────────────────┘   │
│                                    │                                       │
│  ┌─────────────────────────────────▼───────────────────────────────────┐   │
│  │                 GERÇEK ZAMANLI İŞLETİM SİSTEMİ (RTOS)               │   │
│  │  ┌───────────┐ ┌───────────┐ ┌───────────┐ ┌───────────┐           │   │
│  │  │ Görev     │ │ Bellek    │ │ Kesme     │ │ Zamanlama │           │   │
│  │  │ Yönetimi  │ │ Yönetimi  │ │ Yönetimi  │ │ Servisleri│           │   │
│  │  └───────────┘ └───────────┘ └───────────┘ └───────────┘           │   │
│  └─────────────────────────────────────────────────────────────────────┘   │
│                                                                             │
└─────────────────────────────────────────────────────────────────────────────┘
```

---

## 2. YAZILIM MODÜL YAPISI

### 2.1 Modül Hiyerarşisi

```
kamikaze-ida-software/
├── core/                           # Çekirdek Sistem
│   ├── rtos/                       # VxWorks/FreeRTOS adaptasyonu
│   ├── hal/                        # Donanım Soyutlama Katmanı
│   ├── drivers/                    # Cihaz sürücüleri
│   └── utils/                      # Yardımcı fonksiyonlar
│
├── navigation/                     # Navigasyon ve Kontrol
│   ├── gnc_core/                   # GNC çekirdek algoritmaları
│   ├── gps_processor/              # GPS/GNSS işleme
│   ├── ins_processor/              # INS entegrasyonu
│   ├── autopilot/                  # Otopilot kontrol
│   └── path_planning/              # Yol planlama
│
├── perception/                     # Algılama Sistemi
│   ├── sensor_fusion/              # Sensör füzyonu
│   ├── eo_ir_processing/           # EO/IR görüntü işleme
│   ├── radar_processing/           # Radar sinyal işleme
│   ├── esm_processing/             # ESM/ELINT işleme
│   └── acoustic_processing/        # Akustik sensör işleme
│
├── ai_ml/                          # AI/ML Modülleri
│   ├── object_detection/           # YOLO/SSD nesne tespiti
│   ├── target_classification/      # Gemi sınıflandırma
│   ├── threat_assessment/          # Tehdit değerlendirme
│   ├── behavior_prediction/        # Hedef hareket tahmini
│   └── decision_engine/            # AI karar motoru
│
├── mission/                        # Misyon Yönetimi
│   ├── mission_planner/            # Misyon planlayıcı
│   ├── target_manager/             # Hedef yönetimi
│   ├── weapon_control/             # Silah kontrol sistemi
│   └── engagement_logic/           # Angajman mantığı
│
├── communication/                  # İletişim Sistemi
│   ├── datalink/                   # Datalink protokolleri
│   ├── satcom/                     # SATCOM yönetimi
│   ├── mesh_network/               # Mesh ağ yönetimi
│   ├── crypto/                     # Şifreleme modülleri
│   └── protocol_handlers/          # Protokol işleyicileri
│
├── safety/                         # Güvenlik Sistemi
│   ├── health_monitor/             # Sistem sağlık izleme
│   ├── fault_handler/              # Hata yönetimi
│   ├── safe_mode/                  # Güvenli mod yönetimi
│   └── self_destruct/              # Self-destruct kontrolü
│
├── gcs_interface/                  # Yer Kontrol Arayüzü
│   ├── command_handler/            # Komut işleyici
│   ├── telemetry/                  # Telemetri yönetimi
│   └── video_streamer/             # Video akışı
│
├── simulation/                     # Simülasyon ve Test
│   ├── sitl/                       # Software-in-the-loop
│   ├── hil_interface/              # Hardware-in-the-loop
│   └── test_harness/               # Test altyapısı
│
└── config/                         # Konfigürasyon
    ├── mission_configs/            # Misyon ayarları
    ├── sensor_configs/             # Sensör ayarları
    └── system_params/              # Sistem parametreleri
```

---

## 3. MODÜL DETAYLARI

### 3.1 Navigasyon ve Kontrol (GNC) Modülü

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                        NAVİGASYON KONTROL DÖNGÜSÜ                           │
├─────────────────────────────────────────────────────────────────────────────┤
│                                                                             │
│   ┌─────────┐     ┌─────────┐     ┌─────────┐     ┌─────────┐             │
│   │  GPS    │────►│         │     │         │────►│ Dümen   │             │
│   │ Alıcı   │     │         │     │         │     │ Servo   │             │
│   └─────────┘     │ SENSÖR  │     │ KONTROL │     └─────────┘             │
│                   │ FÜZYON  │────►│ YASASI  │                             │
│   ┌─────────┐     │ (EKF)   │     │ (PID)   │     ┌─────────┐             │
│   │  IMU    │────►│         │     │         │────►│ Pervane │             │
│   │         │     │         │     │         │     │ Motor   │             │
│   └─────────┘     └─────────┘     └─────────┘     └─────────┘             │
│        │               │               │                                   │
│        │               │               │                                   │
│        ▼               ▼               ▼                                   │
│   ┌───────────────────────────────────────────────────────────────────┐   │
│   │                      DURUM TAHMİNİ                                 │   │
│   │  x = [lat, lon, heading, speed, roll, pitch, yaw_rate]            │   │
│   └───────────────────────────────────────────────────────────────────┘   │
│                                                                             │
└─────────────────────────────────────────────────────────────────────────────┘
```

**Kod Yapısı (C++):**

```cpp
// navigation/gnc_core/gnc_controller.hpp

#pragma once

#include <cstdint>
#include <array>
#include "sensor_fusion/ekf_filter.hpp"
#include "autopilot/pid_controller.hpp"

namespace kamikaze::navigation {

struct VehicleState {
    double latitude;      // Enlem (derece)
    double longitude;     // Boylam (derece)
    double altitude;      // Yükseklik (m)
    double heading;       // Baş açısı (rad)
    double speed;         // Hız (m/s)
    double roll;          // Yalpa (rad)
    double pitch;         // Yunuslama (rad)
    double yaw_rate;      // Sapma hızı (rad/s)
    uint64_t timestamp;   // Unix timestamp (ms)
};

struct Waypoint {
    double latitude;
    double longitude;
    double speed;         // Hedef hız
    double altitude;      // Opsiyonel (USV için 0)
    WaypointType type;    // NAVIGATE, LOITER, ATTACK
};

enum class NavigationMode {
    MANUAL,               // Uzaktan kumanda
    WAYPOINT,             // Waypoint navigasyonu
    LOITER,               // Bekleme/daire çizme
    TRACK,                // Hedef takibi
    TERMINAL,             // Terminal rehberlik
    EMERGENCY             // Acil durum
};

class GNCController {
public:
    GNCController();
    ~GNCController();

    // Ana kontrol döngüsü (100Hz)
    void update(double dt);
    
    // Mod yönetimi
    void setMode(NavigationMode mode);
    NavigationMode getMode() const;
    
    // Waypoint yönetimi
    void loadMission(const std::vector<Waypoint>& waypoints);
    void setTargetPosition(double lat, double lon);
    
    // Durum erişimi
    VehicleState getState() const;
    
    // Kontrol çıktıları
    double getRudderCommand() const;    // -1.0 to 1.0
    double getThrottleCommand() const;  // 0.0 to 1.0

private:
    // Sensör füzyon (Extended Kalman Filter)
    std::unique_ptr<EKFFilter> ekf_;
    
    // PID kontrolcüler
    PIDController heading_pid_;
    PIDController speed_pid_;
    PIDController cross_track_pid_;
    
    // Durum değişkenleri
    VehicleState current_state_;
    NavigationMode current_mode_;
    std::vector<Waypoint> mission_waypoints_;
    size_t current_waypoint_index_;
    
    // Yardımcı metodlar
    double calculateCrossTrackError();
    double calculateHeadingToWaypoint();
    bool isWaypointReached();
    void advanceWaypoint();
};

} // namespace kamikaze::navigation
```

### 3.2 AI/ML Hedef Tanıma Modülü

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                      AI HEDEF TANIMA PİPELINE                               │
├─────────────────────────────────────────────────────────────────────────────┤
│                                                                             │
│  ┌──────────┐    ┌──────────┐    ┌──────────┐    ┌──────────┐             │
│  │ EO/IR    │───►│ Ön       │───►│ YOLO v8  │───►│ Hedef    │             │
│  │ Görüntü  │    │ İşleme   │    │ Nesne    │    │ Takip    │             │
│  │          │    │          │    │ Tespit   │    │ (SORT)   │             │
│  └──────────┘    └──────────┘    └──────────┘    └──────────┘             │
│                                        │               │                   │
│                                        ▼               ▼                   │
│                                  ┌──────────┐    ┌──────────┐             │
│                                  │ Gemi     │    │ Hedef    │             │
│                                  │ Sınıf-   │    │ Öncelik- │             │
│                                  │ landırma │    │ lendirme │             │
│                                  │ (ResNet) │    │          │             │
│                                  └──────────┘    └──────────┘             │
│                                        │               │                   │
│                                        ▼               ▼                   │
│                                  ┌─────────────────────────┐               │
│                                  │    HEDEF VERİ TABANI    │               │
│                                  │ - ID, Sınıf, Konum      │               │
│                                  │ - Hız, Yön, Tehdit      │               │
│                                  └─────────────────────────┘               │
│                                                                             │
└─────────────────────────────────────────────────────────────────────────────┘
```

**Kod Yapısı (Python - AI Pipeline):**

```python
# ai_ml/object_detection/ship_detector.py

import numpy as np
import cv2
from ultralytics import YOLO
from dataclasses import dataclass
from typing import List, Tuple, Optional
from enum import Enum

class ShipClass(Enum):
    """Gemi sınıfları"""
    UNKNOWN = 0
    MERCHANT = 1          # Ticari gemi
    TANKER = 2            # Tanker
    CONTAINER = 3         # Konteyner gemisi
    FISHING = 4           # Balıkçı teknesi
    WARSHIP_SMALL = 5     # Küçük savaş gemisi (korvet, karakol)
    WARSHIP_MEDIUM = 6    # Orta savaş gemisi (fırkateyn)
    WARSHIP_LARGE = 7     # Büyük savaş gemisi (destroyer, kruvazör)
    CARRIER = 8           # Uçak gemisi
    SUBMARINE = 9         # Denizaltı (yüzeyde)
    AUXILIARY = 10        # Destek gemisi

@dataclass
class Detection:
    """Algılama sonucu"""
    track_id: int
    bbox: Tuple[int, int, int, int]  # x1, y1, x2, y2
    confidence: float
    ship_class: ShipClass
    bearing: float          # Kerteriz (derece)
    range_estimate: float   # Tahmini mesafe (m)
    velocity: Tuple[float, float]  # vx, vy piksel/sn
    threat_level: float     # 0.0 - 1.0

class ShipDetector:
    """Ana gemi algılama sınıfı"""
    
    def __init__(self, model_path: str, 
                 classifier_path: str,
                 confidence_threshold: float = 0.5):
        """
        Args:
            model_path: YOLO model dosyası (.pt)
            classifier_path: Gemi sınıflandırma modeli
            confidence_threshold: Minimum güven eşiği
        """
        self.detector = YOLO(model_path)
        self.classifier = self._load_classifier(classifier_path)
        self.tracker = SORTTracker()
        self.conf_threshold = confidence_threshold
        
        # Gemi boyut referansları (metre cinsinden)
        self.ship_sizes = {
            ShipClass.FISHING: (10, 30),
            ShipClass.WARSHIP_SMALL: (50, 100),
            ShipClass.WARSHIP_MEDIUM: (100, 150),
            ShipClass.WARSHIP_LARGE: (150, 200),
            ShipClass.CARRIER: (250, 350),
        }
    
    def detect(self, frame: np.ndarray, 
               camera_params: dict) -> List[Detection]:
        """
        Tek frame'de gemi algılama
        
        Args:
            frame: BGR görüntü (np.ndarray)
            camera_params: Kamera parametreleri (FOV, piksel boyutu vb.)
            
        Returns:
            Detection listesi
        """
        # 1. YOLO ile nesne tespiti
        results = self.detector(frame, conf=self.conf_threshold)[0]
        
        detections = []
        for box in results.boxes:
            bbox = box.xyxy[0].cpu().numpy().astype(int)
            conf = float(box.conf)
            
            # 2. Gemi sınıflandırma
            crop = self._extract_roi(frame, bbox)
            ship_class = self._classify_ship(crop)
            
            # 3. Mesafe tahmini (görüntü boyutundan)
            range_est = self._estimate_range(bbox, ship_class, camera_params)
            
            # 4. Kerteriz hesaplama
            bearing = self._calculate_bearing(bbox, frame.shape, camera_params)
            
            detections.append({
                'bbox': tuple(bbox),
                'confidence': conf,
                'ship_class': ship_class,
                'range': range_est,
                'bearing': bearing
            })
        
        # 5. Hedef takibi (SORT algoritması)
        tracked = self.tracker.update(detections)
        
        # 6. Tehdit değerlendirme
        return self._assess_threats(tracked)
    
    def _classify_ship(self, roi: np.ndarray) -> ShipClass:
        """Gemi tipini sınıflandır"""
        # ResNet tabanlı sınıflandırma
        preprocessed = self._preprocess_for_classifier(roi)
        prediction = self.classifier.predict(preprocessed)
        return ShipClass(np.argmax(prediction))
    
    def _estimate_range(self, bbox: Tuple, 
                        ship_class: ShipClass,
                        camera_params: dict) -> float:
        """
        Görüntü boyutundan mesafe tahmini
        
        Kullanılan formül: 
        Range = (Actual_Size * Focal_Length) / Pixel_Size
        """
        pixel_height = bbox[3] - bbox[1]
        
        if ship_class in self.ship_sizes:
            actual_size = np.mean(self.ship_sizes[ship_class])
        else:
            actual_size = 50  # Varsayılan
        
        focal_length = camera_params.get('focal_length', 50)  # mm
        sensor_height = camera_params.get('sensor_height', 24)  # mm
        image_height = camera_params.get('image_height', 1080)
        
        range_m = (actual_size * focal_length * image_height) / \
                  (pixel_height * sensor_height)
        
        return range_m
    
    def _assess_threats(self, 
                        tracked_objects: List[Detection]) -> List[Detection]:
        """
        Hedef tehdit seviyesi değerlendirmesi
        
        Faktörler:
        - Gemi tipi (savaş gemisi > ticari)
        - Mesafe (yakın > uzak)
        - Hız ve yön (yaklaşan > uzaklaşan)
        - Boyut (büyük > küçük)
        """
        for obj in tracked_objects:
            threat_score = 0.0
            
            # Gemi tipi faktörü
            type_weights = {
                ShipClass.CARRIER: 1.0,
                ShipClass.WARSHIP_LARGE: 0.9,
                ShipClass.WARSHIP_MEDIUM: 0.8,
                ShipClass.WARSHIP_SMALL: 0.7,
                ShipClass.AUXILIARY: 0.3,
                ShipClass.MERCHANT: 0.1,
            }
            threat_score += type_weights.get(obj.ship_class, 0.5) * 0.4
            
            # Mesafe faktörü (ters orantılı)
            if obj.range_estimate < 1000:
                threat_score += 0.3
            elif obj.range_estimate < 5000:
                threat_score += 0.2
            else:
                threat_score += 0.1
            
            # Yaklaşma faktörü
            if self._is_approaching(obj):
                threat_score += 0.3
            
            obj.threat_level = min(threat_score, 1.0)
        
        return sorted(tracked_objects, 
                     key=lambda x: x.threat_level, 
                     reverse=True)


class SORTTracker:
    """Simple Online Realtime Tracking (SORT) implementasyonu"""
    
    def __init__(self, max_age: int = 30, min_hits: int = 3):
        self.max_age = max_age
        self.min_hits = min_hits
        self.tracks = []
        self.frame_count = 0
    
    def update(self, detections: List[dict]) -> List[Detection]:
        """Takip güncelleme"""
        self.frame_count += 1
        # Kalman filtresi tabanlı takip implementasyonu
        # ... (detaylı implementasyon)
        pass
```

### 3.3 Terminal Rehberlik Modülü

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                     TERMİNAL REHBERLİK SİSTEMİ                              │
├─────────────────────────────────────────────────────────────────────────────┤
│                                                                             │
│                        ┌─────────────┐                                     │
│                        │   HEDEF     │                                     │
│                        │   GEMİ      │                                     │
│                        └──────┬──────┘                                     │
│                               │                                            │
│                               │ Hedef Vektörü                              │
│                               ▼                                            │
│    ┌──────────────────────────────────────────────────────┐               │
│    │              TERMİNAL REHBERLİK YASALARI             │               │
│    │                                                      │               │
│    │  1. Proportional Navigation (PN)                     │               │
│    │     a_cmd = N * Vc * dλ/dt                           │               │
│    │                                                      │               │
│    │  2. Augmented PN (APN)                               │               │
│    │     a_cmd = N * Vc * dλ/dt + (N/2) * a_target        │               │
│    │                                                      │               │
│    │  3. Optimal Guidance (OG)                            │               │
│    │     a_cmd = -3*Vc²/R * (θ - θ_f) - 2*Vc*θ_dot        │               │
│    │                                                      │               │
│    └──────────────────────────────────────────────────────┘               │
│                               │                                            │
│                               ▼                                            │
│                        ┌─────────────┐                                     │
│                        │  KAMİKAZE   │                                     │
│                        │    IDA      │◄─── Manevra Komutu                  │
│                        └─────────────┘                                     │
│                                                                             │
└─────────────────────────────────────────────────────────────────────────────┘
```

**Kod Yapısı (C++):**

```cpp
// navigation/terminal_guidance/terminal_guidance.hpp

#pragma once

#include <cmath>
#include <Eigen/Dense>
#include "gnc_core/gnc_controller.hpp"

namespace kamikaze::guidance {

struct TargetState {
    Eigen::Vector2d position;      // NED koordinatları
    Eigen::Vector2d velocity;      // Hız vektörü
    Eigen::Vector2d acceleration;  // İvme tahmini
    double heading;
    uint64_t last_update;
};

struct GuidanceCommand {
    double heading_rate;    // Dönüş hızı komutu (rad/s)
    double acceleration;    // İleri ivme komutu (m/s²)
    double time_to_impact;  // Tahmini çarpma zamanı (s)
};

enum class GuidanceLaw {
    PURE_PURSUIT,           // Saf takip
    PROPORTIONAL_NAV,       // Oransal navigasyon
    AUGMENTED_PN,           // Artırılmış PN
    OPTIMAL_GUIDANCE,       // Optimal rehberlik
    PREDICTIVE              // Tahmine dayalı
};

class TerminalGuidance {
public:
    TerminalGuidance(GuidanceLaw law = GuidanceLaw::PROPORTIONAL_NAV);
    
    /**
     * @brief Terminal rehberlik hesaplaması
     * @param own_state Araç durumu
     * @param target Hedef durumu
     * @return Rehberlik komutu
     */
    GuidanceCommand compute(const VehicleState& own_state,
                           const TargetState& target);
    
    /**
     * @brief Rehberlik yasası seçimi
     */
    void setGuidanceLaw(GuidanceLaw law);
    
    /**
     * @brief Çarpma noktası tahmini
     */
    Eigen::Vector2d predictImpactPoint(const VehicleState& own,
                                        const TargetState& target);

private:
    GuidanceLaw current_law_;
    
    // Navigasyon sabiti (tipik: 3-5)
    static constexpr double NAV_CONSTANT = 4.0;
    
    // Minimum angajman mesafesi (m)
    static constexpr double MIN_ENGAGEMENT_RANGE = 100.0;
    
    // Maksimum dönüş hızı (rad/s)
    static constexpr double MAX_TURN_RATE = 0.5;
    
    /**
     * Oransal Navigasyon (PN)
     * 
     * a_cmd = N * Vc * (dλ/dt)
     * 
     * N: Navigasyon sabiti
     * Vc: Kapanış hızı
     * dλ/dt: LOS (Line of Sight) açısal hızı
     */
    GuidanceCommand proportionalNavigation(
        const Eigen::Vector2d& relative_pos,
        const Eigen::Vector2d& relative_vel);
    
    /**
     * Artırılmış Oransal Navigasyon (APN)
     * Hedef manevrasını kompanze eder
     */
    GuidanceCommand augmentedPN(
        const Eigen::Vector2d& relative_pos,
        const Eigen::Vector2d& relative_vel,
        const Eigen::Vector2d& target_accel);
    
    /**
     * LOS açısı hesaplama
     */
    double calculateLOSAngle(const Eigen::Vector2d& relative_pos);
    
    /**
     * LOS açısal hızı hesaplama
     */
    double calculateLOSRate(const Eigen::Vector2d& relative_pos,
                           const Eigen::Vector2d& relative_vel);
    
    /**
     * Kapanış hızı hesaplama
     */
    double calculateClosingVelocity(const Eigen::Vector2d& relative_pos,
                                    const Eigen::Vector2d& relative_vel);
};

// Terminal Guidance implementasyonu
GuidanceCommand TerminalGuidance::proportionalNavigation(
    const Eigen::Vector2d& relative_pos,
    const Eigen::Vector2d& relative_vel) {
    
    GuidanceCommand cmd;
    
    // Mesafe
    double range = relative_pos.norm();
    
    // LOS açısı
    double los_angle = std::atan2(relative_pos.y(), relative_pos.x());
    
    // LOS açısal hızı
    // dλ/dt = (Vr_perp) / R
    Eigen::Vector2d los_unit = relative_pos.normalized();
    Eigen::Vector2d los_perp(-los_unit.y(), los_unit.x());
    double vel_perp = relative_vel.dot(los_perp);
    double los_rate = vel_perp / range;
    
    // Kapanış hızı
    double closing_vel = -relative_vel.dot(los_unit);
    
    // PN komutu
    double lateral_accel = NAV_CONSTANT * closing_vel * los_rate;
    
    // Dönüş hızına çevir
    double speed = closing_vel; // Basitleştirilmiş
    cmd.heading_rate = std::clamp(lateral_accel / speed, 
                                  -MAX_TURN_RATE, MAX_TURN_RATE);
    
    // Tahmini çarpma zamanı
    cmd.time_to_impact = range / closing_vel;
    
    // Tam gaz (terminal fazda)
    cmd.acceleration = 10.0; // m/s² (motor limiti)
    
    return cmd;
}

} // namespace kamikaze::guidance
```

---

## 4. İLETİŞİM PROTOKOL YIĞINI

### 4.1 Protokol Mimarisi

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                      İLETİŞİM PROTOKOL KATMANLARI                          │
├─────────────────────────────────────────────────────────────────────────────┤
│                                                                             │
│  ┌─────────────────────────────────────────────────────────────────────┐   │
│  │ KATMAN 7 - Uygulama                                                 │   │
│  │  - MAVLink v2 (Araç kontrolü)                                       │   │
│  │  - STANAG 4586 (NATO interoperabilite)                              │   │
│  │  - Custom C2 Protocol (Misyon özel)                                 │   │
│  └─────────────────────────────────────────────────────────────────────┘   │
│                                    │                                       │
│  ┌─────────────────────────────────▼───────────────────────────────────┐   │
│  │ KATMAN 6 - Sunum                                                    │   │
│  │  - Protobuf serializasyon                                           │   │
│  │  - Video kodek (H.265/HEVC)                                         │   │
│  │  - Veri sıkıştırma (LZ4)                                            │   │
│  └─────────────────────────────────────────────────────────────────────┘   │
│                                    │                                       │
│  ┌─────────────────────────────────▼───────────────────────────────────┐   │
│  │ KATMAN 5 - Oturum                                                   │   │
│  │  - Bağlantı yönetimi                                                │   │
│  │  - Kimlik doğrulama                                                 │   │
│  │  - Oturum anahtarı değişimi                                         │   │
│  └─────────────────────────────────────────────────────────────────────┘   │
│                                    │                                       │
│  ┌─────────────────────────────────▼───────────────────────────────────┐   │
│  │ KATMAN 4 - Taşıma                                                   │   │
│  │  - UDP (Telemetri - düşük gecikme)                                  │   │
│  │  - TCP (Kritik komutlar - güvenilir)                                │   │
│  │  - Custom ARQ (Kayıp paket yönetimi)                                │   │
│  └─────────────────────────────────────────────────────────────────────┘   │
│                                    │                                       │
│  ┌─────────────────────────────────▼───────────────────────────────────┐   │
│  │ KATMAN 3 - Ağ                                                       │   │
│  │  - IPv4/IPv6                                                        │   │
│  │  - Mesh routing (AODV/OLSR)                                         │   │
│  │  - QoS yönetimi                                                     │   │
│  └─────────────────────────────────────────────────────────────────────┘   │
│                                    │                                       │
│  ┌─────────────────────────────────▼───────────────────────────────────┐   │
│  │ KATMAN 2 - Veri Bağı                                                │   │
│  │  - 802.11ax (Mesh)                                                  │   │
│  │  - DVB-S2 (SATCOM)                                                  │   │
│  │  - Proprietary waveform (Taktik datalink)                           │   │
│  └─────────────────────────────────────────────────────────────────────┘   │
│                                    │                                       │
│  ┌─────────────────────────────────▼───────────────────────────────────┐   │
│  │ KATMAN 1 - Fiziksel                                                 │   │
│  │  - RF: C-Band (5 GHz), Ku-Band (14 GHz)                             │   │
│  │  - Modülasyon: QPSK, 8PSK, 16QAM                                    │   │
│  │  - Frekans atlamalı yayın (FHSS)                                    │   │
│  └─────────────────────────────────────────────────────────────────────┘   │
│                                                                             │
└─────────────────────────────────────────────────────────────────────────────┘
```

### 4.2 MAVLink Mesaj Yapısı

```cpp
// communication/datalink/mavlink_handler.hpp

#pragma once

#include <mavlink/v2.0/common/mavlink.h>
#include <queue>
#include <mutex>

namespace kamikaze::comms {

// Özel mesaj ID'leri (MAVLink reserved: 180-229)
enum CustomMessageId {
    MSG_TARGET_DESIGNATION = 180,
    MSG_ENGAGEMENT_STATUS = 181,
    MSG_TERMINAL_GUIDANCE = 182,
    MSG_SWARM_COORDINATION = 183,
    MSG_THREAT_ALERT = 184,
};

#pragma pack(push, 1)
struct TargetDesignation {
    uint8_t target_id;
    float latitude;      // Derece
    float longitude;     // Derece
    float altitude;      // Metre (USV için 0)
    float speed;         // m/s
    float heading;       // Derece
    uint8_t target_type; // ShipClass enum
    uint8_t priority;    // 1-10
    uint8_t engage;      // 0: Track, 1: Engage
};

struct EngagementStatus {
    uint8_t vehicle_id;
    uint8_t target_id;
    uint8_t status;      // 0: Searching, 1: Tracking, 2: Terminal, 3: Complete
    float range_to_target;
    float time_to_impact;
    float confidence;
};
#pragma pack(pop)

class MAVLinkHandler {
public:
    MAVLinkHandler(uint8_t system_id, uint8_t component_id);
    
    // Mesaj gönderme
    bool sendHeartbeat();
    bool sendPosition(const VehicleState& state);
    bool sendTargetDesignation(const TargetDesignation& target);
    bool sendEngagementStatus(const EngagementStatus& status);
    
    // Mesaj alma
    bool parseMessage(const uint8_t* buffer, size_t len);
    
    // Kuyruk yönetimi
    bool hasIncomingCommand() const;
    mavlink_message_t getNextCommand();

private:
    uint8_t sys_id_;
    uint8_t comp_id_;
    mavlink_status_t status_;
    
    std::queue<mavlink_message_t> command_queue_;
    mutable std::mutex queue_mutex_;
    
    // Mesaj işleyiciler
    void handleCommand(const mavlink_message_t& msg);
    void handleMissionItem(const mavlink_message_t& msg);
    void handleTargetDesignation(const mavlink_message_t& msg);
};

} // namespace kamikaze::comms
```

---

## 5. SÜRÜ İSTİHBARATI (SWARM) MİMARİSİ

### 5.1 Sürü Koordinasyon Sistemi

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                     SÜRÜ KOORDİNASYON MİMARİSİ                              │
├─────────────────────────────────────────────────────────────────────────────┤
│                                                                             │
│       IDA #1              IDA #2              IDA #3              IDA #4   │
│         │                   │                   │                   │      │
│         │       Mesh Network (Peer-to-Peer)     │                   │      │
│         └───────────────────┼───────────────────┼───────────────────┘      │
│                             │                   │                          │
│                             ▼                   ▼                          │
│                 ┌─────────────────────────────────────┐                    │
│                 │     DAĞITIK KARAR MEKANİZMASI       │                    │
│                 │                                     │                    │
│                 │  - Hedef paylaşımı                  │                    │
│                 │  - Çakışma çözümleme                │                    │
│                 │  - Formasyon kontrolü               │                    │
│                 │  - Lider seçimi                     │                    │
│                 │  - Görev tahsisi                    │                    │
│                 └─────────────────────────────────────┘                    │
│                                    │                                       │
│                                    ▼                                       │
│                 ┌─────────────────────────────────────┐                    │
│                 │         KONSENSİS ALGORİTMASI       │                    │
│                 │                                     │                    │
│                 │  - Raft / Paxos tabanlı             │                    │
│                 │  - Byzantine fault tolerant         │                    │
│                 │  - Ağ bölünme direnci               │                    │
│                 └─────────────────────────────────────┘                    │
│                                                                             │
└─────────────────────────────────────────────────────────────────────────────┘
```

**Kod Yapısı (C++):**

```cpp
// ai_ml/swarm/swarm_coordinator.hpp

#pragma once

#include <vector>
#include <map>
#include <optional>
#include "communication/mesh_network/mesh_node.hpp"

namespace kamikaze::swarm {

struct SwarmMember {
    uint8_t id;
    VehicleState state;
    bool is_alive;
    std::optional<uint8_t> assigned_target;
    uint64_t last_heartbeat;
};

struct SharedTarget {
    uint8_t target_id;
    TargetState state;
    std::vector<uint8_t> tracking_members;  // Bu hedefi takip eden üyeler
    std::optional<uint8_t> engaged_by;      // Angaje eden üye
    float threat_level;
};

enum class SwarmRole {
    LEADER,         // Sürü lideri
    SCOUT,          // Keşif
    ATTACKER,       // Saldırı
    DECOY,          // Aldatma
    RELAY           // İletişim röle
};

class SwarmCoordinator {
public:
    SwarmCoordinator(uint8_t own_id, MeshNode& network);
    
    /**
     * @brief Periyodik güncelleme (10 Hz)
     */
    void update(double dt);
    
    /**
     * @brief Hedef paylaşımı
     */
    void shareTarget(const TargetState& target);
    
    /**
     * @brief Hedef tahsisi
     * Optimal hedef-araç eşleşmesi (Hungarian algoritması)
     */
    void allocateTargets();
    
    /**
     * @brief Çarpışma önleme
     */
    bool checkCollisionRisk(const VehicleState& planned_path);
    
    /**
     * @brief Lider seçimi
     * Ağ durumuna göre dinamik lider belirleme
     */
    void electLeader();

private:
    uint8_t own_id_;
    MeshNode& network_;
    
    std::map<uint8_t, SwarmMember> members_;
    std::map<uint8_t, SharedTarget> shared_targets_;
    
    SwarmRole current_role_;
    std::optional<uint8_t> leader_id_;
    
    // Konsensüs
    void broadcastState();
    void processHeartbeat(const SwarmMember& member);
    
    // Hedef tahsis optimizasyonu
    std::map<uint8_t, uint8_t> hungarianAssignment(
        const std::vector<SwarmMember>& attackers,
        const std::vector<SharedTarget>& targets);
    
    // Formasyon kontrolü
    Eigen::Vector2d calculateFormationPosition(SwarmRole role);
};

} // namespace kamikaze::swarm
```

---

## 6. GÜVENLİK VE EMNİYET YAZILIMI

### 6.1 Güvenlik Durum Makinesi

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                     SİLAH GÜVENLİK DURUM MAKİNESİ                           │
├─────────────────────────────────────────────────────────────────────────────┤
│                                                                             │
│  ┌─────────────┐                                                           │
│  │   SAFE      │◄─────────────────────────────────────┐                    │
│  │  (Güvenli)  │                                      │                    │
│  │             │  Silah devre dışı                    │                    │
│  │             │  Fünye inaktif                       │  Abort komutu      │
│  └──────┬──────┘                                      │  veya timeout      │
│         │                                             │                    │
│         │ Master Arm ON                               │                    │
│         │ + GCS onayı                                 │                    │
│         ▼                                             │                    │
│  ┌─────────────┐                                      │                    │
│  │   ARMED     │                                      │                    │
│  │  (Silahlanmış)                                     │                    │
│  │             │  Fünye aktif                         │                    │
│  │             │  Güvenlik kilidi çözük               │                    │
│  └──────┬──────┘                                      │                    │
│         │                                             │                    │
│         │ Hedef kilitli                               │                    │
│         │ + Mesafe < 5km                              │                    │
│         ▼                                             │                    │
│  ┌─────────────┐                                      │                    │
│  │  TERMINAL   │──────────────────────────────────────┤                    │
│  │  (Terminal) │                                      │                    │
│  │             │  Dönüş yok                           │                    │
│  │             │  Tam otonom                          │                    │
│  └──────┬──────┘                                      │                    │
│         │                                             │                    │
│         │ Çarpma algılandı                            │                    │
│         │ veya zamanlayıcı                            │                    │
│         ▼                                             │                    │
│  ┌─────────────┐                                      │                    │
│  │  DETONATE   │                                      │                    │
│  │  (Patlama)  │                                      │                    │
│  │             │  SON DURUM                           │                    │
│  └─────────────┘                                      │                    │
│                                                                             │
│                                                                             │
│  ABORT DURUMU (herhangi bir aşamadan):                                     │
│  ┌─────────────┐                                                           │
│  │   ABORT     │  - Batırma (scuttle)                                      │
│  │             │  - Patlayıcı güvenliğe alma                               │
│  │             │  - Veri silme                                             │
│  └─────────────┘                                                           │
│                                                                             │
└─────────────────────────────────────────────────────────────────────────────┘
```

---

## 7. GELİŞTİRME ARAÇLARI VE ORTAMI

### 7.1 Geliştirme Ortamı

| Bileşen | Araç/Versiyon |
|---------|---------------|
| IDE | CLion 2024, VS Code |
| Derleyici | GCC 12+ (ARM cross-compile) |
| Build Sistemi | CMake 3.25+, Bazel |
| RTOS | VxWorks 7 veya FreeRTOS |
| AI Framework | TensorRT, ONNX Runtime |
| Simülasyon | Gazebo, Unity ML-Agents |
| Versiyon Kontrolü | Git + GitLab CI/CD |
| Test Framework | Google Test, Catch2 |
| Statik Analiz | Clang-Tidy, Coverity |

### 7.2 CI/CD Pipeline

```yaml
# .gitlab-ci.yml

stages:
  - build
  - test
  - analysis
  - simulate
  - deploy

variables:
  ARM_TOOLCHAIN: /opt/gcc-arm-none-eabi-12
  
build_x86:
  stage: build
  script:
    - mkdir build && cd build
    - cmake -DCMAKE_BUILD_TYPE=Release ..
    - make -j$(nproc)
  artifacts:
    paths:
      - build/

build_arm:
  stage: build
  script:
    - mkdir build_arm && cd build_arm
    - cmake -DCMAKE_TOOLCHAIN_FILE=../cmake/arm-toolchain.cmake ..
    - make -j$(nproc)
  artifacts:
    paths:
      - build_arm/

unit_tests:
  stage: test
  script:
    - cd build
    - ctest --output-on-failure
  dependencies:
    - build_x86

integration_tests:
  stage: test
  script:
    - cd build
    - ./integration_tests --gtest_output=xml:report.xml
  artifacts:
    reports:
      junit: build/report.xml

static_analysis:
  stage: analysis
  script:
    - clang-tidy src/**/*.cpp --checks=*
    - cppcheck --enable=all src/

sitl_simulation:
  stage: simulate
  script:
    - cd simulation/sitl
    - python3 run_sitl_tests.py --scenario=all
  artifacts:
    paths:
      - simulation/sitl/results/

deploy_to_target:
  stage: deploy
  script:
    - scp build_arm/kamikaze_ida.bin target@192.168.1.100:/opt/
  only:
    - main
  when: manual
```

---

## 8. TEST VE DOĞRULAMA

### 8.1 Yazılım Test Matrisi

| Test Tipi | Kapsam | Araç | Frekans |
|-----------|--------|------|---------|
| Birim Test | %80+ | GTest | Her commit |
| Entegrasyon | Alt sistemler | Custom | Günlük |
| SITL | Tam sistem | Gazebo | Haftalık |
| HIL | Donanım entegre | dSPACE | Aylık |
| Kabul | Gerçek ortam | - | Prototip |

### 8.2 Kod Kalite Metrikleri

| Metrik | Hedef |
|--------|-------|
| Birim Test Kapsamı | > 80% |
| Siklik Karmaşıklık | < 15 |
| Çoğaltma Oranı | < 3% |
| Teknik Borç | < 5 gün |
| Kritik Hata | 0 |

---

*Belge Sonu - Yazılım Mimarisi v1.0*
