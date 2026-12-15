# Ray Tracing in One Weekend SE

My implementation of [Ray Tracing in One Weekend](https://raytracing.github.io/books/RayTracingInOneWeekend.html)
(v4.0.2) with a twist of interactivity: instead of writing a `.ppm` file, the CPU tracer renders
progressively into a live Vulkan window provided by the [Snake Engine](https://github.com/vfxsnake/vk_tutorial_se),
each bucket appearing as soon as it is finished. No hardware acceleration yet.

This is a learning project with two goals:

1. Write the ray tracer from first principles following the book — the math layer, camera, sphere
   intersection, antialiasing, diffuse / metal / dielectric materials, defocus blur — all on the CPU.
2. Make it interactive: the tracer runs off the main thread, the window stays responsive, and parameters
   change live (Dear ImGui) and restart the render.

Hardware ray tracing (Vulkan RT / RTX) is **a separate, next step** in the Snake Engine; this CPU tracer is
the reference it will be validated against. *The Next Week* and *The Rest of Your Life* come after that.

---

## Current status

**As of 2026-12-15 — Phase 0, Chapters 3 and 4 complete: every pixel is a camera ray coloured by the sky gradient. Chapter 5 (Adding a Sphere) is next.**

- **Setup: complete.** Template applied; Snake Engine added as a submodule; display seed (Vulkan
  framebuffer upload + fullscreen quad, gradient test pattern) copied from
  [tiny_render_se](https://github.com/vfxsnake/tiny_render_se) at its Phase 0.4 commit. Builds and shows the gradient on WSL and Windows.
- **Phase 0 — Progressive display: complete.** Milestone 0.1 (the framebuffer shown in a docked
  Dear ImGui render-view window with dockable control panels) complete: ImGui `v1.93.0-docking` fetched and
  built as a library on WSL and Windows; an `ImGuiLayer` class (context + GLFW/Vulkan backend lifetime,
  per-frame begin / record hooks) is wired into the frame loop; a pass-through dockspace covers the window
  and the layout persists in `imgui.ini` — clean start and exit on WSL and Windows. The framebuffer texture is
  shown 1:1 in a dockable render-view panel via `ImGui::Image` (1600×900 window, 800×600 framebuffer), centered,
  scrollbars when larger than the panel, mouse-wheel zoom while hovering the image. The fullscreen-quad path
  (graphics pipeline, Slang shader, shader build step) is removed — ImGui is the only display path; clean on WSL
  and Windows. Tagged `imgui-render-view-starter` as a reusable starting point. The render-view panel moved out of the
  frame loop into a `RenderView` class that owns its zoom state; clean on WSL and Windows. A `ControlPanel` class
  (collapsing "Render Settings" / "Render View Settings" sections: resolution input, zoom in percent, zoom ratio,
  zoom reset) is complete; parameters live in settings structs (`ViewSettings`, `RenderSettings`,
  `src/settings/Settings.h`) owned by `Application` and edited by `RenderView` / `ControlPanel` by reference. Live render
  resolution works: the input is clamped (16–1920 × 16–1080); on change the main loop recreates the framebuffer
  and `DisplayPipeline::resize()` recreates the texture, staging buffer and ImGui descriptor set — clean on WSL and
  Windows. Progressive display started: `src/scheduler/BucketScheduler` — a pool of `std::jthread`
  workers (hardware threads − 2) takes job indices from an atomic counter, with cooperative stop. Split done and implemented (builds clean, not yet wired): the
  scheduler is specialised for bucket rendering — constructed with a `BucketRenderer&`, `startRenderBuckets()` resets
  its state and spawns workers that call `renderBucket(i)` (no `std::function` job: no second job type exists).
  `BucketRenderer` (`src/renderer/`) holds the framebuffer and the injected per-pixel function, recomputes the bucket
  grid in `updateBucketRenderer(bucket_size)`, and turns an index into a pixel rectangle clamped at the image border.
  Both are wired into `Application`: the per-pixel test pattern is a `const` member passed as a `[this]` lambda,
  `run()` starts the pool and returns straight into the main loop, and the image fills in row by row of buckets
  (a temporary 10 ms per-bucket delay made it visible; removed in Chapter 3). `stopRenderBuckets()` requests stop on every worker, then
  joins them by clearing the `jthread` vector. A resolution change runs stop → new framebuffer → bucket grid → start →
  texture resize; Esc stops the render, Ctrl+Enter stops, clears the framebuffer to transparent and restarts; the
  destructor stops the pool first. Clean exit mid-render and validation clean in Debug on WSL and Windows.
- **Chapters 2–3 — The vec3 Class: complete.** Chapter 2 is folded in (the gradient exists; its conversion
  to bytes lands in Chapter 3). `Vec3` design decided: a header-only `struct` with public `double x, y, z`;
  constructors (default zero, `explicit` single-value splat, three-value); in-place operators and `length` as members;
  binary operators and `<<` free; `dot` / `cross` / `unitVector` as static members (`Vec3::dot`); `Point3` alias;
  no `operator[]`; `<<` prints `(x, y, z)`. Implemented in `src/math/Vec3.h`; `tests/test_vec3.cpp` (21 numbered tests,
  one per item) passes. The seed's packed byte type is renamed `RGBA_8`; `src/framebuffer/Color.h` holds it, the
  linear `using Color = Vec3` alias and the conversion `RGBA_8::fromColor` (`255.999 ×` truncation, alpha 255);
  `tests/test_color.cpp` (6 tests) passes. The per-pixel function now builds `Color(x/(w−1), y/(h−1), 0)` and converts
  it: the book's gradient (black top-left, yellow bottom-right) fills in bucket by bucket at any resolution.
- **Chapter 4 — Rays, a Simple Camera, and Background: complete.** `Ray` is an aggregate `struct` in
  `src/tracer/Ray.h` (public `Point3 origin`, `Vec3 direction`, zero by default, direction not normalised) with
  `positionAt(t)` (the book's `at`); `tests/test_ray.cpp` (9 tests) passes. Camera design agreed: `src/scene/camera/Camera`,
  a pinhole with fixed 90° vertical field of view (viewport height 2, focal length 1), aspect from the real resolution.
  The constructor derives the per-cell steps `deltaU_` / `deltaV_` and `topLeftCellCenter_` (the book's `pixel00_loc`);
  `emitRay(x, y) const` returns the ray from the camera centre through cell (x, y). `src/tracer/Trace.h` holds
  `Color trace(const Ray&)` (the book's `ray_color`, a header-only free function — the one function that returns what a
  ray sees); today only the miss branch: white → (0.5, 0.7, 1.0) by the normalised direction's y. `Application` owns
  `camera_` by value; the per-pixel function is `emitRay` → `trace` → `RGBA_8::fromColor`; a resolution change stops the
  workers, then rebuilds the camera. The sky gradient fills in bucket by bucket at any resolution, without stretch.
- **Chapter 5 — Adding a Sphere: next.** Chapters 6–13: not started.

Known gaps: the display upload copies the framebuffer while workers write into it (a data race, accepted for now —
at worst a partial bucket for one frame).

---

## Architecture

```
raytracing_in_one_weekend_se/
├── src/
│   ├── main.cpp
│   ├── Application.h/.cpp     window lifecycle, owns display + tracer
│   ├── framebuffer/           Framebuffer + Color: the tracer/display boundary
│   ├── display/               uploads the framebuffer to a texture each frame; ImGui draws it in the render view
│   ├── scheduler/             BucketScheduler: std::jthread worker pool pulling bucket indices from an atomic counter
│   ├── renderer/              BucketRenderer: bucket grid + per-bucket pixel loop over an injected per-pixel function
│   ├── math/                  Vec3 (+ Point3 / Color aliases): value types used everywhere
│   ├── scene/camera/          Camera: resolution → viewport steps; emitRay(x, y)
│   ├── tracer/                Ray: origin + direction, positionAt(t); Trace: trace(ray) → Color
│   ├── settings/              ViewSettings / RenderSettings: parameter structs owned by Application, edited by the panels
│   ├── ui/                    ImGuiLayer: Dear ImGui context + GLFW/Vulkan backends; RenderView: render-view panel + zoom; ControlPanel
│   └── utils/Timer.h
├── tests/                     Catch2 unit tests
├── assets/
├── docs/lessons/
└── engine/vk_tutorial_se/     git submodule — Snake Engine (Vulkan context + swap chain)
```

---

## Dependencies

| Dependency | How acquired |
|------------|-------------|
| Vulkan SDK | System install (LunarG) |
| GLFW 3.4 | CMake FetchContent |
| Vulkan-Hpp | CMake FetchContent |
| Catch2 | CMake FetchContent |
| Dear ImGui (`v1.93.0-docking`) | CMake FetchContent |
| Snake Engine | Git submodule (`engine/vk_tutorial_se/`) |

---

## Building

```bash
git clone --recurse-submodules https://github.com/vfxsnake/raytracing_in_one_weekend_se.git
```

- **WSL** (Debug, IntelliSense + tests; integrated GPU only — not for timings):

  ```bash
  cmake -S . -B build_wsl -G Ninja -DCMAKE_BUILD_TYPE=Debug
  cmake --build build_wsl
  ctest --test-dir build_wsl
  cd build_wsl && ./RayTracingInOneWeekendSE
  ```

- **Windows** (target platform, RTX 2070):

  ```bat
  cmake -S . -B build -G "Visual Studio 17 2022" -A x64
  cmake --build build --config Release
  ctest --test-dir build -C Release
  cd build && Release\RayTracingInOneWeekendSE.exe && cd ..
  ```

Run the executable from the build directory — `assets/` and `imgui.ini` are resolved against the working
directory.

---

## Lessons

| # | Lesson | Status |
|---|--------|--------|
| 0 | Progressive display (tracer thread, bucket upload, ImGui, restart on change) | Complete |
| 2 | Output an Image | Folded into 3 |
| 3 | The vec3 Class | Complete |
| 4 | Rays, a Simple Camera, and Background | Complete |
| 5 | Adding a Sphere | Not started |
| 6 | Surface Normals and Multiple Objects | Not started |
| 7 | Moving Camera Code Into Its Own Class | Not started |
| 8 | Antialiasing | Not started |
| 9 | Diffuse Materials | Not started |
| 10 | Metal | Not started |
| 11 | Dielectrics | Not started |
| 12 | Positionable Camera | Not started |
| 13 | Defocus Blur | Not started |

> Numbering follows the book's chapters (1 is the overview, 14 "Where Next?").

---

## License

MIT
