#include "app_parser/handlers/robot_pixel_pose_handler.hpp"
#include "tf2/exceptions.h"

using namespace std::chrono_literals;

namespace app_parser
{
namespace handlers
{

RobotPixelPoseHandler::RobotPixelPoseHandler(rclcpp::Node* node)
    : BaseHandler(node)
{
}

void RobotPixelPoseHandler::initialize()
{
    // Parameters (각 handler마다 독립적인 namespace 사용 가능)
    node_->declare_parameter("robot_pixel_pose.map_topic", "/map");
    node_->declare_parameter("robot_pixel_pose.output_topic", "/robot_pixel_pose");
    node_->declare_parameter("robot_pixel_pose.map_frame", "map");
    node_->declare_parameter("robot_pixel_pose.robot_frame", "base_footprint");
    node_->declare_parameter("robot_pixel_pose.publish_rate_hz", 10);

    map_topic_ = node_->get_parameter("robot_pixel_pose.map_topic").as_string();
    output_topic_ = node_->get_parameter("robot_pixel_pose.output_topic").as_string();
    map_frame_ = node_->get_parameter("robot_pixel_pose.map_frame").as_string();
    robot_frame_ = node_->get_parameter("robot_pixel_pose.robot_frame").as_string();
    publish_rate_hz_ = node_->get_parameter("robot_pixel_pose.publish_rate_hz").as_int();

    RCLCPP_INFO(node_->get_logger(), "=== Robot Pixel Pose Handler ===");
    RCLCPP_INFO(node_->get_logger(), "Map topic: %s", map_topic_.c_str());
    RCLCPP_INFO(node_->get_logger(), "Output topic: %s", output_topic_.c_str());
    RCLCPP_INFO(node_->get_logger(), "Map frame: %s", map_frame_.c_str());
    RCLCPP_INFO(node_->get_logger(), "Robot frame: %s", robot_frame_.c_str());
    RCLCPP_INFO(node_->get_logger(), "Publish rate: %d Hz", publish_rate_hz_);
    RCLCPP_INFO(node_->get_logger(), "================================");

    // QoS
    rclcpp::QoS qos_profile(rclcpp::KeepLast(10));
    qos_profile.reliable();

    rclcpp::QoS map_qos(rclcpp::KeepLast(1));
    map_qos.reliable();
    map_qos.transient_local();

    // Subscriber
    map_sub_ = node_->create_subscription<nav_msgs::msg::OccupancyGrid>(
        map_topic_,
        map_qos,
        std::bind(&RobotPixelPoseHandler::map_callback, this, std::placeholders::_1));

    // Publisher
    publisher_ = node_->create_publisher<geometry_msgs::msg::PoseStamped>(
        output_topic_,
        qos_profile);

    // TF
    tf_buffer_ = std::make_shared<tf2_ros::Buffer>(node_->get_clock());
    tf_listener_ = std::make_shared<tf2_ros::TransformListener>(*tf_buffer_);

    // Timer
    auto timer_period = std::chrono::milliseconds(1000 / publish_rate_hz_);
    timer_ = node_->create_wall_timer(
        timer_period,
        std::bind(&RobotPixelPoseHandler::timer_callback, this));

    // Data
    map_data_ = nullptr;

    RCLCPP_INFO(node_->get_logger(), "Robot Pixel Pose Handler initialized!");
}

void RobotPixelPoseHandler::map_callback(const nav_msgs::msg::OccupancyGrid::SharedPtr msg)
{
    map_data_ = msg;
    RCLCPP_DEBUG(node_->get_logger(), 
        "Map received - resolution: %.3f, size: %dx%d", 
        msg->info.resolution, 
        msg->info.width, 
        msg->info.height);
}

void RobotPixelPoseHandler::timer_callback()
{
    // Map 데이터 없으면 리턴
    if (!map_data_) {
        return;
    }

    // TF 가져오기
    geometry_msgs::msg::TransformStamped transform;
    if (!get_transform(map_frame_, robot_frame_, transform)) {
        return;
    }

    // 픽셀 좌표 변환
    double pixel_x, pixel_y;
    convert_to_pixel_coordinates(transform, map_data_, pixel_x, pixel_y);

    // PoseStamped 메시지 생성 및 발행
    auto pose_msg = geometry_msgs::msg::PoseStamped();
    pose_msg.header.stamp = transform.header.stamp;
    pose_msg.header.frame_id = map_frame_;
    
    pose_msg.pose.position.x = pixel_x;
    pose_msg.pose.position.y = pixel_y;
    pose_msg.pose.position.z = 0.0;
    
    pose_msg.pose.orientation = transform.transform.rotation;

    publisher_->publish(pose_msg);

    RCLCPP_DEBUG(node_->get_logger(), 
        "Published robot pixel pose: (%.2f, %.2f)", pixel_x, pixel_y);
}

bool RobotPixelPoseHandler::get_transform(
    const std::string& target_frame,
    const std::string& source_frame,
    geometry_msgs::msg::TransformStamped& transform)
{
    try {
        transform = tf_buffer_->lookupTransform(
            target_frame,
            source_frame,
            tf2::TimePointZero
        );
        return true;
    } catch (const tf2::TransformException& ex) {
        RCLCPP_DEBUG(node_->get_logger(), 
            "Could not get transform from %s to %s: %s",
            source_frame.c_str(), target_frame.c_str(), ex.what());
        return false;
    }
}

void RobotPixelPoseHandler::convert_to_pixel_coordinates(
    const geometry_msgs::msg::TransformStamped& transform,
    const nav_msgs::msg::OccupancyGrid::SharedPtr map_data,
    double& pixel_x,
    double& pixel_y)
{
    // 실제 좌표 (미터)
    double x_meter = transform.transform.translation.x;
    double y_meter = transform.transform.translation.y;
    
    // Map의 origin과 resolution
    double origin_x = map_data->info.origin.position.x;
    double origin_y = map_data->info.origin.position.y;
    double resolution = map_data->info.resolution;
    
    // 픽셀 좌표 계산
    pixel_x = (x_meter - origin_x) / resolution;
    pixel_y = (y_meter - origin_y) / resolution;
}

} // namespace handlers
} // namespace app_parser