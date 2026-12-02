"""
Kamikaze IDA - Tek Araç Launch Dosyası
ALBATROS-S DAĞITIK MİMARİ - Merkezi kontrol YOK

Her araç EŞİT - tüm üyeler eşit!

Kullanım:
  ros2 launch kamikaze_ida_bringup single_vehicle.launch.py vehicle_id:=0
"""

from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node


def generate_launch_description():
    # Launch argümanları
    vehicle_id_arg = DeclareLaunchArgument(
        'vehicle_id',
        default_value='0',
        description='Araç ID (eşit statüde, tüm üyeler eşit)'
    )
    
    vehicle_id = LaunchConfiguration('vehicle_id')
    
    # Node'lar - HER ARAÇ AYNI NODE'LARI ÇALIŞTIRIR
    navigation_node = Node(
        package='kamikaze_ida_navigation',
        executable='navigation_node',
        name='navigation',
        namespace=['ida_', vehicle_id],
        parameters=[{
            'vehicle_id': vehicle_id,
        }],
        output='screen'
    )
    
    perception_node = Node(
        package='kamikaze_ida_perception',
        executable='perception_node',
        name='perception',
        namespace=['ida_', vehicle_id],
        parameters=[{
            'vehicle_id': vehicle_id,
        }],
        output='screen'
    )
    
    target_tracker_node = Node(
        package='kamikaze_ida_perception',
        executable='target_tracker_node',
        name='target_tracker',
        namespace=['ida_', vehicle_id],
        parameters=[{
            'vehicle_id': vehicle_id,
        }],
        output='screen'
    )
    
    guidance_node = Node(
        package='kamikaze_ida_guidance',
        executable='guidance_node',
        name='guidance',
        namespace=['ida_', vehicle_id],
        parameters=[{
            'vehicle_id': vehicle_id,
            'nav_constant': 4.0,
            'terminal_range': 500.0,
            'impact_range': 50.0,
        }],
        output='screen'
    )
    
    # DAĞITIK Sürü Koordinatör - Her araçta çalışır, hepsi eşit
    swarm_node = Node(
        package='kamikaze_ida_swarm',
        executable='swarm_coordinator_node',
        name='distributed_swarm_coordinator',
        namespace=['ida_', vehicle_id],
        parameters=[{
            'vehicle_id': vehicle_id,
            'swarm_size': 5,
            'formation_spacing': 150.0,
            'consensus_threshold': 0.6,  # %60 çoğunluk
        }],
        output='screen'
    )
    
    return LaunchDescription([
        vehicle_id_arg,
        navigation_node,
        perception_node,
        target_tracker_node,
        guidance_node,
        swarm_node,
    ])
