add_executable(p1    p1.cpp)
add_executable(p2    p2.cpp)
add_executable(p3    p3.cpp)

target_link_libraries(p3 PRIVATE Threads::Threads)