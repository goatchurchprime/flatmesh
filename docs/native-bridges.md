# Native distribution and engine bridges

## Python wheels

A native Python wheel is selected by tags covering the Python ABI, operating
system, and CPU architecture. For example, a CPython 3.13 extension built for
64-bit Windows cannot be imported by CPython 3.12 or macOS. `cibuildwheel`
drives the platform-native CI builders and repairs their outputs into standard
wheel formats: manylinux wheels on Linux, delocated wheels on macOS, and normal
Windows wheels. Conda-forge recipes solve the same matrix in Conda packages but
do not replace PyPI wheels for Blender's bundled Python.

The local Nix-built wheel is a development artifact with Nix store runtime
paths. It must not be uploaded to PyPI. The CI wheel job is the release path.

## Similarity to GDExtension

The platform matrix is similar to GDExtension: both distribute a native shared
library per target platform/architecture and must respect the host's ABI. The
bridge ABI is different. A Python extension exports CPython module-init symbols
and converts Python/NumPy values; a GDExtension exports Godot's initialization
entry point and registers Godot classes, methods, and Variants.

Consequently a Python extension is not automatically retargetable to
GDExtension. The reusable part is the C++ engine beneath the bridge. In this
project that boundary is the `Flatmesh::core` CMake target:

```text
                    +-- pybind11 bridge --> Python / Blender
Flatmesh::core -----+-- FreeCAD adapter --> OCCT / Part objects
                    +-- godot-cpp bridge -> Godot GDExtension
```

The engine should contain no Python, Blender, Godot, or FreeCAD types. Each
bridge validates and converts host data into contiguous vertices and triangle
indices, calls the engine, and converts the resulting 2D coordinates back.

## Repository layout

Keep the engine and its Python packaging together in the standalone flatmesh
repository because Python is the first public API and primary distribution.
A future GDExtension bridge may start in the same repository under
`bindings/godot` while its interface settles. Split it into a separate project
only if release cadence or ownership diverges.

If split, avoid a floating Git submodule as the release contract. Prefer a
versioned flatmesh release consumed by CMake `find_package`, a package manager,
or a tag-pinned `FetchContent` declaration. A submodule is reasonable for a
developer superproject like the Opus setup, but the bridge's published binaries
must record the exact engine version and rebuild for each supported Godot ABI,
platform, and architecture.
