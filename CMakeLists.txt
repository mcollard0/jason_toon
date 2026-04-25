cmake_minimum_required(VERSION 3.14)
project(jason_toon)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(json
  URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz
)
FetchContent_MakeAvailable(json)

add_executable(jason_toon src/main.cpp src/ToonConverter.cpp)
target_include_directories(jason_toon PRIVATE src)
target_link_libraries(jason_toon PRIVATE nlohmann_json::nlohmann_json)
