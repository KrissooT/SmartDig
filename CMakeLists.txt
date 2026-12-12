cmake_minimum_required(VERSION 3.28)
project(SmartDig CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(SFML_BUILD_NETWORK OFF)
set(SPDLOG_USE_STD_FORMAT ON)

include(FetchContent)
FetchContent_Declare(SFML URL https://github.com/SFML/SFML/archive/refs/tags/3.1.0.tar.gz)
FetchContent_Declare(JSON URL https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz)
FetchContent_MakeAvailable(SFML JSON)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS src/*.cpp)
add_executable(SmartDig ${SOURCES})

add_custom_command(TARGET SmartDig POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/Content
    $<TARGET_FILE_DIR:SmartDig>/Content
)

target_include_directories(SmartDig PRIVATE 
    Include
    Include/Core
    Include/Rendering
    Include/Config
    Include/UI
    Include/Sensors
)
target_compile_definitions(SmartDig PRIVATE
    SMARTDIG_CONFIG_PATH="${CMAKE_SOURCE_DIR}/Content/Config/ApplicationConfig.json"
)
target_compile_features(SmartDig PRIVATE cxx_std_20)
target_compile_options(SmartDig PRIVATE
    $<$<CXX_COMPILER_ID:MSVC>:/W4>
    $<$<CXX_COMPILER_ID:GNU>:-Wall -Wextra>
    $<$<CXX_COMPILER_ID:Clang>:-Wall -Wextra>)
target_link_libraries(SmartDig PRIVATE 
	SFML::Graphics 
	SFML::Audio
    SFML::Window
    SFML::System
    nlohmann_json::nlohmann_json )

set_target_properties(SmartDig PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}")