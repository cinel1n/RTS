add_executable(lab2_p1 p1.cpp)
add_executable(lab2_p2 p2.cpp)

set_target_properties(lab2_p1 PROPERTIES OUTPUT_NAME p1)
set_target_properties(lab2_p2 PROPERTIES OUTPUT_NAME p2)

target_link_libraries(lab2_p1 PRIVATE Threads::Threads)
target_link_libraries(lab2_p2 PRIVATE Threads::Threads)