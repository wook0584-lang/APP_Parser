#ifndef APP_PARSER__HANDLERS__BASE_HANDLER_HPP_
#define APP_PARSER__HANDLERS__BASE_HANDLER_HPP_

#include "rclcpp/rclcpp.hpp"

namespace app_parser
{
namespace handlers
{

// 모든 handler가 상속받을 base class
class BaseHandler
{
public:
    BaseHandler(rclcpp::Node* node) : node_(node) {}
    virtual ~BaseHandler() = default;

    // 각 handler가 구현해야 하는 초기화 함수
    virtual void initialize() = 0;

protected:
    rclcpp::Node* node_;  // 노드 포인터로 publisher, subscriber, timer 생성
};

} // namespace handlers
} // namespace app_parser

#endif // APP_PARSER__HANDLERS__BASE_HANDLER_HPP_