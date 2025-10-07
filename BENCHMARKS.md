# intersection unoptimized

```
nik@Niks-MacBook-Pro raytracer % ./benchmark.sh ./build/native_release/raytracer_triangle_normal 10 -width 150 -height 100
============================================
Benchmark: raytracer_triangle_normal
Runs: 10
Arguments: -width 150 -height 100
============================================

Run 1/10:
  Real: 24.72s  User: 24.55s  Sys: 0.08s
Run 2/10:
  Real: 24.59s  User: 24.39s  Sys: 0.08s
Run 3/10:
  Real: 24.99s  User: 24.69s  Sys: 0.11s
Run 4/10:
  Real: 24.72s  User: 24.59s  Sys: 0.08s
Run 5/10:
  Real: 24.41s  User: 24.30s  Sys: 0.08s
Run 6/10:
  Real: 24.68s  User: 24.49s  Sys: 0.09s
Run 7/10:
  Real: 24.57s  User: 24.43s  Sys: 0.08s
Run 8/10:
  Real: 24.67s  User: 24.48s  Sys: 0.09s
Run 9/10:
  Real: 24.55s  User: 24.41s  Sys: 0.09s
Run 10/10:
  Real: 24.91s  User: 24.72s  Sys: 0.09s

============================================
Summary:
============================================
Total runs: 10

Average times:
  Real: 24.681s
  User: 24.505s
  Sys:  .087s
============================================
```

# intersection task 1 optimized

```
============================================
Benchmark: raytracer_triangle_normal
Runs: 10
Arguments: -width 150 -height 100
============================================

Run 1/10:
  Real: 19.37s  User: 19.12s  Sys: 0.05s
Run 2/10:
  Real: 19.63s  User: 19.24s  Sys: 0.05s
Run 3/10:
  Real: 19.65s  User: 19.43s  Sys: 0.04s
Run 4/10:
  Real: 19.56s  User: 19.35s  Sys: 0.04s
Run 5/10:
  Real: 22.38s  User: 19.32s  Sys: 0.07s
Run 6/10:
  Real: 19.79s  User: 19.41s  Sys: 0.05s
Run 7/10:
  Real: 19.49s  User: 19.35s  Sys: 0.04s
Run 8/10:
  Real: 19.41s  User: 19.23s  Sys: 0.04s
Run 9/10:
  Real: 19.52s  User: 19.31s  Sys: 0.04s
Run 10/10:
  Real: 19.79s  User: 19.43s  Sys: 0.04s

============================================
Summary:
============================================
Total runs: 10

Average times:
  Real: 19.859s
  User: 19.319s
  Sys:  .046s
============================================
```

# intersection task 2 optimized

```
nik@Niks-MacBook-Pro raytracer % ./benchmark.sh ./build/native_release/raytracer_triangle_normal 10 -width 150 -height 100
============================================
Benchmark: raytracer_triangle_normal
Runs: 10
Arguments: -width 150 -height 100
============================================

Run 1/10:
  Real: 6.67s  User: 6.64s  Sys: 0.01s
Run 2/10:
  Real: 6.66s  User: 6.62s  Sys: 0.01s
Run 3/10:
  Real: 6.71s  User: 6.68s  Sys: 0.01s
Run 4/10:
  Real: 6.71s  User: 6.67s  Sys: 0.01s
Run 5/10:
  Real: 6.70s  User: 6.65s  Sys: 0.01s
Run 6/10:
  Real: 6.82s  User: 6.76s  Sys: 0.01s
Run 7/10:
  Real: 6.75s  User: 6.63s  Sys: 0.01s
Run 8/10:
  Real: 6.64s  User: 6.59s  Sys: 0.01s
Run 9/10:
  Real: 6.87s  User: 6.73s  Sys: 0.01s
Run 10/10:
  Real: 6.66s  User: 6.60s  Sys: 0.01s

============================================
Summary:
============================================
Total runs: 10

Average times:
  Real: 6.719s
  User: 6.657s
  Sys:  .010s
============================================
```

# explanation of files

⏺ The CMakeLists.txt produces four binaries from different scene configurations:

  1. raytracer_main - Basic Whitted-style raytracer
    - Renders spheres (3 colored + 1 ground sphere)
    - Uses Raytracer with traditional lighting (2 light sources)
    - KD-tree acceleration for spheres
    - Includes glass/reflective materials
  2. raytracer_path_tracer - Path tracing renderer
    - Renders spheres with global illumination
    - Uses PathTracer instead of Raytracer (line 76)
    - No explicit lights - uses emissive materials on spheres
    - Physically-based rendering with multiple bounces (depth=10)
  3. raytracer_triangle - Cornell box scene
    - Renders triangles forming a Cornell box
    - Procedurally creates walls and objects using geom::create_prisma
    - Uses Raytracer<float, Triangle3f> with traditional lighting
    - Hit/shadow buffers enabled by default (lines 19-22)
  4. raytracer_triangle_normal - OBJ model loader
    - Loads triangles from OBJ files (default: teapot)
    - Supports normal interpolation (TriangleWithNormals3f)
    - Auto-calculates camera position from bounding box (lines 71-91)
    - Adds Cornell box around loaded model
    - Accepts -wavefront parameter for custom models