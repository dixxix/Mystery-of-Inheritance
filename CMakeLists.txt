cmake_minimum_required(VERSION 3.21)
include(windows/AutoMSVC.cmake)
project(Inheritance VERSION 2.5 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
if(MSVC)
    add_compile_options(/utf-8 /EHsc)
endif()

add_library(QuestCore src/Game.cpp src/Exploration.cpp src/Character.cpp src/Inventory.cpp src/Item.cpp
    src/Location.cpp src/MagicItem.cpp src/NPC.cpp src/Player.cpp src/Session.cpp)
target_include_directories(QuestCore PUBLIC src)
file(GLOB ART CONFIGURE_DEPENDS assets/*.jpg assets/*.png)
file(GLOB VOICES CONFIGURE_DEPENDS voices/*.wav)
file(GLOB UI CONFIGURE_DEPENDS interface/*.html interface/*.css interface/*.js interface/*.svg interface/*.ttf interface/*.txt)

if(WIN32)
    if(NOT MSVC OR NOT CMAKE_SIZEOF_VOID_P EQUAL 8 OR CMAKE_SYSTEM_PROCESSOR MATCHES "ARM64|aarch64")
        message(FATAL_ERROR "Select a Windows x64 MSVC toolchain for the game.")
    endif()
    include(windows/WebView2.cmake)
    add_executable(Inheritance WIN32 windows/main.cpp)
    target_include_directories(Inheritance PRIVATE "${SDK}/include")
    target_link_libraries(Inheritance PRIVATE QuestCore "${SDK}/x64/WebView2Loader.dll.lib" ole32 shell32 user32 uuid)
    set_target_properties(Inheritance PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/game/$<CONFIG>")
    set(DEST "${CMAKE_CURRENT_BINARY_DIR}/game/$<CONFIG>")
    add_custom_target(QuestResources
        COMMAND ${CMAKE_COMMAND} -E make_directory "${DEST}/voices"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different ${VOICES} "${DEST}/voices"
        COMMAND ${CMAKE_COMMAND} -E make_directory "${DEST}/assets" "${DEST}/interface"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different ${ART} "${DEST}/assets"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different ${UI} "${DEST}/interface"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different "${SDK}/x64/WebView2Loader.dll" "${DEST}"
        VERBATIM)
    add_dependencies(Inheritance QuestResources)
    set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT Inheritance)
endif()

include(CTest)
if(BUILD_TESTING)
    add_executable(QuestTests tests/game_test.cpp)
    target_link_libraries(QuestTests PRIVATE QuestCore)
    add_test(NAME story COMMAND QuestTests)
endif()


