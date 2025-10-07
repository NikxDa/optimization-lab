#include "optimized_ray_triangle_intersection.h"
#include "statistics.h"
#include <iostream>
#include <cmath>
#include <limits>

namespace geom {

template<typename T, size_t Dim>
Intersection<T, Dim> OptimizedRayTriangleIntersection<T, Dim>::intersect(
    const Triangle<T, Dim>* triangle,
    const Ray<T, Dim>& ray,
    T min_t
) const {
    Intersection<T, Dim> result = {false, 0, Vector<T, Dim>(), 0, 0};

    // Calculate edges
    auto edge1 = triangle->vertices[1] - triangle->vertices[0];
    auto edge2 = triangle->vertices[2] - triangle->vertices[0];

    // Calculate normal (cross product)
    auto normal = edge1.cross(edge2);

    // Calculate dot product of normal and ray direction
    T normalRayProduct = normal.dot(ray.get_direction());

    // Check if ray is parallel to triangle
    if (fabs(normalRayProduct) < 1e-6) {
        return result;
    }

    // Calculate t parameter
    T d = normal.dot(triangle->vertices[0]);
    result.t = (d - normal.dot(ray.get_origin())) / normalRayProduct;

    // Early termination: check if t is valid and better than min_t
    if (result.t < 0.0 || result.t >= min_t) {
        return result;
    }

    // Calculate intersection point
    auto intersection = ray.get_origin() + result.t * ray.get_direction();

    // Calculate squared length of normal (avoiding first sqrt)
    T normalSquaredLength = normal.dot(normal);

    // First edge test
    auto vector0 = edge1.cross(intersection - triangle->vertices[0]);
    if (normal.dot(vector0) < 0.0) {
        return result;
    }

    // Second edge test
    auto vector1 = (triangle->vertices[2] - triangle->vertices[1]).cross(intersection - triangle->vertices[1]);
    if (normal.dot(vector1) < 0.0) {
        return result;
    }

    // Third edge test
    auto vector2 = (triangle->vertices[0] - triangle->vertices[2]).cross(intersection - triangle->vertices[2]);
    if (normal.dot(vector2) < 0.0) {
        return result;
    }

    // Now calculate u and v parameters using squared lengths to avoid sqrt
    // We need: u = vector2.length() / normal.length()
    // This is equivalent to: u = sqrt(vector2.dot(vector2)) / sqrt(normal.dot(normal))
    // Which equals: u = sqrt(vector2.dot(vector2) / normal.dot(normal))

    T vector0SquaredLength = vector0.dot(vector0);
    T vector2SquaredLength = vector2.dot(vector2);

    // Calculate u and v with only 2 sqrt calls instead of 3
    result.v = std::sqrt(vector0SquaredLength / normalSquaredLength);
    result.u = std::sqrt(vector2SquaredLength / normalSquaredLength);

    // Normalize the normal
    result.normal = normal * (1.0 / std::sqrt(normalSquaredLength));

    result.hit = true;
    return result;
}

} // end namespace
