cmake_minimum_required(VERSION 3.10)

project(CppSOAP)

set(CMAKE_CXX_STANDARD 17)

find_package(Crow CONFIG REQUIRED)
find_package(CURL REQUIRED)
find_package(tinyxml2 CONFIG REQUIRED)

add_executable(CppSOAP
    main.cpp
    SoapClient.cpp
)

target_link_libraries(CppSOAP PRIVATE
    Crow::Crow
    CURL::libcurl
    tinyxml2::tinyxml2

    ws2_32
    mswsock
)

target_link_libraries(CppSOAP PRIVATE ws2_32)