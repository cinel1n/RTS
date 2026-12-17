add_executable(lab4_p1 p1.cpp)
set_target_properties(lab4_p1 PROPERTIES OUTPUT_NAME p1)
target_link_libraries(lab4_p1 PRIVATE Threads::Threads)
