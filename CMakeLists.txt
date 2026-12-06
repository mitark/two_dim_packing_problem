cmake_minimum_required(VERSION 3.23)
project(PackingProblem)
add_executable(run_sim.exe)
target_sources(run_sim.exe
  PRIVATE
    main.cpp
)