cmake_minimum_required(VERSION 3.27)
project(megalab LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_INCLUDE_CURRENT_DIR ON)

set(CMAKE_AUTOUIC_SEARCH_PATHS ${PROJECT_INCLUDE_DIRS})
include_directories(${PROJECT_INCLUDE_DIRS})

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 COMPONENTS
    Core
    Gui
    Widgets
    REQUIRED)

include(FetchContent)

FetchContent_Declare(
  yaml-cpp
  GIT_REPOSITORY https://github.com/jbeder/yaml-cpp.git
)
FetchContent_MakeAvailable(yaml-cpp)

qt_standard_project_setup()

file (
    GLOB_RECURSE _source_list 
    LIST_DIRECTORIES false
    "${PROJECT_SOURCE_DIR}/*.cpp"
    "${PROJECT_SOURCE_DIR}/*.hpp"
)

qt_add_executable(megalab ${_source_list})

foreach(_source IN ITEMS ${_source_list})
    get_filename_component(_source_path "${_source}" PATH)
    file(RELATIVE_PATH _source_path_rel "${PROJECT_SOURCE_DIR}" "${_source_path}")
    string(REPLACE "/" "\\" _group_path "${_source_path_rel}")
    source_group("${_group_path}" FILES "${_source}")
endforeach()

target_include_directories(megalab 
	PUBLIC
		${CMAKE_CURRENT_SOURCE_DIR}/include
)


target_link_libraries(megalab 
    PUBLIC
        Qt::Core
        Qt::Gui
        Qt::Widgets
		yaml-cpp::yaml-cpp
)

target_precompile_headers(megalab
  PRIVATE
    pch/pch.hpp
)
