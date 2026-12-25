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
- [Application Preview](#application-preview)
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

## Application Preview

![Double Slit Experiment — application window](docs/simulation.png)

*The running application with its default settings: wavelength 500 nm, slit separation 0.20 mm and screen distance 1.00 m.*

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
├── docs/
│   └── simulation.png
├── graphics_main.c
├── README.md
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

If the Xcode Command Line Tools are not installed, run:

```bash
xcode-select --install
```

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

Open the project folder in VS Code and use **Terminal > New Terminal**, or navigate to the project root in macOS Terminal. Run the following command from the project root:

```bash
clang -std=c11 -O3 -Wall -Wextra \
  graphics_main.c graphics/renderer.c ui/controls.c \
  services/simulation.c math/*.c \
  -o double_slit $(pkg-config --cflags --libs raylib) -lm

./double_slit
```

The compiler creates the executable `double_slit`. Running `./double_slit` opens the graphical window shown above. If you have not changed the source code, you can start the existing executable again without recompiling.

The interactive application uses the CPU simulation. The Metal implementation is available separately through the GPU test and benchmark programs.

## User Guide

The window is organized from left to right:

- **Light source:** the red point represents the source illuminating the two slits.
- **Double slit:** the gray barrier contains two openings. The separation between the openings changes with the slit distance slider.
- **Wavefronts:** the blue and yellow curved lines represent waves propagating from the two slits.
- **Detection screen:** the yellow and black bands show the calculated intensity. Bright bands represent constructive interference, while dark bands represent destructive interference.
- **Controls:** the panel on the right allows the user to experiment with physical parameters and animation playback.

### Interactive Controls

Click and drag each slider horizontally using the mouse. The numerical value is displayed above the slider, and the interference pattern is recalculated when a parameter changes.

| Control | Range | Default |
| --- | --- | --- |
| Wavelength | 380–750 nm | 500 nm |
| Slit distance | 0.10–0.50 mm | 0.20 mm |
| Screen distance | 0.50–2.50 m | 1.00 m |
| Pause / Resume | Animation playback | Running |

#### Wavelength

Changes the wavelength of the light passing through the slits. Increasing it generally makes the bright and dark fringes farther apart; decreasing it makes them closer together. The spacing of the animated wavefronts also changes. The detection screen uses yellow brightness to represent intensity rather than displaying the actual wavelength-dependent color.

#### Slit Distance

Changes the distance between the two openings in the barrier. Increasing the separation generally produces more closely spaced fringes on the detection screen. Decreasing the separation spreads the fringes farther apart. The graphical slit positions update accordingly.

#### Screen Distance

Changes the physical distance from the slits to the detection screen used in the simulation. Increasing this distance generally spreads the interference fringes farther apart; decreasing it brings them closer together. The drawing of the screen stays in the same position in the window.

#### Pause / Resume

Click **PAUSE** to freeze the animated wavefronts so that the experiment can be examined more easily. The button then changes to **RESUME**. Clicking it again restarts the animation from the paused state. The sliders remain usable even when the animation is paused.

### Suggested Experiment

1. Start the application with the default parameter values.
2. Increase the wavelength and observe how the fringes spread apart.
3. Increase the slit distance and observe the opposite effect.
4. Adjust the screen distance and compare the resulting pattern.
5. Press **PAUSE** to examine the wavefronts and the detection screen.

Close the window to exit the program.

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
