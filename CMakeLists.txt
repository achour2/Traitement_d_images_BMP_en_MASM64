cmake_minimum_required(VERSION 3.16)

project(TraitementBMP LANGUAGES CXX)

add_executable(TraitementBMP main.cpp bmp.cpp)
target_compile_features(TraitementBMP PRIVATE cxx_std_17)

if(WIN32)
    target_link_libraries(TraitementBMP PRIVATE shell32)
endif()
