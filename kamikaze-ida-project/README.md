# Kamikaze İDA - İnsansız Su Üstü Deniz Aracı (USV)

## Proje Açıklaması

Kamikaze İDA, deniz üstü hedeflere karşı kullanılmak üzere tasarlanan, düşük maliyetli, yüksek hızlı ve otonom operasyon kabiliyetine sahip tek kullanımlık (expendable) insansız su üstü aracıdır.

**Sürü mimarisi (ASELSAN ALBATROS-S):** Merkezi kontrolden bağımsız, dağıtık mesh. Tüm araçlar eşit üye; sabit komuta rolü yoktur.

## 5 Araçlık Sürü Yapısı

```
              ÖRGÜ (MESH) AĞI

         IDA-A ←────────→ IDA-B
           ↑ ╲            ╱ ↑
           │   ╲        ╱   │
           │     ╲    ╱     │
           ↓       ╲╱       ↓
         IDA-D ←──→ IDA-E ←→ IDA-C

         Tüm araçlar EŞİT üye
```

| Araç | Statü | Görev |
|------|-------|-------|
| IDA-A | Eşit üye | Dinamik rol (SCOUT / ENGAGE / RELAY / DECOY / RESERVE) |
| IDA-B | Eşit üye | Dinamik rol (SCOUT / ENGAGE / RELAY / DECOY / RESERVE) |
| IDA-C | Eşit üye | Dinamik rol (SCOUT / ENGAGE / RELAY / DECOY / RESERVE) |
| IDA-D | Eşit üye | Dinamik rol (SCOUT / ENGAGE / RELAY / DECOY / RESERVE) |
| IDA-E | Eşit üye | Dinamik rol (SCOUT / ENGAGE / RELAY / DECOY / RESERVE) |

Roller görev anında konsensüs ile atanır. Hiçbir araç kalıcı üst/alt değildir.

## Proje Yapısı

```
kamikaze-ida-project/
├── docs/
│   ├── 01-KONSEPT-TASARIMI.md
│   ├── 02-ROS2-MIMARI.md
│   └── 03-MALIYET-ANALIZI.md
├── ros2_ws/
│   └── src/
│       ├── kamikaze_ida_msgs/
│       ├── kamikaze_ida_navigation/
│       ├── kamikaze_ida_perception/
│       ├── kamikaze_ida_swarm/
│       ├── kamikaze_ida_guidance/
│       └── kamikaze_ida_bringup/
└── README.md
```

## Teknik Özellikler

| Parametre | Değer |
|-----------|-------|
| Platform | 7.2 m / ~2200 kg |
| Hız | 40+ knot |
| Operasyon | 10+ saat |
| Savaş başlığı | 200 kg |
| Sürü | 5 araç, dağıtık mesh |
| Mimari | Merkezi kontrolden bağımsız |

## ROS2

```bash
cd ros2_ws && colcon build && source install/setup.bash
ros2 launch kamikaze_ida_bringup swarm_5_vehicles.launch.py
```

## Gizlilik

Bu proje GİZLİ'dir. Uzak depoya yüklenmemelidir.
