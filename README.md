# Reverie Engine

A real-time **path tracing renderer and scene editor** written in **C++** and **GLSL**, built from scratch.

<!-- Add your best render here. This is the most important part of the README:
![Reverie render](images/render1.png)
-->

## Overview

Reverie is a rendering engine that traces light paths in real time on the GPU. It includes a scene system, model loading, a BVH acceleration structure for fast ray intersection, and an ImGui-based editor for placing and editing objects and materials.

I'm building it to learn how modern renderers and game engines work at a low level, without relying on high-level engines.

## Features

- **Real-time path tracing** with GLSL shaders
- **BVH acceleration structure** for fast ray-triangle intersection
- **Split-buffer triangle layout** (`TriPos` / `TriAttr`) so position data stays compact for traversal while attributes (normals, UVs) are stored separately
- **Scene system** with entities, transforms, and model instances
- **Correct normal transformation** using the inverse-transpose of the model matrix
- **ImGui editor** with entity selection, material controls, and asset import

## Renders

<img width="1366" height="768" alt="Screenshot from 2026-11-18 16-26-31" src="https://github.com/user-attachments/assets/ce291c98-a0de-4009-a38e-cdb8b70cbccf" />

<img width="1366" height="768" alt="Screenshot from 2026-11-20 13-37-57" src="https://github.com/user-attachments/assets/d45d523d-a961-4083-a9b5-ae624b79261b" />

<img width="1280" height="720" alt="Screenshot from 2026-11-21 03-44-28" src="https://github.com/user-attachments/assets/1ef82b5e-04fb-4174-9ab5-ee1b6f53ed5c" />

<img width="1280" height="720" alt="Screenshot from 2026-11-21 03-35-26" src="https://github.com/user-attachments/assets/a78f768e-a1cd-41fa-83a7-194df51a22ae" />

<img width="1280" height="720" alt="Screenshot from 2026-11-21 03-39-34" src="https://github.com/user-attachments/assets/3f754d09-75e0-40e8-9fea-4bbb29dd4c18" />



## How it works

1. **Scene setup:** models are loaded, transformed, and flattened into triangle buffers.
2. **BVH build:** triangles are partitioned into a bounding volume hierarchy. Position and attribute buffers are partitioned in lockstep so they always stay in sync.
3. **Ray tracing:** GLSL shaders traverse the BVH on the GPU, find intersections, and accumulate light over multiple bounces.
4. **Editor:** the ImGui interface lets you select entities, edit materials, and import assets while the render updates.

## Project structure

```
Reverie/
├── src/        # C++ source (Scene, Model, BVH, editor...)
├── shaders/    # GLSL shaders
├── assets/     # Small sample models and textures
└── README.md
```

> Update the folder names above to match your actual project.

## Getting started

### Requirements

- A C++17 compatible compiler
- A GPU with OpenGL 4.3+ support (needed for compute shaders, if you use them)
- Dear ImGui (included or as a dependency)
- List your other libraries here (windowing, OpenGL loader, math library, etc.)

### Build

```bash
git clone https://github.com/IsaacK-ux/Reverie.git
cd Reverie
# add your real build commands here, for example:
make
./reverie
```

### Assets

Large models, textures, and HDR environment maps are not included because of their size. Download them from the sources listed here and place them in `assets/`.

## Roadmap

- [x] Real-time path tracer
- [x] BVH acceleration structure
- [x] ImGui scene editor
- [ ] Add your next goals here (materials, denoising, physics, scripting, etc.)

## What I learned

- Building and traversing BVHs for ray tracing
- Designing GPU-friendly data layouts
- Debugging transform and normal-matrix bugs in a renderer
- Building an editor UI around a real-time renderer

## Author

**Isaac Kalunga**
Software developer, Zambia
C++ · Python · Rust · JavaScript · PHP
GitHub: [@IsaacK-ux](https://github.com/IsaacK-ux)

## License

All rights reserved. This code is shared for review purposes only and may not be copied, modified, or redistributed without permission.
