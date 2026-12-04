# Study notes

## Day 1: Setup
Installed the compiler tools, Homebrew, CMake, VS Code and Git. Made the first GitHub repo.
Learned: compile then run are separate steps, and add / commit / push are three different things.

## Day 2: Project structure and CMake
Made the folders (src, include, tests, docs, data, tools) and a CMakeLists.txt.
Learned the build routine: cmake -S . -B build, cmake --build build, ./build/sim.
Headers in include/ describe things, source files in src/ implement them. Tried the debugger and breakpoints.

## Day 3: Vec3 class
Wrote a 3D vector with +, -, * and /, plus +=, -= and printing.
Learned operator overloading: a + b is really a function call. const and & avoid copies and accidental changes.

## Day 4: Dot, cross, length, normalized
Added dot, cross, length and normalized, and checked the answers by hand first.
Normalizing a zero vector would divide by zero and give NaN, so it returns zero instead.

## Day 5: Unit tests
Added GoogleTest with CMake FetchContent and wrote 11 tests for Vec3.
Used EXPECT_NEAR for decimals because of rounding. Broke a test on purpose to see how a failure looks.

## Day 6: Simulation loop
Built a fixed time step loop: t = step * dt, not t += dt, to avoid rounding drift.
A fixed dt makes results repeatable and independent of computer speed.