#include <gtest/gtest.h>
#include "optimized_ray_triangle_intersection.h"
#include "geometry.h"
#include <iostream>

using namespace geom;

class OptimizedRayTriangleIntersectionTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Set up the optimized policy
        optimized = new OptimizedRayTriangleIntersection3f();
        original = new TriangleIntersectionPolicy3f();
    }

    void TearDown() override {
        delete optimized;
        delete original;
    }

    OptimizedRayTriangleIntersection3f* optimized;
    TriangleIntersectionPolicy3f* original;
};

TEST_F(OptimizedRayTriangleIntersectionTest, BasicIntersection) {
    Vector3f v1{0, 0, 0}, v2{1, 0, 0}, v3{0, 1, 0};
    Triangle3f triangle(v1, v2, v3, true);
    Ray3f ray(Vector3f{0.5, 0.5, -1}, Vector3f{0, 0, 1});

    auto result_optimized = optimized->intersect(&triangle, ray);
    auto result_original = original->intersect(&triangle, ray);

    EXPECT_TRUE(result_optimized.hit);
    EXPECT_TRUE(result_original.hit);
    EXPECT_NEAR(result_optimized.t, result_original.t, 1e-5);
    EXPECT_NEAR(result_optimized.normal[0], result_original.normal[0], 1e-5);
    EXPECT_NEAR(result_optimized.normal[1], result_original.normal[1], 1e-5);
    EXPECT_NEAR(result_optimized.normal[2], result_original.normal[2], 1e-5);
    EXPECT_NEAR(result_optimized.u, result_original.u, 1e-5);
    EXPECT_NEAR(result_optimized.v, result_original.v, 1e-5);
}

TEST_F(OptimizedRayTriangleIntersectionTest, NoIntersection) {
    Vector3f v1{0, 0, 0}, v2{1, 0, 0}, v3{0, 1, 0};
    Triangle3f triangle(v1, v2, v3, true);
    Ray3f ray(Vector3f{2, 2, 0}, Vector3f{0, 0, 1});

    auto result_optimized = optimized->intersect(&triangle, ray);
    auto result_original = original->intersect(&triangle, ray);

    EXPECT_FALSE(result_optimized.hit);
    EXPECT_FALSE(result_original.hit);
}

TEST_F(OptimizedRayTriangleIntersectionTest, EarlyTerminationWithMinT) {
    Vector3f v1{0, 0, 0}, v2{1, 0, 0}, v3{0, 1, 0};
    Triangle3f triangle(v1, v2, v3, true);
    Ray3f ray(Vector3f{0.5, 0.5, -1}, Vector3f{0, 0, 1});

    // Test with min_t that should reject the intersection
    float min_t = 0.5f; // t would be 1.0, so this should be rejected
    auto result_optimized = optimized->intersect(&triangle, ray, min_t);

    EXPECT_FALSE(result_optimized.hit);

    // Test with min_t that should accept the intersection
    min_t = 1.5f; // t would be 1.0, so this should be accepted
    result_optimized = optimized->intersect(&triangle, ray, min_t);

    EXPECT_TRUE(result_optimized.hit);
    EXPECT_NEAR(result_optimized.t, 1.0f, 1e-5);
}

TEST_F(OptimizedRayTriangleIntersectionTest, CornerIntersection) {
    Vector3f v1{0, 0, 0}, v2{1, 0, 0}, v3{0, 1, 0};
    Triangle3f triangle(v1, v2, v3, true);
    Ray3f ray(Vector3f{0.0, 0.0, -1}, Vector3f{0, 0, 1});

    auto result_optimized = optimized->intersect(&triangle, ray);
    auto result_original = original->intersect(&triangle, ray);

    EXPECT_TRUE(result_optimized.hit);
    EXPECT_TRUE(result_original.hit);
    EXPECT_NEAR(result_optimized.t, result_original.t, 1e-5);
    EXPECT_NEAR(result_optimized.u, result_original.u, 1e-5);
    EXPECT_NEAR(result_optimized.v, result_original.v, 1e-5);
}

TEST_F(OptimizedRayTriangleIntersectionTest, EdgeIntersection) {
    Vector3f v1{0, 0, 0}, v2{1, 0, 0}, v3{0, 1, 0};
    Triangle3f triangle(v1, v2, v3, true);
    Ray3f ray(Vector3f{0.5, 0.0, -1}, Vector3f{0, 0, 1});

    auto result_optimized = optimized->intersect(&triangle, ray);
    auto result_original = original->intersect(&triangle, ray);

    EXPECT_TRUE(result_optimized.hit);
    EXPECT_TRUE(result_original.hit);
    EXPECT_NEAR(result_optimized.t, result_original.t, 1e-5);
    EXPECT_NEAR(result_optimized.u, result_original.u, 1e-5);
    EXPECT_NEAR(result_optimized.v, result_original.v, 1e-5);
}

