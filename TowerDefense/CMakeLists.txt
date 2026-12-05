cmake_minimum_required(VERSION 3.10)
project(TowerDefense)

set(CMAKE_CXX_STANDARD 11)

find_package(OpenGL REQUIRED)
find_package(GLEW REQUIRED)

add_executable(tower_defense
    main.cpp
    Entities.cpp
    Textures.cpp
    Map.cpp
)

target_link_libraries(tower_defense
    ${OPENGL_LIBRARIES}
    GLEW::GLEW
    glfw
)
