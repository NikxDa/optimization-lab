#include "moller_trumbore_intersection.h"
#include "statistics.h"
#include <iostream>
#include <cmath>
#include <limits>

namespace geom {

template<typename T, size_t Dim>
Intersection<T, Dim> MollerTrumboreIntersection<T, Dim>::intersect(
    const Triangle<T, Dim>* triangle,
    const Ray<T, Dim>& ray,
    T min_t
) const {
    Intersection<T, Dim> result = {false, 0, Vector<T, Dim>(), 0, 0};

    const T EPSILON = 1e-6;

    // Get triangle vertices
    const auto& v0 = triangle->vertices[0];
    const auto& v1 = triangle->vertices[1];
    const auto& v2 = triangle->vertices[2];

    // Calculate edges from v0
    auto edge1 = v1 - v0;
    auto edge2 = v2 - v0;

    // Begin calculating determinant - also used to calculate u parameter
    auto pvec = ray.get_direction().cross(edge2);

    // If determinant is near zero, ray lies in plane of triangle or is parallel
    T det = edge1.dot(pvec);

    // Check if ray is parallel to triangle (culling disabled)
    if (fabs(det) < EPSILON) {
        return result;
    }

    T inv_det = 1.0 / det;

    // Calculate distance from v0 to ray origin
    auto tvec = ray.get_origin() - v0;

    // Calculate u parameter and test bounds
    result.u = tvec.dot(pvec) * inv_det;
    if (result.u < 0.0 || result.u > 1.0) {
        return result;
    }

    // Prepare to test v parameter
    auto qvec = tvec.cross(edge1);

    // Calculate v parameter and test bounds
    result.v = ray.get_direction().dot(qvec) * inv_det;
    if (result.v < 0.0 || result.u + result.v > 1.0) {
        return result;
    }

    // Calculate t to find out where the intersection point is on the line
    result.t = edge2.dot(qvec) * inv_det;

    // Early termination: check if t is valid and better than min_t
    if (result.t < 0.0 || result.t >= min_t) {
        return result;
    }

    // Calculate the normal
    auto normal = edge1.cross(edge2);
    T normalLength = std::sqrt(normal.dot(normal));
    result.normal = normal * (1.0 / normalLength);

    result.hit = true;
    return result;
}

} // end namespace
