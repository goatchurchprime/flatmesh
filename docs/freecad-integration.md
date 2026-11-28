# Proposed FreeCAD integration

This document describes the follow-up change after the standalone package has
real users and published, tested releases. It is deliberately an implementation
plan rather than a request for FreeCAD to approve an abstract extraction.

## Dependency boundary

FreeCAD's current `flatmesh` extension contains three distinct layers:

1. an Eigen-based triangular-mesh solver (`MeshFlatteningLscmRelax.*` and the
   mesh half of `FaceUnwrapper`);
2. NURBS basis and interpolation mathematics (`MeshFlatteningNurbs.*`);
3. a FreeCAD/OpenCASCADE adapter that accepts `TopoDS_Face` and FreeCAD Python
   objects.

The first layer is now `Flatmesh::core` in this repository. The Python wheel is
only one bridge onto that target. FreeCAD should consume the C++ target, not
embed or invoke Python to reach the solver.

The initial standalone release intentionally excludes layers 2 and 3. That is
enough for Blender and general triangular meshes, but not enough to remove all
of FreeCAD's current sources: FreeCAD's `CreateFlatFace` command also unwraps a
parametric face and reconstructs a flattened NURBS surface.

## Prerequisite standalone release

Before proposing the FreeCAD patch:

- publish signed source archives and wheels for supported CPython/platform
  combinations;
- publish the C++ headers and a CMake package exporting `Flatmesh::core`;
- exercise the package from this Blender add-on;
- add regression fixtures produced by FreeCAD's current implementation;
- move the OCCT-independent NURBS basis mathematics into the standalone core,
  without adding an OpenCASCADE dependency.

That last item lets the FreeCAD adapter remain thin while preserving
`CreateFlatFace` exactly.

## Concrete FreeCAD patch

The proposed FreeCAD pull request would:

1. add a minimum flatmesh version to FreeCAD's dependency metadata and teach
   CMake to use `find_package(Flatmesh CONFIG REQUIRED)`;
2. link the MeshPart adapter against `Flatmesh::core`;
3. delete the duplicated solver, relaxation, and generic NURBS mathematics from
   `src/Mod/MeshPart/App`;
4. retain a small FreeCAD-owned adapter that converts `TopoDS_Face` and Part
   Python objects to the library's neutral array/NURBS data structures;
5. rename that private compiled adapter to `_flatmesh_freecad`, avoiding a
   collision with the independently installed Python package;
6. change `MeshFlatteningCommand.py` to import public `flatmesh` for triangular
   meshes and `_flatmesh_freecad` only for the Part-face command;
7. run the old and new implementations over the same mesh and NURBS fixtures,
   comparing boundary topology, edge lengths, triangle areas, and reconstructed
   pole positions within documented tolerances.

Downstream packagers would package `flatmesh` in the same dependency graph as
Eigen rather than downloading it during a FreeCAD build. A temporary CMake
`FetchContent` option could ease developer builds, but it should be opt-in and
pinned to a release tag.

## Pull-request structure

Keep review mechanical by splitting the work into commits:

1. add output-comparison tests to FreeCAD without changing implementation;
2. add dependency discovery and link `Flatmesh::core`;
3. replace mesh solver calls and delete duplicated mesh sources;
4. replace generic NURBS calls while retaining the OCCT adapter;
5. rename the private Python bridge and update the GUI command;
6. update build and packager documentation.

The pull request should link the standalone provenance record and release, the
Blender consumer, cross-platform wheel results, and numeric compatibility test
results. That makes the maintenance and reuse benefit observable before FreeCAD
is asked to change its dependency policy.

## Rollback and compatibility

The GUI command names and user-visible results remain unchanged. If a platform
packager cannot yet provide flatmesh, the old in-tree source can be retained
behind a short-lived CMake fallback for one release cycle. The fallback must use
the same public API and tests, and should have an announced removal version so
it does not become a permanent second implementation.
