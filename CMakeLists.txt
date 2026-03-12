cmake_minimum_required(VERSION 3.28)
project(CosmoWatcher VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# --- Qt ---
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

if (WIN32)
    set(CMAKE_PREFIX_PATH "C:/msys64/ucrt64")
endif()
find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Network Concurrent Qml Quick)

qt_policy(SET QTP0001 NEW)
qt_policy(SET QTP0004 NEW)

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


file(GLOB_RECURSE APP_SOURCES CONFIGURE_DEPENDS
        src/main.cpp
        src/core/Engine.cpp
        src/core/caching/CacheManager.cpp
        src/core/network/NetworkManager.cpp
        src/core/network/RequestClient.cpp
        src/core/parser/Parser.cpp
        src/ui/models/ArticleModel.cpp
        src/ui/models/ObservationModel.cpp
        app.rc # icons
)

# To detach console log
#add_executable(${PROJECT_NAME} WIN32 MACOSX_BUNDLE ${APP_SOURCES})
add_executable(${PROJECT_NAME} ${APP_SOURCES})

target_link_libraries(${PROJECT_NAME} PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Network
    Qt6::Concurrent
    Qt6::Qml
    Qt6::Quick
    nlohmann_json::nlohmann_json
    pugixml
)

qt_add_qml_module(${PROJECT_NAME}
    URI CosmoWatcher
    VERSION 1.0
    QML_FILES
        src/ui/qml/main.qml
)

 qt_add_resources(${PROJECT_NAME} "images"
     PREFIX "/images"
     FILES "assets/logo.png"
 )

if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /W4 /WX)
else()
    target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -Werror -pedantic)
endif()
