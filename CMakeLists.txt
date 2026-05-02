cmake_minimum_required(VERSION 3.15)
project(ChatReactorLive VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)

# Find OBS
if(NOT DEFINED LIBOBS_INCLUDE_DIR)
    set(LIBOBS_INCLUDE_DIR "${CMAKE_SOURCE_DIR}/../../obs-studio/libobs" CACHE PATH "libobs include directory")
endif()

include_directories(${LIBOBS_INCLUDE_DIR} ${CMAKE_SOURCE_DIR}/src)

set(SOURCES
    src/chat-reactor-live.cpp
    src/chat-parser.cpp
    src/text-renderer.cpp
    src/platform/twitch.cpp
    src/platform/youtube.cpp
)

set(HEADERS
    src/chat-reactor-live.hpp
    src/chat-parser.hpp
    src/text-renderer.hpp
    src/platform/twitch.hpp
    src/platform/youtube.hpp
)

add_library(${PROJECT_NAME} SHARED ${SOURCES} ${HEADERS})
target_link_libraries(${PROJECT_NAME} ${LIBOBS_LIB})

if(WIN32)
    target_link_libraries(${PROJECT_NAME} Ws2_32 Winmm)
    set_target_properties(${PROJECT_NAME} PROPERTIES PREFIX "" SUFFIX ".dll")
endif()

install(TARGETS ${PROJECT_NAME} LIBRARY DESTINATION obs-plugins/64bit)
