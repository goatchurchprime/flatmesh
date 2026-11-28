import numpy as np
import pytest

import flatmesh


SQUARE_VERTICES = np.array(
    [
        [0.0, 0.0, 0.0],
        [1.0, 0.0, 0.0],
        [1.0, 1.0, 0.0],
        [0.0, 1.0, 0.0],
    ],
    dtype=np.float64,
)
SQUARE_TRIANGLES = np.array([[0, 1, 2], [0, 2, 3]], dtype=np.int64)


def triangle_area(vertices, triangle):
    first, second, third = vertices[triangle]
    if vertices.shape[1] == 2:
        first_edge = second - first
        second_edge = third - first
        return abs(first_edge[0] * second_edge[1] - first_edge[1] * second_edge[0]) / 2.0
    return np.linalg.norm(np.cross(second - first, third - first)) / 2.0


def test_functional_api_flattens_a_planar_square():
    flattened = flatmesh.flatten(SQUARE_VERTICES, SQUARE_TRIANGLES)

    assert flattened.shape == (4, 2)
    assert np.isfinite(flattened).all()
    area = sum(triangle_area(flattened, triangle) for triangle in SQUARE_TRIANGLES)
    assert area == pytest.approx(1.0, rel=1e-8, abs=1e-10)


def test_freecad_compatibility_api_and_boundaries():
    flattener = flatmesh.FaceUnwrapper(SQUARE_VERTICES, SQUARE_TRIANGLES)
    flattener.findFlatNodes(5, 0.95)

    assert flattener.ze_nodes.shape == (4, 2)
    boundaries = flattener.getFlatBoundaryNodes()
    assert len(boundaries) == 1
    assert boundaries[0].shape == (5, 3)
    np.testing.assert_allclose(boundaries[0][0], boundaries[0][-1])


def test_curved_surface_is_finite_and_preserves_total_area_scale():
    vertices = SQUARE_VERTICES.copy()
    vertices[2, 2] = 0.3
    flattened = flatmesh.flatten(vertices, SQUARE_TRIANGLES, steps=10)

    original_area = sum(triangle_area(vertices, triangle) for triangle in SQUARE_TRIANGLES)
    flat_3d = np.column_stack([flattened, np.zeros(len(flattened))])
    flattened_area = sum(triangle_area(flat_3d, triangle) for triangle in SQUARE_TRIANGLES)
    assert np.isfinite(flattened).all()
    assert flattened_area == pytest.approx(original_area, rel=5e-2)


@pytest.mark.parametrize(
    ("vertices", "triangles", "message"),
    [
        (SQUARE_VERTICES, np.array([[0, 1, 8]]), "outside"),
        (SQUARE_VERTICES, np.array([[0, 1, 1]]), "repeated"),
        (
            np.array([[0.0, 0.0, 0.0], [1.0, 0.0, 0.0], [2.0, 0.0, 0.0]]),
            np.array([[0, 1, 2]]),
            "degenerate",
        ),
    ],
)
def test_invalid_meshes_are_rejected(vertices, triangles, message):
    with pytest.raises(ValueError, match=message):
        flatmesh.FaceUnwrapper(vertices, triangles)


def test_invalid_solver_settings_are_rejected():
    flattener = flatmesh.FaceUnwrapper(SQUARE_VERTICES, SQUARE_TRIANGLES)
    with pytest.raises(ValueError, match="steps"):
        flattener.findFlatNodes(-1, 0.95)
    with pytest.raises(ValueError, match="relaxation"):
        flattener.findFlatNodes(5, 1.5)
