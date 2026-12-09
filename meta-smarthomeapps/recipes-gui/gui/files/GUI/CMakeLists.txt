cmake_minimum_required(VERSION 3.22)
project(GUI)
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)
find_package(nlohmann_json REQUIRED)
find_package(Qt6 REQUIRED COMPONENTS
    Core
    Widgets
)

file(GLOB_RECURSE srcs CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/*.tpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/*.hpp
)

list(APPEND srcs main.cpp)

add_executable(${PROJECT_NAME} ${srcs})


target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include
${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(${PROJECT_NAME} PRIVATE nlohmann_json::nlohmann_json
Qt6::Core 
Qt6::Widgets)



target_compile_options(${PROJECT_NAME} PRIVATE -Wall -g)

add_custom_target(run 
COMMAND ./${PROJECT_NAME}
)
 
install(TARGETS ${PROJECT_NAME} DESTINATION ${CMAKE_INSTALL_BINDIR})