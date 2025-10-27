cmake_minimum_required(VERSION 3.23)

project(engine VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(VCPKG_APPLOCAL_DEPS OFF)

# Create executable
add_executable(engine source/main.cpp source/core/sprite.cpp source/core/physics.cpp source/core/window.cpp source/core/VAO.cpp source/core/VBO.cpp source/core/EBO.cpp source/core/Texture.cpp source/core/ShaderClass.cpp source/core/Camera.cpp source/core/Skybox.cpp source/core/GUI.cpp source/core/playerClass.cpp source/glad.c imgui/imgui_impl_glfw.cpp imgui/imgui_impl_opengl3.cpp imgui/imgui.h imgui/imgui.cpp imgui/imgui_draw.cpp imgui/imgui_tables.cpp imgui/imgui_widgets.cpp)

# Use vcpkg-managed packages
find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)
find_package(glm REQUIRED)
find_package(assimp REQUIRED)
find_package(bullet CONFIG REQUIRED)

# Link everything properly
target_link_libraries(engine glfw OpenGL::GL assimp::assimp BulletDynamics BulletCollision)
target_include_directories(engine PRIVATE source/core imgui externals)
