# Ray Tracing 3

## Description
C++ ray tracer developed for Computacao Grafica study/coursework and inspired by the later "Ray Tracing in One Weekend" material. The project includes hittable objects, materials, textures, Perlin noise, BVH acceleration, probability-density helpers, constant media, camera sampling, and Cornell-box style scenes with multiple render-quality settings.

## Tech Stack
- C++
- CMake
- stb_image
- PPM image output

## Structure
- `main.cpp` builds the scene and selects render settings.
- `camera.h` implements camera setup, antialiasing samples, ray generation, depth of field, and recursive ray color.
- `material.h`, `texture.h`, `perlin.h`, and `constant_medium.h` define rendering materials and participating media.
- `hittable*.h`, `sphere.h`, `quad.h`, `aabb.h`, and `bvh.h` define geometry and acceleration structures.
- `pdf.h` and `onb.h` support sampling/importance-sampling experiments.
- Rendered `.ppm` files are generated outputs and are kept out of Git tracking.

## How to Run
```bash
cmake -S . -B build
cmake --build build
```

The executable renders to PPM output from the configured scene in `main.cpp`.
