// SPDX-License-Identifier: LGPL-2.1-or-later

/***************************************************************************
 *   Copyright (c) 2017 Lorenz Lechner                                     *
 *                                                                         *
 *   Derived from FreeCAD's MeshPart flatmesh module.                      *
 ***************************************************************************/

#include "MeshFlattening.h"

#include <cmath>
#include <map>
#include <set>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "MeshFlatteningLscmRelax.h"

namespace
{
using Edge = std::pair<long, long>;

Edge orderedEdge(long first, long second)
{
    return first < second ? Edge {first, second} : Edge {second, first};
}
}

std::vector<ColMat<double, 3>> getBoundaries(
    const ColMat<double, 3>& vertices,
    const ColMat<long, 3>& triangles
)
{
    std::map<Edge, unsigned int> edgeCounts;
    std::map<long, std::vector<long>> neighbours;

    for (Eigen::Index row = 0; row < triangles.rows(); ++row) {
        for (Eigen::Index column = 0; column < 3; ++column) {
            const long first = triangles(row, column);
            const long second = triangles(row, (column + 1) % 3);
            ++edgeCounts[orderedEdge(first, second)];
        }
    }

    for (const auto& [edge, count] : edgeCounts) {
        if (count == 1) {
            neighbours[edge.first].push_back(edge.second);
            neighbours[edge.second].push_back(edge.first);
        }
    }

    for (const auto& [vertex, adjacent] : neighbours) {
        if (adjacent.size() != 2) {
            throw std::invalid_argument(
                "mesh boundary must be manifold; boundary vertex "
                + std::to_string(vertex) + " has " + std::to_string(adjacent.size())
                + " neighbours"
            );
        }
    }

    std::vector<ColMat<double, 3>> result;
    while (!neighbours.empty()) {
        const long start = neighbours.begin()->first;
        long previous = start;
        long current = neighbours.at(start).front();
        std::vector<long> loop {start};

        while (current != start) {
            loop.push_back(current);
            const auto adjacent = neighbours.at(current);
            const long next = adjacent[0] == previous ? adjacent[1] : adjacent[0];
            neighbours.erase(current);
            previous = current;
            current = next;
        }
        neighbours.erase(start);
        loop.push_back(start);

        ColMat<double, 3> points(static_cast<Eigen::Index>(loop.size()), 3);
        for (Eigen::Index index = 0; index < points.rows(); ++index) {
            points.row(index) = vertices.row(loop[static_cast<std::size_t>(index)]);
        }
        result.push_back(std::move(points));
    }
    return result;
}

FaceUnwrapper::FaceUnwrapper(ColMat<double, 3> xyzNodes, ColMat<long, 3> triangles)
    : tris(std::move(triangles))
    , xyz_nodes(std::move(xyzNodes))
{
    validate();
}

void FaceUnwrapper::validate() const
{
    if (xyz_nodes.rows() < 3) {
        throw std::invalid_argument("vertices must contain at least three rows");
    }
    if (tris.rows() == 0) {
        throw std::invalid_argument("triangles must contain at least one row");
    }
    if (!xyz_nodes.allFinite()) {
        throw std::invalid_argument("vertices contain NaN or infinity");
    }

    for (Eigen::Index row = 0; row < tris.rows(); ++row) {
        const long first = tris(row, 0);
        const long second = tris(row, 1);
        const long third = tris(row, 2);
        if (first < 0 || second < 0 || third < 0 || first >= xyz_nodes.rows()
            || second >= xyz_nodes.rows() || third >= xyz_nodes.rows()) {
            throw std::invalid_argument("triangle index is outside the vertex array");
        }
        if (first == second || second == third || first == third) {
            throw std::invalid_argument("triangle contains a repeated vertex index");
        }
        const Vector3 ab = (xyz_nodes.row(second) - xyz_nodes.row(first)).transpose();
        const Vector3 ac = (xyz_nodes.row(third) - xyz_nodes.row(first)).transpose();
        if (ab.cross(ac).squaredNorm() <= 1e-24) {
            throw std::invalid_argument("mesh contains a degenerate triangle");
        }
    }
}

void FaceUnwrapper::findFlatNodes(int steps, double relaxation)
{
    if (steps < 0) {
        throw std::invalid_argument("steps must be non-negative");
    }
    if (!std::isfinite(relaxation) || relaxation <= 0.0 || relaxation > 1.0) {
        throw std::invalid_argument("relaxation must be in the interval (0, 1]");
    }

    std::vector<long> fixedPins;
    lscmrelax::LscmRelax meshFlattener(xyz_nodes.transpose(), tris.transpose(), fixedPins);
    meshFlattener.lscm();
    for (int step = 0; step < steps; ++step) {
        meshFlattener.relax(relaxation);
    }
    ze_nodes = meshFlattener.flat_vertices.transpose();

    if (!ze_nodes.allFinite()) {
        throw std::runtime_error("flattening produced non-finite coordinates");
    }
}

std::vector<ColMat<double, 3>> FaceUnwrapper::getFlatBoundaryNodes() const
{
    if (ze_nodes.size() == 0) {
        throw std::runtime_error("flat vertices have not been computed");
    }

    ColMat<double, 3> flatVertices(ze_nodes.rows(), 3);
    flatVertices.setZero();
    flatVertices.leftCols<2>() = ze_nodes;
    return getBoundaries(flatVertices, tris);
}
