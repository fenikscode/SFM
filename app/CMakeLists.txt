add_executable(Maestro server.cpp)
add_executable(Node client.cpp)

target_link_libraries(Maestro PRIVATE connection)
target_link_libraries(Node PRIVATE connection)