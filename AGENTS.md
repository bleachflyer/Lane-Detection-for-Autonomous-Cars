# Repository Guidelines

## Project Structure & Module Organization
Core lane-detection code lives in `LaneDetector/` with the main implementation in `LaneDetector.cpp` and the demo entry point in `demo.cpp`. Public interfaces are declared in `include/`, primarily `include/LaneDetector.hpp`. Tests live in `test/` and build into the `lanes-test` target. Third-party test dependencies are vendored under `vendor/googletest/`. Generated reference material and artifacts are kept in `docs/`, `results/`, `images/`, `UML/`, and `output_video/`; avoid mixing new source files into those directories.

## Build, Test, and Development Commands
Use an out-of-source CMake build:

```bash
mkdir -p build && cd build
cmake ..
make -j"$(nproc)"
```

Run the demo executable with a video path:

```bash
./LaneDetector/lanes /full/path/to/project_video.mp4
```

Run unit tests from the build directory:

```bash
./test/lanes-test
ctest --output-on-failure
```

To generate coverage data for local inspection, configure with `cmake -DCOVERAGE=ON ..` before building.

## Coding Style & Naming Conventions
This repository is C++14-based and compiled with `-Wall -Wextra -Wpedantic`; keep new code warning-free. Follow the existing style: 2-space indentation, opening braces on the same line, and concise Doxygen-style comments for public APIs. Use `CamelCase` for classes and structs (`LaneDetector`, `LaneDetectionResult`), `camelCase` for methods (`detectLane`, `predictTurn`), and descriptive snake_case for local test names where clarity helps.

## Testing Guidelines
Tests use GoogleTest and are registered through CMake in `test/CMakeLists.txt`. Add focused `TEST(SuiteName, behavior_name)` cases to `test/test.cpp` or a nearby new test file. Cover both nominal video-frame behavior and edge cases such as empty frames or alternate image sizes. If you change image-processing thresholds or ROI logic, run `./test/lanes-test` and note whether fixture assets like `project_video.mp4` or `gradient1.png` were required.

## Commit & Pull Request Guidelines
Recent commits use short, imperative summaries such as `Implement dynamic ROI mask scaling with frame size` and `Improve edge detection with adaptive thresholding and color filtering`. Keep commit subjects specific and under roughly one line. Pull requests should explain the behavioral change, list build/test commands run, link the related issue when applicable, and include before/after images or video notes for any visible lane-detection change.
