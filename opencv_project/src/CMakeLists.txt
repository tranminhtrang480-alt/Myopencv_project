add_executable(opencv_project main.cpp)

target_include_directories(
    opencv_project  PUBLIC
    ${OpenCV_INCLUDE_DIRS}
)

target_link_libraries(
    opencv_project 
    ${OpenCV_LIBS}
)
