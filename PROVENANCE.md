# Source provenance

This project is an extraction of the mesh-only portion of FreeCAD's `flatmesh`
Python extension. The algorithm was written by Lorenz Lechner in 2017 and was
first added to FreeCAD in commit
[`ce33e2d`](https://github.com/FreeCAD/FreeCAD/commit/ce33e2dbe21adc4dabace3cda4721f1d1191273e).

The initial extraction was checked against FreeCAD revision
[`101dd78835dda2a8db2fe955e1afb209fb6a2193`](https://github.com/FreeCAD/FreeCAD/commit/101dd78835dda2a8db2fe955e1afb209fb6a2193)
from 28 October 2026. The directly derived files are:

- `src/MeshFlatteningLscmRelax.cpp`
- `src/MeshFlatteningLscmRelax.h`
- the mesh-array constructor, flattening entry point, and boundary extraction
  portions of `src/MeshFlattening.cpp` and `src/MeshFlattening.h`
- the mesh-array pybind11 interface from `src/MeshFlatteningPy.cpp`

Their FreeCAD originals are available under
[`src/Mod/MeshPart/App`](https://github.com/FreeCAD/FreeCAD/tree/101dd78835dda2a8db2fe955e1afb209fb6a2193/src/Mod/MeshPart/App).

The OpenCASCADE `TopoDS_Face` constructor, FreeCAD Python object conversions,
and NURBS interpolation code were deliberately excluded. They are application
adapters rather than requirements of the triangular mesh algorithm.

The original and extracted code are licensed under LGPL-2.1-or-later. Original
copyright notices and SPDX identifiers are retained in the source files.

## Intentional extraction changes

- Removed FreeCAD precompiled-header and OpenCASCADE dependencies.
- Renamed the compiled Python extension to `flatmesh._flatmesh`, while retaining
  the existing public `flatmesh.FaceUnwrapper` API.
- Added a functional `flatmesh.flatten()` convenience API.
- Added validation for invalid indices, degenerate triangles, non-finite input,
  invalid relaxation settings, and non-manifold boundaries.
- Added standard Python build metadata and cross-platform wheel configuration.

