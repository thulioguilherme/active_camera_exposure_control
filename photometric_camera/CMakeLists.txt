cmake_minimum_required(VERSION 3.8)
project(photometric_camera)

add_definitions(-DUSE_DOUBLE)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)

find_package(OpenCV REQUIRED HINTS /usr/local/lib)

set(DEPENDENCIES
  ament_index_cpp
  cv_bridge
  image_transport
  glog
  )

foreach(DEP IN LISTS DEPENDENCIES)
  find_package(${DEP} REQUIRED)
endforeach()

# =====================================================================
# Libraries
# =====================================================================

add_library(${PROJECT_NAME} SHARED
  src/photometric_model.cpp
  src/photometric_dataset.cpp
  )
target_include_directories(${PROJECT_NAME} PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
  )
target_link_libraries(${PROJECT_NAME}
  glog::glog
  ${OpenCV_LIBRARIES}
  )
ament_target_dependencies(${PROJECT_NAME}
  ${DEPENDENCIES}
  )

# =====================================================================
# Executables
# =====================================================================

add_executable(test_photometric_model tests/test_photometric_model.cpp)
target_link_libraries(test_photometric_model
  ${PROJECT_NAME}
  ${OpenCV_LIBRARIES}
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

install(TARGETS test_photometric_model
  DESTINATION lib/${PROJECT_NAME}
  )

install(DIRECTORY include/
  DESTINATION include
  )

ament_export_targets(export_${PROJECT_NAME} HAS_LIBRARY_TARGET)

ament_export_include_directories(include)
ament_export_dependencies(${DEPENDENCIES})
ament_package()
