add_executable(lab3_p1 p1.cpp)
set_target_properties(lab3_p1 PROPERTIES OUTPUT_NAME p1)
target_link_libraries(lab3_p1 PRIVATE Threads::Threads)
