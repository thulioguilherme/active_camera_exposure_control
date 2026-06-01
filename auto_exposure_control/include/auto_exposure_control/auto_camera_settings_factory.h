#pragma once

#include <memory>

#include <rclcpp/rclcpp.hpp>
#include <ament_index_cpp/get_package_share_directory.hpp>

#include <glog/logging.h>

#include <photometric_camera/photometric_model.h>

#include "auto_exposure_control/auto_camera_settings.h"
#include "vikit/params_helper.h"

namespace auto_exposure
{
  class AutoCameraSettings;
  std::shared_ptr<AutoCameraSettings> makeAutoCameraSettings(
    const rclcpp::Node& node);
}
