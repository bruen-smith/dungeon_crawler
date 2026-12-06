cmake_minimum_required(VERSION 3.28)
project(dungeon_crawler LANGUAGES CXX)

# C++ Standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(libtcod CONFIG REQUIRED)

# Create executable
add_executable(dungeon_crawler

    # Entry point
    src/main.cpp

    # Core
    src/core/Actor.cpp
    src/core/Map.cpp
    src/core/Engine.cpp
)

# Header directories
target_include_directories(dungeon_crawler PRIVATE ${PROJECT_SOURCE_DIR}/include)

# libraries
target_link_libraries(dungeon_crawler PRIVATE libtcod::libtcod)
