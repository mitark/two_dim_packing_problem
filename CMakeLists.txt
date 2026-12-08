cmake_minimum_required(VERSION 3.23)
project(PackingProblem)
add_executable(run_sim.exe)
target_sources(run_sim.exe
  PRIVATE
    main.cpp
)

add_library(ProjectLibrary)
target_sources(ProjectLibrary
  PRIVATE
    src/Rectangles.cpp
  
  PUBLIC
    FILE_SET HEADERS
    BASE_DIRS
      include
    FILES
      include/Rectangles.hh
  )

target_link_libraries(run_sim.exe
  PRIVATE
    ProjectLibrary
)