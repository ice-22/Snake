cmake_minimum_required(VERSION 3.24)

# Enable Hot Reload for MSVC
if (POLICY CMP0141)
    cmake_policy(SET CMP0141 NEW)
    set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project(Snake)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Download raylib
include(FetchContent)

FetchContent_Declare(
    raylib
    URL https://github.com/raysan5/raylib/archive/refs/tags/6.0.tar.gz
    DOWNLOAD_EXTRACT_TIMESTAMP OFF
)

set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(raylib)

# Create executable
add_executable(Snake "main.cpp"  "Config.h" "LinkedList.h" "LinkedList.cpp" "Food.h" "Game.h" "HighScore.h" "HighScore.cpp" "Game.cpp" "Renderer.h" "Renderer.cpp" "Menu.h" "Menu.cpp")

# Link raylib
target_link_libraries(Snake PRIVATE raylib)

# macOS compatibility
if(APPLE)
    target_link_libraries(Snake PRIVATE
        "-framework IOKit"
        "-framework Cocoa"
        "-framework OpenGL"
    )
endif()