add_executable(day2)

target_sources(day2
    PRIVATE
        day2.cpp
)

configure_file(${CMAKE_CURRENT_SOURCE_DIR}/input.txt
               ${CMAKE_CURRENT_BINARY_DIR}/input.txt
               COPYONLY)

configure_file(${CMAKE_CURRENT_SOURCE_DIR}/test.txt
               ${CMAKE_CURRENT_BINARY_DIR}/test.txt
               COPYONLY)
