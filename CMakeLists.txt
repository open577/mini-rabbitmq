cmake_minimum_required(VERSION 3.10)

project(mini_rabbitmq LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")

find_package(Threads REQUIRED)
find_package(PkgConfig REQUIRED)
find_package(GTest REQUIRED)

pkg_check_modules(PROTOBUF REQUIRED IMPORTED_TARGET protobuf)

find_library(SQLITE3_LIBRARY NAMES sqlite3)
if(NOT SQLITE3_LIBRARY)
    message(FATAL_ERROR "SQLite3 library not found")
endif()

add_library(mq_proto STATIC
    mqcommon/mes.pb.cc
)

target_include_directories(mq_proto
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/mqcommon
        ${PROTOBUF_INCLUDE_DIRS}
)

target_link_libraries(mq_proto
    PUBLIC
        PkgConfig::PROTOBUF
        Threads::Threads
)

function(add_mq_test target_name source_file)
    add_executable(${target_name} ${source_file})

    target_include_directories(${target_name}
        PRIVATE
            ${CMAKE_CURRENT_SOURCE_DIR}
            ${CMAKE_CURRENT_SOURCE_DIR}/mqcommon
            ${CMAKE_CURRENT_SOURCE_DIR}/mqserver
            ${GTEST_INCLUDE_DIRS}
    )

    target_link_libraries(${target_name}
        PRIVATE
            mq_proto
            ${SQLITE3_LIBRARY}
            GTest::gtest
            Threads::Threads
    )
endfunction()

add_mq_test(exchange mqtest/mq_exchange.cc)
add_mq_test(queue    mqtest/mq_queue.cc)
add_mq_test(bind     mqtest/mq_bind.cc)
