# intersection unoptimized

```
nik@Niks-MacBook-Pro raytracer % ./benchmark.sh ./build/native_release/raytracer_triangle_normal 10 -width 200 -height 150
============================================
Benchmark: raytracer_triangle_normal
Runs: 10
Arguments: -width 200 -height 150
============================================

Run 1/10:
  Real: 51.90s  User: 51.46s  Sys: 0.08s
Run 2/10:
  Real: 50.85s  User: 50.69s  Sys: 0.08s
Run 3/10:
  Real: 53.82s  User: 50.77s  Sys: 0.15s
Run 4/10:
  Real: 51.54s  User: 50.88s  Sys: 0.15s
Run 5/10:
  Real: 52.33s  User: 50.78s  Sys: 0.23s
Run 6/10:
  Real: 51.33s  User: 50.75s  Sys: 0.18s
Run 7/10:
  Real: 51.25s  User: 50.79s  Sys: 0.18s
Run 8/10:
  Real: 51.34s  User: 50.97s  Sys: 0.19s
Run 9/10:
  Real: 51.84s  User: 51.22s  Sys: 0.19s
Run 10/10:
  Real: 51.38s  User: 50.90s  Sys: 0.15s

============================================
Summary:
============================================
Total runs: 10

Average times:
  Real: 51.758s
  User: 50.921s
  Sys:  .158s
============================================
```

# intersection task 1 optimized

```
nik@Niks-MacBook-Pro raytracer % ./benchmark.sh ./build/native_release/raytracer_triangle_normal 10 -width 200 -height 150
============================================
Benchmark: raytracer_triangle_normal
Runs: 10
Arguments: -width 200 -height 150
============================================

Run 1/10:
  Real: 41.06s  User: 39.94s  Sys: 0.27s
Run 2/10:
  Real: 40.86s  User: 40.19s  Sys: 0.23s
Run 3/10:
  Real: 40.32s  User: 39.82s  Sys: 0.24s
Run 4/10:
  Real: 40.30s  User: 39.99s  Sys: 0.16s
Run 5/10:
  Real: 40.10s  User: 39.77s  Sys: 0.16s
Run 6/10:
  Real: 40.65s  User: 40.22s  Sys: 0.18s
Run 7/10:
  Real: 39.95s  User: 39.81s  Sys: 0.07s
Run 8/10:
  Real: 39.94s  User: 39.83s  Sys: 0.06s
Run 9/10:
  Real: 39.91s  User: 39.81s  Sys: 0.06s
Run 10/10:
  Real: 39.91s  User: 39.80s  Sys: 0.06s

============================================
Summary:
============================================
Total runs: 10

Average times:
  Real: 40.300s
  User: 39.918s
  Sys:  .149s
============================================
```

# intersection task 2 optimized

```
nik@Niks-MacBook-Pro raytracer % ./benchmark.sh ./build/native_release/raytracer_triangle_normal 10 -width 200 -height 150
============================================
Benchmark: raytracer_triangle_normal
Runs: 10
Arguments: -width 200 -height 150
============================================

Run 1/10:
  Real: 14.36s  User: 14.05s  Sys: 0.05s
Run 2/10:
  Real: 14.24s  User: 13.97s  Sys: 0.10s
Run 3/10:
  Real: 14.13s  User: 14.03s  Sys: 0.06s
Run 4/10:
  Real: 14.37s  User: 14.12s  Sys: 0.09s
Run 5/10:
  Real: 14.24s  User: 14.01s  Sys: 0.09s
Run 6/10:
  Real: 14.42s  User: 14.22s  Sys: 0.09s
Run 7/10:
  Real: 14.20s  User: 14.09s  Sys: 0.05s
Run 8/10:
  Real: 14.33s  User: 14.09s  Sys: 0.08s
Run 9/10:
  Real: 14.36s  User: 14.04s  Sys: 0.07s
Run 10/10:
  Real: 14.13s  User: 14.01s  Sys: 0.05s

============================================
Summary:
============================================
Total runs: 10

Average times:
  Real: 14.278s
  User: 14.063s
  Sys:  .073s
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
  
# pruning teil 1

nik@Niks-MacBook-Pro raytracer % ./benchmark.sh ./build/native_release/raytracer_triangle_normal 10 -width 200 -height 150
============================================
Benchmark: raytracer_triangle_normal
Runs: 10
Arguments: -width 200 -height 150
============================================

Run 1/10:
  Real: 1.72s  User: 1.70s  Sys: 0.01s
Run 2/10:
  Real: 1.71s  User: 1.70s  Sys: 0.00s
Run 3/10:
  Real: 1.77s  User: 1.72s  Sys: 0.00s
Run 4/10:
  Real: 1.70s  User: 1.68s  Sys: 0.00s
Run 5/10:
  Real: 1.72s  User: 1.71s  Sys: 0.00s
Run 6/10:
  Real: 1.68s  User: 1.67s  Sys: 0.00s
Run 7/10:
  Real: 1.72s  User: 1.70s  Sys: 0.01s
Run 8/10:
  Real: 1.72s  User: 1.70s  Sys: 0.01s
Run 9/10:
  Real: 1.72s  User: 1.70s  Sys: 0.01s
Run 10/10:
  Real: 1.71s  User: 1.69s  Sys: 0.01s

============================================
Summary:
============================================
Total runs: 10

Average times:
  Real: 1.717s
  User: 1.697s
  Sys:  .005s
============================================