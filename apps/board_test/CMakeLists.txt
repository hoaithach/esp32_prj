cmake_minimum_required(VERSION 3.16)

# Dùng chung các component của esp32_prj (bsp, os, drivers, services, net).
set(EXTRA_COMPONENT_DIRS ${CMAKE_CURRENT_LIST_DIR}/../../components)

# Chỉ build những component thực sự được dùng -> firmware gọn, build nhanh.
set(COMPONENTS main)

include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(board_test)
