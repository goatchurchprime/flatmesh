"""Mesh-only extraction of FreeCAD's surface flattener."""

from ._flatmesh import FaceUnwrapper, __version__, flatten

__all__ = ["FaceUnwrapper", "__version__", "flatten"]
