#include "rclcpp/rclcpp.hpp"
#include "app_parser/app_parser_node.hpp"

int main(int argc, char** argv)
{
    rclcpp::init(argc, argv);
    
    auto node = std::make_shared<app_parser::AppParserNode>();
    node->run();
    
    rclcpp::shutdown();
    return 0;
}