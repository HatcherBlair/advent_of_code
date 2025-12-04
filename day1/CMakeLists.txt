add_executable(day1)

target_sources(day1
    PRIVATE
        day1.cpp
)

configure_file(${CMAKE_CURRENT_SOURCE_DIR}/input.txt
               ${CMAKE_CURRENT_BINARY_DIR}/input.txt
               COPYONLY)
