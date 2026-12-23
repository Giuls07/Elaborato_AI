add_executable(NetworkTests testProva.cpp)
target_link_libraries(NetworkTests PRIVATE network_core)
add_test(NAME NetworkTests COMMAND NetworkTests)