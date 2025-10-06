cmake_minimum_required(VERSION 3.10)
project(lambda_2)

set(CURSES_NEED_NCURSES TRUE)

set(CMAKE_PREFIX_PATH "/usr/local/opt/ncurses")
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(Curses REQUIRED)

add_executable(my_app Core/Src/main.cpp)

target_link_libraries(my_app PRIVATE ${CURSES_LIBRARIES})

# Locate the config file (optional: allow override via command line)
if(NOT PROJECT_CONFIG_FILE)
  set(PROJECT_CONFIG_FILE "${CMAKE_SOURCE_DIR}/ProjectConfig.cmake")
endif()
