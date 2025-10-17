#ifndef APP_PARSER__HANDLERS__ROBOT_PIXEL_POSE_HANDLER_HPP_
#define APP_PARSER__HANDLERS__ROBOT_PIXEL_POSE_HANDLER_HPP_

#include <memory>
#include <string>

#include "app_parser/handlers/base_handler.hpp"
#include "geometry_msgs/msg/pose_stamped.hpp"
#include "geometry_msgs/msg/transform_stamped.hpp"
#include "nav_msgs/msg/occupancy_grid.hpp"
#include "tf2_ros/buffer.h"
#include "tf2_ros/transform_listener.h"

namespace app_parser
{
namespace handlers
{

class RobotPixelPoseHandler : public BaseHandler
{
public:
    RobotPixelPoseHandler(rclcpp::Node* node);
    void initialize() override;

private:
    // Callbacks
    void map_callback(const nav_msgs::msg::OccupancyGrid::SharedPtr msg);
    void timer_callback();

    // TF 처리
    bool get_transform(
        const std::string& target_frame,
        const std::string& source_frame,
        geometry_msgs::msg::TransformStamped& transform);

    // 픽셀 변환
    void convert_to_pixel_coordinates(
        const geometry_msgs::msg::TransformStamped& transform,
        const nav_msgs::msg::OccupancyGrid::SharedPtr map_data,
        double& pixel_x,
        double& pixel_y);

    // Parameters
    std::string map_topic_;
    std::string output_topic_;
    std::string map_frame_;
    std::string robot_frame_;
    int publish_rate_hz_;

    // ROS components
    rclcpp::Publisher<geometry_msgs::msg::PoseStamped>::SharedPtr publisher_;
    rclcpp::Subscription<nav_msgs::msg::OccupancyGrid>::SharedPtr map_sub_;
    rclcpp::TimerBase::SharedPtr timer_;

    // TF
    std::shared_ptr<tf2_ros::Buffer> tf_buffer_;
    std::shared_ptr<tf2_ros::TransformListener> tf_listener_;

    // Data
    nav_msgs::msg::OccupancyGrid::SharedPtr map_data_;
};

} // namespace handlers
} // namespace app_parser

#endif // APP_PARSER__HANDLERS__ROBOT_PIXEL_POSE_HANDLER_HPP_