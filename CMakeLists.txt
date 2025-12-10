cmake_minimum_required(VERSION 3.14)
project(lab7 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra")

find_package(GTest QUIET)


set(COMMON_SOURCES
    src/npc.cpp
    src/squirrel.cpp
    src/werewolf.cpp
    src/druid.cpp
    src/factory.cpp
    src/game.cpp
    src/observer.cpp
    src/visitor.cpp
)

include_directories(include)


add_executable(${PROJECT_NAME}
    ${COMMON_SOURCES}
    main.cpp
)

