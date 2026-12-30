
add_library(message message.cpp)
target_include_directories(message PUBLIC ${PROJECT_SOURCE_DIR}/include)

add_library(logSystem logSystem.cpp)
target_include_directories(logSystem PUBLIC ${PROJECT_SOURCE_DIR}/include)

add_library(cluster cluster.cpp)
target_include_directories(cluster PUBLIC ${PROJECT_SOURCE_DIR}/include)

add_library(gui gui.cpp)
target_include_directories(gui PUBLIC ${PROJECT_SOURCE_DIR}/include)

add_library(connection connection.cpp)
target_include_directories(connection PUBLIC ${PROJECT_SOURCE_DIR}/include)
target_link_libraries(connection PUBLIC gui cluster message logSystem)