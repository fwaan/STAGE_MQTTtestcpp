cmake_minimum_required(VERSION 3.21)

project(mqtt_temperaturetest LANGUAGES CXX)

find_package(Boost 1.92 CONFIG REQUIRED)
find_package(Threads REQUIRED)

add_executable(mqtt-publisher cpp/main.cpp)
add_executable(mqtt-subscriber cpp/ricevitore.cpp)

foreach(target mqtt-publisher mqtt-subscriber)
    target_include_directories(${target} PRIVATE hpp)
    target_compile_features(${target} PRIVATE cxx_std_17)
    target_link_libraries(${target} PRIVATE Boost::headers Threads::Threads)

    if(MINGW)
        target_compile_options(${target} PRIVATE -Wa,-mbig-obj)
    endif()

    if(WIN32)
        target_link_libraries(${target} PRIVATE ws2_32)
    endif()
endforeach()
