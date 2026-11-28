// SPDX-License-Identifier: LGPL-2.1-or-later

/***************************************************************************
 *   Copyright (c) 2017 Lorenz Lechner                                     *
 *                                                                         *
 *   Derived from FreeCAD's MeshPart flatmesh module.                      *
 ***************************************************************************/

#pragma once

#include <vector>

#include <Eigen/Geometry>
#include <Eigen/Sparse>

using Vector3 = Eigen::Vector3d;
using Vector2 = Eigen::Vector2d;

template <typename Type, unsigned int Size>
using ColMat = Eigen::Matrix<Type, Eigen::Dynamic, Size>;

template <typename Type, unsigned int Size>
using RowMat = Eigen::Matrix<Type, Size, Eigen::Dynamic>;

using trip = Eigen::Triplet<double>;
using spMat = Eigen::SparseMatrix<double>;

std::vector<ColMat<double, 3>> getBoundaries(
    const ColMat<double, 3>& vertices,
    const ColMat<long, 3>& triangles
);

class FaceUnwrapper
{
public:
    FaceUnwrapper() = default;
    FaceUnwrapper(ColMat<double, 3> xyzNodes, ColMat<long, 3> triangles);

    void findFlatNodes(int steps, double relaxation);
    std::vector<ColMat<double, 3>> getFlatBoundaryNodes() const;

    ColMat<long, 3> tris;
    ColMat<double, 3> xyz_nodes;
    ColMat<double, 2> ze_nodes;

private:
    void validate() const;
};

