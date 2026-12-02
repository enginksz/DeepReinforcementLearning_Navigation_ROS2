"""
Kamikaze IDA - 5 Araçlık Dağıtık Sürü
ALBATROS-S DAĞITIK MİMARİ

ÖNEMLİ: Merkezi kontrol YOK, her araç EŞİT!

Araçlar (tüm üyeler eşit, sadece kimlik):
  IDA-A (id:0)
  IDA-B (id:1)
  IDA-C (id:2)
  IDA-D (id:3)
  IDA-E (id:4)

Özellikler:
  - Konsensüs tabanlı karar verme
  - Dinamik rol atama
  - Self-healing (kayıp toleransı)
  - Mesh network iletişim

Kullanım:
  ros2 launch kamikaze_ida_bringup swarm_5_vehicles.launch.py
"""

from launch import LaunchDescription
from launch.actions import IncludeLaunchDescription, GroupAction, LogInfo
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch_ros.actions import Node
from ament_index_python.packages import get_package_share_directory
import os


def generate_launch_description():
    pkg_bringup = get_package_share_directory('kamikaze_ida_bringup')
    
    # 5 araç - HEPSİ EŞİT STATÜDE
    vehicle_ids = [0, 1, 2, 3, 4]
    vehicle_names = ['A', 'B', 'C', 'D', 'E']  # Eşit üye kimlikleri
    
    launch_actions = []
    
    # Bilgi mesajı
    launch_actions.append(
        LogInfo(msg="\n" + "="*60 + "\n" +
                "  ALBATROS-S DAĞITIK SÜRÜ SİSTEMİ\n" +
                "  Merkezi kontrol YOK - Her araç EŞİT\n" +
                "  Konsensüs tabanlı koordinasyon\n" +
                "="*60 + "\n")
    )
    
    for i, vid in enumerate(vehicle_ids):
        vehicle_launch = IncludeLaunchDescription(
            PythonLaunchDescriptionSource(
                os.path.join(pkg_bringup, 'launch', 'single_vehicle.launch.py')
            ),
            launch_arguments={
                'vehicle_id': str(vid),
            }.items()
        )
        launch_actions.append(vehicle_launch)
        
        launch_actions.append(
            LogInfo(msg=f"  IDA-{vehicle_names[i]} (id:{vid}) başlatıldı")
        )
    
    # Mesh network node (sürü geneli iletişim altyapısı)
    mesh_network = Node(
        package='kamikaze_ida_swarm',
        executable='mesh_network_node',
        name='mesh_network',
        namespace='swarm',
        output='screen'
    )
    launch_actions.append(mesh_network)
    
    return LaunchDescription(launch_actions)
