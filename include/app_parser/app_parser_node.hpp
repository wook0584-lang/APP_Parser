#ifndef APP_PARSER__APP_PARSER_NODE_HPP_
#define APP_PARSER__APP_PARSER_NODE_HPP_

#include <memory>
#include <vector>

#include "rclcpp/rclcpp.hpp"
#include "app_parser/handlers/base_handler.hpp"
#include "app_parser/handlers/robot_pixel_pose_handler.hpp"

namespace app_parser
{

class AppParserNode : public rclcpp::Node
{
public:
    AppParserNode();
    void run();

private:
    // Handlers
    std::vector<std::unique_ptr<handlers::BaseHandler>> handlers_;
};

} // namespace app_parser

#endif // APP_PARSER__APP_PARSER_NODE_HPP_