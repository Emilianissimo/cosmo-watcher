cmake_minimum_required(VERSION 3.28)
project(CosmoWatcher VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# --- Qt ---
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

if (APPLE)
set(CMAKE_PREFIX_PATH "/Users/emilerofeevskiy/Qt/6.9.0/macos" ${CMAKE_PREFIX_PATH})
endif()

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Network Concurrent)

include(FetchContent)

FetchContent_Declare(
    nlohmann_json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.11.3
)
FetchContent_MakeAvailable(nlohmann_json)

FetchContent_Declare(
        pugixml
        GIT_REPOSITORY https://github.com/zeux/pugixml.git
        GIT_TAG v1.14
)
set(CMAKE_WARN_DEPRECATED OFF)
FetchContent_MakeAvailable(pugixml)
set(CMAKE_WARN_DEPRECATED ON)

add_compile_definitions(PROJECT_ROOT="${CMAKE_SOURCE_DIR}")

file(GLOB_RECURSE APP_SOURCES CONFIGURE_DEPENDS
        src/*.cpp
)

add_executable(${PROJECT_NAME} WIN32 MACOSX_BUNDLE ${APP_SOURCES})

target_link_libraries(${PROJECT_NAME} PRIVATE
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets
        Qt6::Network
        Qt6::Concurrent
        nlohmann_json::nlohmann_json
        pugixml
)

if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /W4 /WX)
else()
    target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -Werror -pedantic)
endif()
