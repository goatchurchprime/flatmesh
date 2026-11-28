# flatmesh

`flatmesh` flattens a connected triangular 3D surface mesh into 2D. It combines
least-squares conformal mapping (LSCM) with iterative finite-element relaxation.

This package extracts the mesh-only algorithm that has shipped inside FreeCAD's
MeshPart workbench since 2017. It does **not** depend on FreeCAD, OpenCASCADE,
Qt, or Blender. See [PROVENANCE.md](PROVENANCE.md) for exact source history and
the boundary between copied and newly added code.

The C++ solver is also exposed as the CMake target `Flatmesh::core`; the
pybind11 extension is a thin host bridge. See
[native bridges](docs/native-bridges.md) and the concrete
[FreeCAD integration proposal](docs/freecad-integration.md).

The project is currently an alpha extraction intended to make the established
FreeCAD implementation independently testable and usable. It is not yet an
official FreeCAD subproject.

## Install

From PyPI, once the project is published there:

```console
python -m pip install flatmesh
```

Until then, download the wheel matching your Python version, operating system,
and CPU from the [0.1.0 alpha release](https://github.com/goatchurchprime/flatmesh/releases/tag/0.1.0),
then install it by filename:

```console
python -m pip install ./flatmesh-0.1.0-<python>-<abi>-<platform>.whl
```

Blender uses its own Python environment. Run the same command with Blender's
bundled Python executable, or package the matching wheel's installed contents
with the add-on. Installing into an unrelated system Python does not make the
module visible to Blender. Add-on code itself uses the ordinary import:

```python
import flatmesh
```

For a source checkout, a C++ compiler, CMake, Eigen 3.4, and the Python build
dependencies are required:

```console
python -m pip install --no-build-isolation .
```

On NixOS, use the pinned development shell:

```console
nix develop
python -m build --no-isolation
pytest
```

Maintainers should follow [RELEASING.md](RELEASING.md). Portable wheels are
built on native CI runners; locally produced Nix wheels are development
artifacts and must not be uploaded to PyPI.

## Python API

```python
import flatmesh
import numpy as np

vertices = np.array(
    [
        [0.0, 0.0, 0.0],
        [1.0, 0.0, 0.0],
        [1.0, 1.0, 0.2],
        [0.0, 1.0, 0.0],
    ],
    dtype=np.float64,
)
triangles = np.array([[0, 1, 2], [0, 2, 3]], dtype=np.int64)

flat_vertices = flatmesh.flatten(vertices, triangles, steps=10, relaxation=0.95)
```

The compatibility API used by FreeCAD and the Blender sewing-pattern add-on is
also retained:

```python
flattener = flatmesh.FaceUnwrapper(vertices, triangles)
flattener.findFlatNodes(10, 0.95)
flat_vertices = flattener.ze_nodes
```

## Input contract

- Vertices are an `N × 3` finite floating-point array.
- Faces are an `M × 3` integer array of triangle indices.
- The current solver expects one connected, orientable mesh component.
- Callers must cut seams and duplicate seam vertices before flattening.

## Licence

LGPL-2.1-or-later. See [LICENSE](LICENSE).
