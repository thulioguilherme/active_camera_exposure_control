cmake_minimum_required(VERSION 3.8)
project(auto_exposure_control)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)

find_package(OpenCV REQUIRED HINTS /usr/local/lib)

set(DEPENDENCIES
  rclcpp
  ament_index_cpp
  photometric_camera
  glog
  Eigen3
  )

foreach(DEP IN LISTS DEPENDENCIES)
  find_package(${DEP} REQUIRED)
endforeach()

# =====================================================================
# Libraries
# =====================================================================

add_library(${PROJECT_NAME} SHARED
  src/auto_exposure_percentile.cpp
  src/auto_exposure_sweep.cpp
  src/auto_exposure_shim.cpp
  src/auto_exposure_intensity.cpp
  src/auto_exp_utils.cpp
  src/auto_camera_settings.cpp
  src/auto_camera_settings_factory.cpp
  src/frame.cpp
  )
target_include_directories(${PROJECT_NAME} PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
  )
target_link_libraries(${PROJECT_NAME}
  glog::glog
  ${OpenCV_LIBRARIES}
  Eigen3::Eigen
  )
ament_target_dependencies(${PROJECT_NAME}
  ${DEPENDENCIES}
  )
target_compile_definitions(${PROJECT_NAME} PRIVATE
  GLOG_USE_GLOG_EXPORT
  )

# =====================================================================
# Install
# =====================================================================

install(TARGETS ${PROJECT_NAME}
  EXPORT export_${PROJECT_NAME}
  ARCHIVE DESTINATION lib
  LIBRARY DESTINATION lib
  RUNTIME DESTINATION bin
  )

install(DIRECTORY include/
  DESTINATION include
  )

ament_export_targets(export_${PROJECT_NAME} HAS_LIBRARY_TARGET)
ament_export_include_directories(include)
ament_export_dependencies(${DEPENDENCIES})

ament_package()
