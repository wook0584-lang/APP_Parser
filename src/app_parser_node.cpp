#include "app_parser/app_parser_node.hpp"

namespace app_parser
{

AppParserNode::AppParserNode() : Node("app_parser_node")
{
    RCLCPP_INFO(this->get_logger(), "================");
    RCLCPP_INFO(this->get_logger(), "App Parser Node Starting...");
    RCLCPP_INFO(this->get_logger(), "================");

    // Handler 추가 (나중에 더 추가하면 됨)
    handlers_.push_back(
        std::make_unique<handlers::RobotPixelPoseHandler>(this));

    // 모든 handler 초기화
    for (auto& handler : handlers_) {
        handler->initialize();
    }

    RCLCPP_INFO(this->get_logger(), "================");
    RCLCPP_INFO(this->get_logger(), "All handlers initialized!");
    RCLCPP_INFO(this->get_logger(), "App Parser Node Ready!");
    RCLCPP_INFO(this->get_logger(), "================");
}

void AppParserNode::run()
{
    rclcpp::spin(shared_from_this());
}

} // namespace app_parser