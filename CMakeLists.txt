cmake_minimum_required(VERSION 3.25)
project(monkeytyperibo)

# Use modern C++ standard
set(CMAKE_CXX_STANDARD 20)
set(BUILD_SHARED_LIBS FALSE)

# Fetch SFML from GitHub
include(FetchContent)
FetchContent_Declare(
        SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 2.5.1
        GIT_SHALLOW ON
)
FetchContent_MakeAvailable(SFML)

# Define the main executable and its source files
add_executable(monkeytyperibo
        src/main.cpp
        src/Menu.cpp
        src/Game.cpp
        src/Word.cpp
)

# Include header files if needed
target_include_directories(monkeytyperibo PRIVATE include)

# Link SFML libraries
target_link_libraries(monkeytyperibo
        sfml-graphics
        sfml-window
        sfml-system
)

# Copy assets folder after build so the app has resources
add_custom_command(TARGET monkeytyperibo POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:monkeytyperibo>/assets)

# Also copy during CMake config
file(COPY assets DESTINATION ${CMAKE_BINARY_DIR})
