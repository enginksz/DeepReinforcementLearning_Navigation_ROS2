"""
Kamikaze IDA - Gemi Algılama ve Sınıflandırma Modülü

Bu modül, EO/IR kameradan gelen görüntülerde gemi tespiti,
sınıflandırma ve tehdit değerlendirmesi yapar.

Versiyon: 1.0
Tarih: Aralık 2026
"""

import numpy as np
import cv2
from dataclasses import dataclass, field
from typing import List, Tuple, Optional, Dict
from enum import Enum, auto
from abc import ABC, abstractmethod
import logging
from collections import deque

logger = logging.getLogger(__name__)


class ShipClass(Enum):
    """Gemi sınıflandırma kategorileri"""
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


class ThreatLevel(Enum):
    """Tehdit seviyesi"""
    NONE = 0
    LOW = 1
    MEDIUM = 2
    HIGH = 3
    CRITICAL = 4


@dataclass
class BoundingBox:
    """Sınırlayıcı kutu"""
    x1: int
    y1: int
    x2: int
    y2: int
    
    @property
    def width(self) -> int:
        return self.x2 - self.x1
    
    @property
    def height(self) -> int:
        return self.y2 - self.y1
    
    @property
    def center(self) -> Tuple[int, int]:
        return ((self.x1 + self.x2) // 2, (self.y1 + self.y2) // 2)
    
    @property
    def area(self) -> int:
        return self.width * self.height


@dataclass
class Detection:
    """Tek bir algılama sonucu"""
    track_id: int
    bbox: BoundingBox
    confidence: float
    ship_class: ShipClass
    bearing: float          # Kerteriz (derece, 0-360)
    range_estimate: float   # Tahmini mesafe (metre)
    velocity: Tuple[float, float] = (0.0, 0.0)  # vx, vy (piksel/sn)
    threat_level: ThreatLevel = ThreatLevel.NONE
    track_age: int = 0      # Takip yaşı (frame sayısı)
    is_engaging: bool = False


@dataclass
class CameraParams:
    """Kamera parametreleri"""
    focal_length_mm: float = 50.0
    sensor_width_mm: float = 36.0
    sensor_height_mm: float = 24.0
    image_width: int = 1920
    image_height: int = 1080
    hfov_deg: float = 40.0  # Yatay görüş açısı
    
    @property
    def pixels_per_degree(self) -> float:
        return self.image_width / self.hfov_deg


class ObjectDetector(ABC):
    """Nesne algılama temel sınıfı"""
    
    @abstractmethod
    def detect(self, frame: np.ndarray) -> List[Dict]:
        """
        Görüntüde nesne algılama
        
        Args:
            frame: BGR görüntü (HxWx3)
            
        Returns:
            Algılama listesi [{'bbox': (x1,y1,x2,y2), 'conf': float, 'class': int}]
        """
        pass


class YOLOv8Detector(ObjectDetector):
    """YOLOv8 tabanlı gemi algılama"""
    
    def __init__(self, model_path: str, confidence_threshold: float = 0.5):
        """
        Args:
            model_path: YOLO model dosyası (.pt veya .onnx)
            confidence_threshold: Minimum güven eşiği
        """
        self.conf_threshold = confidence_threshold
        self._load_model(model_path)
    
    def _load_model(self, model_path: str):
        """Model yükleme"""
        try:
            from ultralytics import YOLO
            self.model = YOLO(model_path)
            logger.info(f"YOLO model loaded: {model_path}")
        except ImportError:
            logger.warning("Ultralytics not found, using mock detector")
            self.model = None
    
    def detect(self, frame: np.ndarray) -> List[Dict]:
        """YOLO ile nesne algılama"""
        if self.model is None:
            return self._mock_detect(frame)
        
        results = self.model(frame, conf=self.conf_threshold, verbose=False)[0]
        
        detections = []
        for box in results.boxes:
            bbox = box.xyxy[0].cpu().numpy().astype(int)
            detections.append({
                'bbox': tuple(bbox),
                'conf': float(box.conf),
                'class': int(box.cls)
            })
        
        return detections
    
    def _mock_detect(self, frame: np.ndarray) -> List[Dict]:
        """Test için sahte algılama"""
        return []


class ShipClassifier:
    """Gemi tipi sınıflandırıcı"""
    
    SHIP_SIZE_REFERENCE = {
        ShipClass.FISHING: (10, 30),
        ShipClass.WARSHIP_SMALL: (50, 100),
        ShipClass.WARSHIP_MEDIUM: (100, 150),
        ShipClass.WARSHIP_LARGE: (150, 200),
        ShipClass.CARRIER: (250, 350),
        ShipClass.TANKER: (200, 350),
        ShipClass.CONTAINER: (200, 400),
        ShipClass.MERCHANT: (100, 200),
        ShipClass.AUXILIARY: (80, 150),
    }
    
    def __init__(self, model_path: Optional[str] = None):
        """
        Args:
            model_path: Sınıflandırma modeli yolu (opsiyonel)
        """
        self.model = None
        if model_path:
            self._load_model(model_path)
    
    def _load_model(self, model_path: str):
        """Sınıflandırma modeli yükle"""
        pass
    
    def classify(self, roi: np.ndarray) -> Tuple[ShipClass, float]:
        """
        ROI'den gemi tipini sınıflandır
        
        Args:
            roi: Gemi görüntüsü (kırpılmış)
            
        Returns:
            (ShipClass, confidence)
        """
        if self.model is None:
            return self._rule_based_classify(roi)
        
        return ShipClass.UNKNOWN, 0.5
    
    def _rule_based_classify(self, roi: np.ndarray) -> Tuple[ShipClass, float]:
        """Kural tabanlı basit sınıflandırma"""
        h, w = roi.shape[:2]
        aspect_ratio = w / max(h, 1)
        
        if aspect_ratio > 5:
            return ShipClass.CONTAINER, 0.6
        elif aspect_ratio > 3:
            return ShipClass.WARSHIP_MEDIUM, 0.5
        elif aspect_ratio > 2:
            return ShipClass.WARSHIP_SMALL, 0.5
        else:
            return ShipClass.FISHING, 0.4
    
    def get_reference_size(self, ship_class: ShipClass) -> Tuple[float, float]:
        """Gemi tipi için referans boyut (min, max metre)"""
        return self.SHIP_SIZE_REFERENCE.get(ship_class, (50, 100))


class KalmanTracker:
    """Kalman filtresi tabanlı nesne takip"""
    
    def __init__(self, initial_bbox: BoundingBox):
        self.id = id(self)
        self.age = 0
        self.hits = 1
        self.time_since_update = 0
        
        self.kf = cv2.KalmanFilter(7, 4)
        
        self.kf.measurementMatrix = np.array([
            [1, 0, 0, 0, 0, 0, 0],
            [0, 1, 0, 0, 0, 0, 0],
            [0, 0, 1, 0, 0, 0, 0],
            [0, 0, 0, 1, 0, 0, 0]
        ], dtype=np.float32)
        
        self.kf.transitionMatrix = np.array([
            [1, 0, 0, 0, 1, 0, 0],
            [0, 1, 0, 0, 0, 1, 0],
            [0, 0, 1, 0, 0, 0, 1],
            [0, 0, 0, 1, 0, 0, 0],
            [0, 0, 0, 0, 1, 0, 0],
            [0, 0, 0, 0, 0, 1, 0],
            [0, 0, 0, 0, 0, 0, 1]
        ], dtype=np.float32)
        
        cx, cy = initial_bbox.center
        self.kf.statePost = np.array([
            [cx], [cy], [initial_bbox.width], [initial_bbox.height],
            [0], [0], [0]
        ], dtype=np.float32)
    
    def predict(self) -> BoundingBox:
        """Sonraki pozisyon tahmini"""
        pred = self.kf.predict()
        cx, cy, w, h = pred[0, 0], pred[1, 0], pred[2, 0], pred[3, 0]
        
        return BoundingBox(
            int(cx - w/2), int(cy - h/2),
            int(cx + w/2), int(cy + h/2)
        )
    
    def update(self, bbox: BoundingBox):
        """Ölçüm ile güncelleme"""
        cx, cy = bbox.center
        measurement = np.array([
            [cx], [cy], [bbox.width], [bbox.height]
        ], dtype=np.float32)
        
        self.kf.correct(measurement)
        self.hits += 1
        self.time_since_update = 0
        self.age += 1
    
    @property
    def velocity(self) -> Tuple[float, float]:
        """Hız tahmini (piksel/frame)"""
        return (self.kf.statePost[4, 0], self.kf.statePost[5, 0])


class MultiObjectTracker:
    """Çoklu nesne takip sistemi (SORT benzeri)"""
    
    def __init__(self, max_age: int = 30, min_hits: int = 3, iou_threshold: float = 0.3):
        """
        Args:
            max_age: Kayıp takip için maksimum frame sayısı
            min_hits: Onay için minimum hit sayısı
            iou_threshold: Eşleştirme için minimum IoU
        """
        self.max_age = max_age
        self.min_hits = min_hits
        self.iou_threshold = iou_threshold
        
        self.trackers: List[KalmanTracker] = []
        self.frame_count = 0
        self._next_id = 0
    
    def update(self, detections: List[BoundingBox]) -> List[Tuple[int, BoundingBox]]:
        """
        Takip güncelleme
        
        Args:
            detections: Yeni algılamalar
            
        Returns:
            [(track_id, bbox), ...] onaylanmış takipler
        """
        self.frame_count += 1
        
        predictions = [t.predict() for t in self.trackers]
        
        if len(predictions) > 0 and len(detections) > 0:
            matched, unmatched_dets, unmatched_trks = self._associate(
                detections, predictions
            )
        else:
            matched = []
            unmatched_dets = list(range(len(detections)))
            unmatched_trks = list(range(len(self.trackers)))
        
        for d_idx, t_idx in matched:
            self.trackers[t_idx].update(detections[d_idx])
        
        for d_idx in unmatched_dets:
            tracker = KalmanTracker(detections[d_idx])
            tracker.id = self._next_id
            self._next_id += 1
            self.trackers.append(tracker)
        
        self.trackers = [
            t for t in self.trackers
            if t.time_since_update < self.max_age
        ]
        
        for t in self.trackers:
            t.time_since_update += 1
        
        results = []
        for t in self.trackers:
            if t.hits >= self.min_hits or self.frame_count <= self.min_hits:
                results.append((t.id, t.predict(), t.velocity, t.age))
        
        return results
    
    def _associate(self, detections: List[BoundingBox], 
                   predictions: List[BoundingBox]) -> Tuple[List, List, List]:
        """Hungarian algoritması ile eşleştirme"""
        iou_matrix = np.zeros((len(detections), len(predictions)))
        
        for d, det in enumerate(detections):
            for p, pred in enumerate(predictions):
                iou_matrix[d, p] = self._iou(det, pred)
        
        matched = []
        unmatched_dets = list(range(len(detections)))
        unmatched_trks = list(range(len(predictions)))
        
        while True:
            if iou_matrix.size == 0:
                break
            max_val = np.max(iou_matrix)
            if max_val < self.iou_threshold:
                break
            
            d, p = np.unravel_index(np.argmax(iou_matrix), iou_matrix.shape)
            matched.append((d, p))
            unmatched_dets.remove(d)
            unmatched_trks.remove(p)
            
            iou_matrix[d, :] = 0
            iou_matrix[:, p] = 0
        
        return matched, unmatched_dets, unmatched_trks
    
    @staticmethod
    def _iou(box1: BoundingBox, box2: BoundingBox) -> float:
        """Intersection over Union hesaplama"""
        x1 = max(box1.x1, box2.x1)
        y1 = max(box1.y1, box2.y1)
        x2 = min(box1.x2, box2.x2)
        y2 = min(box1.y2, box2.y2)
        
        if x2 < x1 or y2 < y1:
            return 0.0
        
        intersection = (x2 - x1) * (y2 - y1)
        union = box1.area + box2.area - intersection
        
        return intersection / max(union, 1e-6)


class ThreatAssessor:
    """Tehdit değerlendirme sistemi"""
    
    TYPE_WEIGHTS = {
        ShipClass.CARRIER: 1.0,
        ShipClass.WARSHIP_LARGE: 0.95,
        ShipClass.WARSHIP_MEDIUM: 0.85,
        ShipClass.WARSHIP_SMALL: 0.75,
        ShipClass.SUBMARINE: 0.90,
        ShipClass.AUXILIARY: 0.40,
        ShipClass.TANKER: 0.30,
        ShipClass.CONTAINER: 0.20,
        ShipClass.MERCHANT: 0.15,
        ShipClass.FISHING: 0.05,
        ShipClass.UNKNOWN: 0.50,
    }
    
    def __init__(self, 
                 own_position: Optional[Tuple[float, float]] = None,
                 protected_assets: Optional[List[Tuple[float, float]]] = None):
        """
        Args:
            own_position: Kendi konumumuz (lat, lon)
            protected_assets: Korunan varlıkların konumları
        """
        self.own_position = own_position
        self.protected_assets = protected_assets or []
    
    def assess(self, detection: Detection, 
               velocity_history: Optional[deque] = None) -> ThreatLevel:
        """
        Tehdit seviyesi değerlendirmesi
        
        Faktörler:
        1. Gemi tipi (savaş gemisi > ticari)
        2. Mesafe (yakın > uzak)
        3. Yaklaşma hızı ve yönü
        4. Davranış paterni
        
        Args:
            detection: Algılama verisi
            velocity_history: Geçmiş hız verileri
            
        Returns:
            ThreatLevel enum değeri
        """
        score = 0.0
        
        type_score = self.TYPE_WEIGHTS.get(detection.ship_class, 0.5)
        score += type_score * 0.35
        
        range_score = self._range_threat_score(detection.range_estimate)
        score += range_score * 0.30
        
        approach_score = self._approach_threat_score(
            detection.velocity, 
            detection.bearing
        )
        score += approach_score * 0.25
        
        if velocity_history:
            behavior_score = self._behavior_threat_score(velocity_history)
            score += behavior_score * 0.10
        
        if score >= 0.8:
            return ThreatLevel.CRITICAL
        elif score >= 0.6:
            return ThreatLevel.HIGH
        elif score >= 0.4:
            return ThreatLevel.MEDIUM
        elif score >= 0.2:
            return ThreatLevel.LOW
        else:
            return ThreatLevel.NONE
    
    def _range_threat_score(self, range_m: float) -> float:
        """Mesafeye göre tehdit skoru"""
        if range_m < 1000:
            return 1.0
        elif range_m < 3000:
            return 0.8
        elif range_m < 5000:
            return 0.6
        elif range_m < 10000:
            return 0.4
        else:
            return 0.2
    
    def _approach_threat_score(self, 
                               velocity: Tuple[float, float],
                               bearing: float) -> float:
        """Yaklaşma durumuna göre tehdit skoru"""
        vx, vy = velocity
        speed = np.sqrt(vx**2 + vy**2)
        
        if speed < 1.0:
            return 0.3
        
        vel_angle = np.degrees(np.arctan2(vy, vx)) % 360
        
        angle_diff = abs(bearing - vel_angle)
        if angle_diff > 180:
            angle_diff = 360 - angle_diff
        
        if angle_diff > 150:
            return 0.9
        elif angle_diff > 120:
            return 0.5
        else:
            return 0.2
    
    def _behavior_threat_score(self, velocity_history: deque) -> float:
        """Davranış paternine göre tehdit skoru"""
        if len(velocity_history) < 10:
            return 0.5
        
        speeds = [np.sqrt(v[0]**2 + v[1]**2) for v in velocity_history]
        speed_variance = np.var(speeds)
        
        if speed_variance > 100:
            return 0.8
        return 0.3


class ShipDetectionPipeline:
    """Ana gemi algılama pipeline'ı"""
    
    def __init__(self,
                 detector_model: str,
                 classifier_model: Optional[str] = None,
                 camera_params: Optional[CameraParams] = None):
        """
        Args:
            detector_model: YOLO model yolu
            classifier_model: Sınıflandırıcı model yolu (opsiyonel)
            camera_params: Kamera parametreleri
        """
        self.detector = YOLOv8Detector(detector_model)
        self.classifier = ShipClassifier(classifier_model)
        self.tracker = MultiObjectTracker()
        self.threat_assessor = ThreatAssessor()
        
        self.camera_params = camera_params or CameraParams()
        self.velocity_histories: Dict[int, deque] = {}
    
    def process(self, frame: np.ndarray, 
                own_heading: float = 0.0) -> List[Detection]:
        """
        Tam algılama pipeline'ı
        
        Args:
            frame: BGR görüntü
            own_heading: Kendi baş açımız (derece)
            
        Returns:
            Detection listesi (tehdit sıralı)
        """
        raw_detections = self.detector.detect(frame)
        
        bboxes = [
            BoundingBox(*d['bbox']) 
            for d in raw_detections
        ]
        
        tracked = self.tracker.update(bboxes)
        
        detections = []
        for track_id, bbox, velocity, age in tracked:
            roi = frame[bbox.y1:bbox.y2, bbox.x1:bbox.x2]
            ship_class, conf = self.classifier.classify(roi)
            
            bearing = self._calculate_bearing(bbox, own_heading)
            range_est = self._estimate_range(bbox, ship_class)
            
            if track_id not in self.velocity_histories:
                self.velocity_histories[track_id] = deque(maxlen=30)
            self.velocity_histories[track_id].append(velocity)
            
            detection = Detection(
                track_id=track_id,
                bbox=bbox,
                confidence=conf,
                ship_class=ship_class,
                bearing=bearing,
                range_estimate=range_est,
                velocity=velocity,
                track_age=age
            )
            
            detection.threat_level = self.threat_assessor.assess(
                detection,
                self.velocity_histories.get(track_id)
            )
            
            detections.append(detection)
        
        detections.sort(
            key=lambda d: (d.threat_level.value, d.range_estimate),
            reverse=True
        )
        
        return detections
    
    def _calculate_bearing(self, bbox: BoundingBox, own_heading: float) -> float:
        """Kerteriz hesaplama"""
        cx, _ = bbox.center
        image_center = self.camera_params.image_width / 2
        
        pixel_offset = cx - image_center
        angle_offset = pixel_offset / self.camera_params.pixels_per_degree
        
        bearing = (own_heading + angle_offset) % 360
        return bearing
    
    def _estimate_range(self, bbox: BoundingBox, ship_class: ShipClass) -> float:
        """Mesafe tahmini (görüntü boyutundan)"""
        min_size, max_size = self.classifier.get_reference_size(ship_class)
        actual_size = (min_size + max_size) / 2
        
        pixel_width = bbox.width
        
        range_m = (actual_size * self.camera_params.focal_length_mm * 
                   self.camera_params.image_width) / \
                  (pixel_width * self.camera_params.sensor_width_mm)
        
        return max(100, min(50000, range_m))


def main():
    """Test fonksiyonu"""
    pipeline = ShipDetectionPipeline(
        detector_model="yolov8n.pt",
        camera_params=CameraParams(hfov_deg=60.0)
    )
    
    test_frame = np.zeros((1080, 1920, 3), dtype=np.uint8)
    
    detections = pipeline.process(test_frame, own_heading=45.0)
    
    for det in detections:
        logger.info(
            f"Track {det.track_id}: {det.ship_class.name} "
            f"@ {det.bearing:.1f}° / {det.range_estimate:.0f}m "
            f"[{det.threat_level.name}]"
        )


if __name__ == "__main__":
    logging.basicConfig(level=logging.INFO)
    main()
