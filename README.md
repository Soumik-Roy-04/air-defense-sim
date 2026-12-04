# Synthetic Air Defense Command Simulator

An educational C++ simulation platform that generates synthetic events,
processes simulated sensor observations, and displays all activity in an
interactive 3D command environment.

**SIMULATION: synthetic data only.** Built for learning physics, filtering
and software architecture.

## Planned features

- Synthetic threat generator (JSON input, later random with a seed)
- Physics: gravity and air drag
- Noisy radar, Kalman-filter tracker, interceptor guidance
- Command and control: threat ranking, reaction time, misses
- 3D command screen (raylib and Dear ImGui), event log, replay, Monte Carlo

## Tech stack

C++17, CMake, GoogleTest, nlohmann/json, later Eigen, raylib, Dear ImGui

## Build

```bash
cmake -S . -B build
cmake --build build
./build/sim
```

## Status

- Week 1: setup, Vec3, tests, simulation loop
- Week 2: threat physics, JSON input, logging