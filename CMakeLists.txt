cmake_minimum_required(VERSION 3.10)
project(softBodyPhysics)

# SFML 3.0 modern C++17 zorunlu kılar
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

set(SFML_STATIC_LIBRARIES TRUE)
find_package(SFML 3.0 COMPONENTS Graphics Window System REQUIRED)

add_executable(SoftBodyApp 
    src/main.cpp 
    src/SoftBody.cpp
    src/PhysicsSolver.cpp
  )

target_include_directories(SoftBodyApp PRIVATE include)

target_link_libraries(SoftBodyApp PRIVATE SFML::Graphics SFML::Window SFML::System)
