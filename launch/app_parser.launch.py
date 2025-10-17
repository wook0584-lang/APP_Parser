from launch import LaunchDescription
from launch_ros.actions import Node
from launch.actions import DeclareLaunchArgument
from launch.substitutions import LaunchConfiguration

def generate_launch_description():
    return LaunchDescription([
        # Robot Pixel Pose Handler Arguments
        DeclareLaunchArgument(
            'robot_pixel_pose.map_topic',
            default_value='/map',
            description='Map topic name'
        ),
        DeclareLaunchArgument(
            'robot_pixel_pose.output_topic',
            default_value='/robot_pixel_pose',
            description='Output pixel pose topic name'
        ),
        DeclareLaunchArgument(
            'robot_pixel_pose.map_frame',
            default_value='map',
            description='Map frame id'
        ),
        DeclareLaunchArgument(
            'robot_pixel_pose.robot_frame',
            default_value='base_footprint',
            description='Robot frame id'
        ),
        DeclareLaunchArgument(
            'robot_pixel_pose.publish_rate_hz',
            default_value='10',
            description='Publish rate in Hz'
        ),
        
        # Node
        Node(
            package='app_parser',
            executable='app_parser_node',
            name='app_parser_node',
            output='screen',
            parameters=[{
                'robot_pixel_pose.map_topic': LaunchConfiguration('robot_pixel_pose.map_topic'),
                'robot_pixel_pose.output_topic': LaunchConfiguration('robot_pixel_pose.output_topic'),
                'robot_pixel_pose.map_frame': LaunchConfiguration('robot_pixel_pose.map_frame'),
                'robot_pixel_pose.robot_frame': LaunchConfiguration('robot_pixel_pose.robot_frame'),
                'robot_pixel_pose.publish_rate_hz': LaunchConfiguration('robot_pixel_pose.publish_rate_hz'),
            }]
        ),
    ])