cmake_minimum_required(VERSION 3.22)
project(Controller)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)
find_package(nlohmann_json REQUIRED)
find_package(PahoMqttCpp REQUIRED)
#set all files in the src directory
file(GLOB_RECURSE srcs  CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp
)

#append the main.cpp in srcs
list(APPEND srcs main.cpp)
add_executable(${PROJECT_NAME} ${srcs})
target_link_libraries(${PROJECT_NAME} PRIVATE nlohmann_json::nlohmann_json PahoMqttCpp::paho-mqttpp3)
target_include_directories(${PROJECT_NAME} PRIVATE 
${CMAKE_CURRENT_LIST_DIR}/include
${CMAKE_CURRENT_LIST_DIR}/src
)
target_compile_options(${PROJECT_NAME} PRIVATE -Wall -g)





add_custom_target(run 
COMMAND ./${PROJECT_NAME}
)
 
install(TARGETS ${PROJECT_NAME} DESTINATION ${CMAKE_INSTALL_BINDIR})