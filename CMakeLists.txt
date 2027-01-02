cmake_minimum_required(VERSION 3.20)
project(PointCloudTools LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(PCL_DIR "E:/PCL 1.14.1/cmake")
find_package(PCL REQUIRED COMPONENTS common io visualization)
include_directories(${PCL_INCLUDE_DIRS})
include_directories("E:/PCL 1.14.1/include/pcl-1.14")
link_directories(${PCL_LIBRARY_DIRS})
add_definitions(${PCL_DEFINITIONS})
file(GLOB io_sources CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/01_IO/readExamples/read_*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/01_IO/saveExamples/save_*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/01_IO/convertExamples/*.cpp"
)

foreach(source IN LISTS io_sources)
    get_filename_component(example "${source}" NAME_WE)
    add_executable(${example} "${source}")
    target_compile_options(${example} PRIVATE /utf-8 /bigobj)
    target_link_libraries(${example} PRIVATE ${PCL_LIBRARIES})
endforeach()
