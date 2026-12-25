# Double Slit Experiment

![Language](https://img.shields.io/badge/Language-C-00599C)
![Graphics](https://img.shields.io/badge/Graphics-raylib-blue)
![GPU](https://img.shields.io/badge/GPU-Apple%20Metal-black)
![Assignment](https://img.shields.io/badge/Assignment-0-purple)

An interactive C application that simulates the interference of light in the double-slit experiment, with a CPU implementation, a GPU implementation using Apple Metal, and a graphical interface built with raylib.

**Author:** Cristiana Onu  
**Course:** Problem Solving Methods — Assignment 0  
**University:** Babeș-Bolyai University, Faculty of Mathematics and Computer Science

## Table of Contents

- [Overview](#overview)
- [Features](#features)
- [Project Structure](#project-structure)
- [Installation and Running](#installation-and-running)
- [User Guide](#user-guide)
- [Mathematical Model](#mathematical-model)
- [Testing](#testing)
- [CPU vs GPU Benchmark](#cpu-vs-gpu-benchmark)
- [Development Stages](#development-stages)

## Overview

The double-slit experiment demonstrates the wave nature of light. When light passes through two narrow slits, the waves overlap and create a pattern of bright and dark fringes on a detection screen.

The application visualizes this phenomenon in two dimensions and allows the user to change the physical parameters of the experiment in real time. It also provides separate CPU and GPU implementations of the intensity calculation for comparison.

## Features

- Mathematical library for complex numbers, 2D vectors, matrices and waves.
- CPU simulation of the interference pattern on a detection screen.
- GPU implementation using an Apple Metal compute shader.
- Animated wavefronts and a graphical representation of the experiment.
- Interactive sliders for wavelength, slit separation and screen distance.
- Pause and resume controls for the wave animation.
- CPU/GPU numerical comparison and performance benchmark.
- Unit tests, invalid-input checks and simulated memory allocation failures.

## Project Structure

```text
Double_Slit_Experiment/
├── math/
│   ├── complex.c / complex.h
│   ├── vector.c / vector.h
│   ├── matrix.c / matrix.h
│   └── wave.c / wave.h
├── services/
│   └── simulation.c / simulation.h
├── gpu/
│   ├── interference.metal
│   └── metal_simulation.m / metal_simulation.h
├── graphics/
│   └── renderer.c / renderer.h
├── ui/
│   └── controls.c / controls.h
├── tests/
│   ├── test_complex.c
│   ├── test_vector.c
│   ├── test_matrix.c
│   ├── test_wave.c
│   ├── test_simulation.c
│   ├── test_allocation.c
│   ├── test_metal.c
│   ├── test_raylib.c
│   └── benchmark.c
├── graphics_main.c
└── main.c
```

| Module | Responsibility |
| --- | --- |
| `math/` | Mathematical operations and wave interference calculations |
| `services/` | Simulation parameters, intensity grid and validation |
| `gpu/` | Metal shader and GPU execution |
| `graphics/` | Rendering the light source, slits, waves and screen |
| `ui/` | Interactive controls |
| `tests/` | Test suites and performance measurements |

## Installation and Running

### Requirements

- C compiler (Clang or a compatible C11 compiler)
- raylib and pkg-config for the graphical interface
- macOS with Metal support for GPU tests and benchmarks
- Xcode Command Line Tools on macOS

Install the dependencies on macOS with Homebrew:

```bash
brew install raylib pkg-config
```

### Clone the repository

```bash
git clone https://github.com/onucristiana/Double_Slit_Experiment.git
cd Double_Slit_Experiment
```

### Build the graphical application

Run the following command from the project root:

```bash
clang -std=c11 -O3 -Wall -Wextra \
  graphics_main.c graphics/renderer.c ui/controls.c \
  services/simulation.c math/*.c \
  -o double_slit $(pkg-config --cflags --libs raylib) -lm

./double_slit
```

The interactive application uses the CPU simulation. The Metal implementation is available separately through the GPU test and benchmark programs.

## User Guide

The window shows the light source on the left, the double slit, animated wavefronts, the detection screen and a control panel on the right.

| Control | Range / Action | Default |
| --- | --- | --- |
| Wavelength | 380–750 nm | 500 nm |
| Slit distance | 0.1–0.5 mm | 0.2 mm |
| Screen distance | 0.5–2.5 m | 1.0 m |
| Pause / Resume | Stops or restarts wave animation | Running |

Drag the sliders with the mouse to update the interference pattern. Increasing the wavelength or screen distance generally increases the spacing between fringes, while increasing the slit separation decreases it.

<!-- To add a real screenshot, save it as docs/simulation.png and uncomment the next line.
![Double slit simulation](docs/simulation.png)
-->

## Mathematical Model

Each slit is represented as a coherent point source in a two-dimensional cross-section. The phase of a wave depends on its distance from the source and its wavelength.

- Wave number: `k = 2π / λ`
- Complex wave amplitude: `ψ = A exp(iφ)`
- Resulting wave: `ψ = ψ₁ + ψ₂`
- Intensity: `I = |ψ₁ + ψ₂|²`

The CPU implementation calculates the intensity at each transverse position on the detector and fills the corresponding row of the intensity grid. The model assumes idealized slits and a uniform intensity in the other screen direction. The animated wavefronts are a visual representation of the experiment.

## Testing

The main test suite includes complex arithmetic, vectors, matrices, wave calculations, simulation validation, invalid dimensions, non-finite values and allocation failures.

Build and run it without raylib or Metal:

```bash
clang -std=c11 -Wall -Wextra \
  -DSIMULATION_TEST_ALLOCATORS \
  -DSIMULATION_MALLOC=test_malloc \
  -DSIMULATION_CALLOC=test_calloc \
  main.c math/*.c services/simulation.c \
  tests/test_complex.c tests/test_vector.c \
  tests/test_matrix.c tests/test_wave.c \
  tests/test_simulation.c tests/test_allocation.c \
  -lm -o run_tests

./run_tests
```

The mathematical and CPU simulation test suites passed when checked from the project source.

### GPU test (macOS)

The Metal test compares CPU and GPU intensity values and checks that the maximum absolute difference is below 0.01.

```bash
clang -std=c11 -O3 -c math/*.c services/simulation.c tests/test_metal.c
clang -fobjc-arc -O3 -c gpu/metal_simulation.m
clang complex.o vector.o matrix.o wave.o simulation.o \
  test_metal.o metal_simulation.o \
  -framework Foundation -framework Metal -lm -o test_metal

./test_metal
```

Run it from the project root because the Metal shader is loaded from `gpu/interference.metal`.

### Coverage

To collect line, function and branch coverage for the CPU test suite with Clang:

```bash
clang -std=c11 -g -O0 -fprofile-instr-generate -fcoverage-mapping \
  -DSIMULATION_TEST_ALLOCATORS \
  -DSIMULATION_MALLOC=test_malloc \
  -DSIMULATION_CALLOC=test_calloc \
  main.c math/*.c services/simulation.c \
  tests/test_complex.c tests/test_vector.c tests/test_matrix.c \
  tests/test_wave.c tests/test_simulation.c tests/test_allocation.c \
  -lm -o coverage_tests

LLVM_PROFILE_FILE=coverage.profraw ./coverage_tests
xcrun llvm-profdata merge -sparse coverage.profraw -o coverage.profdata
xcrun llvm-cov report ./coverage_tests -instr-profile=coverage.profdata
```

## CPU vs GPU Benchmark

The benchmark compares average calculation times across 10 runs after a warm-up, at three different resolutions.

```bash
clang -std=c11 -O3 -c math/*.c services/simulation.c tests/benchmark.c
clang -fobjc-arc -O3 -c gpu/metal_simulation.m
clang complex.o vector.o matrix.o wave.o simulation.o \
  benchmark.o metal_simulation.o \
  -framework Foundation -framework Metal -lm -o benchmark

./benchmark
```

Previously recorded results on the development machine:

| Resolution | CPU average | GPU average |
| --- | ---: | ---: |
| 800 × 600 | 0.124 ms | 0.974 ms |
| 1920 × 1080 | 0.454 ms | 1.851 ms |
| 3840 × 2160 | 1.562 ms | 6.230 ms |

The CPU was faster in these measurements. The idealized model allows the CPU to reuse the intensity across each row, and GPU execution also involves dispatch, synchronization and copying results. Timings depend on the machine and should be reproduced with the benchmark rather than treated as universal results.

## Development Stages

1. Mathematical foundation: complex numbers, vectors, matrices and wave functions.
2. CPU simulation and validation of physical parameters.
3. GPU implementation using Apple Metal.
4. Interactive raylib visualization and controls.
5. Tests, code coverage and CPU/GPU performance comparison.

---

Developed as part of the Problem Solving Methods course.