TEST_F(OptimizedRayTriangleIntersectionTest, NegativeT) {
    Vector3f v1{0, 0, 0}, v2{1, 0, 0}, v3{0, 1, 0};
    Triangle3f triangle(v1, v2, v3, true);
    // Ray pointing away from triangle
    Ray3f ray(Vector3f{0.5, 0.5, -1}, Vector3f{0, 0, -1});

    auto result_optimized = optimized->intersect(&triangle, ray);
    auto result_original = original->intersect(&triangle, ray);

    EXPECT_FALSE(result_optimized.hit);
    EXPECT_FALSE(result_original.hit);
}

TEST_F(OptimizedRayTriangleIntersectionTest, ParallelRay) {
    Vector3f v1{0, 0, 0}, v2{1, 0, 0}, v3{0, 1, 0};
    Triangle3f triangle(v1, v2, v3, true);
    // Ray parallel to triangle plane
    Ray3f ray(Vector3f{0.5, 0.5, 0}, Vector3f{1, 0, 0});

    auto result_optimized = optimized->intersect(&triangle, ray);
    auto result_original = original->intersect(&triangle, ray);

    EXPECT_FALSE(result_optimized.hit);
    EXPECT_FALSE(result_original.hit);
}

TEST_F(OptimizedRayTriangleIntersectionTest, NormalDirection) {
    Vector3f v1{0, 0, 0}, v2{1, 0, 0}, v3{0, 1, 0};
    Triangle3f triangle(v1, v2, v3, true);
    Ray3f ray(Vector3f{0.25, 0.25, -1}, Vector3f{0, 0, 1});

    auto result_optimized = optimized->intersect(&triangle, ray);

    EXPECT_TRUE(result_optimized.hit);
    EXPECT_NEAR(result_optimized.normal[0], 0.0f, 1e-5);
    EXPECT_NEAR(result_optimized.normal[1], 0.0f, 1e-5);
    EXPECT_NEAR(result_optimized.normal[2], 1.0f, 1e-5);
}

TEST_F(OptimizedRayTriangleIntersectionTest, UVParametersConsistency) {
    Vector3f v1{0, 0, 0}, v2{1, 0, 0}, v3{0, 1, 0};
    Triangle3f triangle(v1, v2, v3, true);

    // Test multiple points
    std::vector<Vector3f> test_points = {
        {0.25, 0.25, -1},
        {0.5, 0.5, -1},
        {0.1, 0.1, -1},
        {0.3, 0.2, -1}
    };

    for (const auto& point : test_points) {
        Ray3f ray(point, Vector3f{0, 0, 1});
        auto result_optimized = optimized->intersect(&triangle, ray);
        auto result_original = original->intersect(&triangle, ray);

        if (result_original.hit) {
            EXPECT_TRUE(result_optimized.hit);
            EXPECT_NEAR(result_optimized.u, result_original.u, 1e-5);
            EXPECT_NEAR(result_optimized.v, result_original.v, 1e-5);
        }
    }
}

TEST_F(OptimizedRayTriangleIntersectionTest, LargeTriangle) {
    Vector3f v1{0, 0, 0}, v2{100, 0, 0}, v3{0, 100, 0};
    Triangle3f triangle(v1, v2, v3, true);
    Ray3f ray(Vector3f{50, 50, -10}, Vector3f{0, 0, 1});

    auto result_optimized = optimized->intersect(&triangle, ray);
    auto result_original = original->intersect(&triangle, ray);

    EXPECT_TRUE(result_optimized.hit);
    EXPECT_TRUE(result_original.hit);
    EXPECT_NEAR(result_optimized.t, result_original.t, 1e-3);
    EXPECT_NEAR(result_optimized.u, result_original.u, 1e-5);
    EXPECT_NEAR(result_optimized.v, result_original.v, 1e-5);
}

// Test using the policy mechanism
TEST(OptimizedRayTriangleIntersectionPolicyTest, PolicyMechanism) {
    OptimizedRayTriangleIntersection3f optimized;
    TriangleIntersectionPolicy3f::currentIntersectionPolicy = &optimized;

    Vector3f v1{0, 0, 0}, v2{1, 0, 0}, v3{0, 1, 0};
    Triangle3f triangle(v1, v2, v3, true);
    Ray3f ray(Vector3f{0.5, 0.5, -1}, Vector3f{0, 0, 1});

    auto result = triangle.intersect(ray);

    EXPECT_TRUE(result.hit);
    EXPECT_NEAR(result.t, 1.0f, 1e-5);
    EXPECT_NEAR(result.u, 0.5f, 1e-5);
    EXPECT_NEAR(result.v, 0.5f, 1e-5);
}
