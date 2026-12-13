
cmake_minimum_required(VERSION 3.16)
project(CinemaBooking VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_path(HTTPLIB_INCLUDE_DIR httplib.h REQUIRED)
find_library(HTTPLIB_LIBRARY NAMES cpp-httplib REQUIRED)

find_package(SQLite3 REQUIRED)
find_package(nlohmann_json REQUIRED)

add_executable(CinemaBooking
    src/main.cpp

    src/models/Movie.cpp
    src/models/Seat.cpp
    src/models/StandardSeat.cpp
    src/models/VipSeat.cpp
    src/models/Hall.cpp
    src/models/Session.cpp
    src/models/Ticket.cpp
    src/models/Booking.cpp

    src/services/Database.cpp
    src/services/BookingManager.cpp
)

target_include_directories(CinemaBooking PRIVATE
    include
    ${HTTPLIB_INCLUDE_DIR}
)

target_link_libraries(CinemaBooking PRIVATE
    ${HTTPLIB_LIBRARY}
    nlohmann_json::nlohmann_json
    SQLite::SQLite3
)

if(MSVC)
    target_compile_options(CinemaBooking PRIVATE /W4)
else()
    target_compile_options(CinemaBooking PRIVATE -Wall -Wextra -Wpedantic)
endif()
