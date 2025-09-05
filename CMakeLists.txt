cmake_minimum_required(VERSION 3.15)
project(FileSharingSystem)

set(CMAKE_CXX_STANDARD 17)

find_package(Poco REQUIRED COMPONENTS Foundation Util Net)

add_executable(file_server src/main.cpp)

target_link_libraries(file_server PRIVATE Poco::Net Poco::Util Poco::Foundation)
