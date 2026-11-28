// SPDX-License-Identifier: LGPL-2.1-or-later

#include <pybind11/eigen.h>
#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include <utility>

#include "MeshFlattening.h"

namespace py = pybind11;

PYBIND11_MODULE(_flatmesh, module)
{
    module.doc() = "Mesh-only extraction of FreeCAD's surface flattener";
    module.attr("__version__") = FLATMESH_VERSION;

    py::class_<FaceUnwrapper>(module, "FaceUnwrapper")
        .def(py::init<ColMat<double, 3>, ColMat<long, 3>>(), py::arg("vertices"), py::arg("triangles"))
        .def(
            "findFlatNodes",
            &FaceUnwrapper::findFlatNodes,
            py::arg("steps") = 5,
            py::arg("relaxation") = 0.95
        )
        .def("getFlatBoundaryNodes", &FaceUnwrapper::getFlatBoundaryNodes)
        .def_readonly("tris", &FaceUnwrapper::tris)
        .def_readonly("nodes", &FaceUnwrapper::xyz_nodes)
        .def_readonly("ze_nodes", &FaceUnwrapper::ze_nodes);

    module.def(
        "flatten",
        [](ColMat<double, 3> vertices,
           ColMat<long, 3> triangles,
           int steps,
           double relaxation) {
            FaceUnwrapper flattener(std::move(vertices), std::move(triangles));
            flattener.findFlatNodes(steps, relaxation);
            return flattener.ze_nodes;
        },
        py::arg("vertices"),
        py::arg("triangles"),
        py::arg("steps") = 5,
        py::arg("relaxation") = 0.95,
        "Flatten a connected triangular surface into two-dimensional coordinates."
    );
}
