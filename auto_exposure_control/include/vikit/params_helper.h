#pragma once

#include <string>
#include <rclcpp/rclcpp.hpp>

namespace vk
{

inline bool hasParam(rclcpp::Node::SharedPtr& node, const std::string& name) {
  return node->has_parameter(name);
}

template<typename T>
T getParam(
    const rclcpp::Node::SharedPtr& node,
    const std::string& name,
    const T& default_value)
{
    T value;

    if (!node->has_parameter(name)) {
        node->declare_parameter<T>(name, default_value);
    }

    if (node->get_parameter(name, value))
    {
        RCLCPP_INFO_STREAM(
            node->get_logger(),
            "Found parameter: " << name
            << ", value: " << value);

        return value;
    }

    RCLCPP_WARN_STREAM(
        node->get_logger(),
        "Cannot find value for parameter: "
        << name
        << ", assigning default: "
        << default_value);

    return default_value;
}

template<typename T>
T getParam(
    const rclcpp::Node::SharedPtr& node,
    const std::string& name)
{
    T value;

    if (node->get_parameter(name, value))
    {
        RCLCPP_INFO_STREAM(
            node->get_logger(),
            "Found parameter: " << name
            << ", value: " << value);

        return value;
    }

    RCLCPP_ERROR_STREAM(
        node->get_logger(),
        "Cannot find value for parameter: "
        << name);

    return T();
}

template<typename T>
T param(
    const rclcpp::Node::SharedPtr& node,
    const std::string& name,
    const T& default_value)
{
    return getParam<T>(node, name, default_value);
}

} // namespace vk
