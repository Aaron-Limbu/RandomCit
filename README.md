# Random Cit

SDL3 practice 

## [Through tutorial](practice/)<br/> 
## [project 1](room/README.md) :  


you can even use CMake (i didnt make any cmake list so this might be helpful)
```cmake
cmake_minimum_required(VERSION 3.16)
project(MovingRect)

# Find SDL3
find_package(SDL3 REQUIRED)
find_package(SDL3_ttf REQUIRED)

add_executable(one test.c) // Here one is project directory 

# Link against SDL3 
target_link_libraries(one PRIVATE SDL3::SDL3 SDL3_ttf::SDL3_ttf) //SDL3::SDL3_Image  use that as well while after find_package()
```
```bash
cmake ..
cmake --build .
```