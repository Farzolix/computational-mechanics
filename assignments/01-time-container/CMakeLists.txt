add_executable(
    time_container
    tests/main.cpp
    src/Time.cpp
)

target_include_directories(
    time_container
    PRIVATE
    include
    /Users/farzolix/include
)

target_link_libraries(
    time_container
    PRIVATE
    /Users/farzolix/lib/libsofa_c.a
)