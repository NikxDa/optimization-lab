#include <gtest/gtest.h>
#include "moller_trumbore_intersection.h"
#include "optimized_ray_triangle_intersection.h"
#include "geometry.h"
#include <iostream>

using namespace geom;

class MollerTrumboreIntersectionTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Set up the Möller-Trumbore policy
        moller_trumbore = new MollerTrumboreIntersection3f();
        optimized = new OptimizedRayTriangleIntersection3f();
        original = new TriangleIntersectionPolicy3f();
    }

    void TearDown() override {
        delete moller_trumbore;
        delete optimized;
        delete original;
    }

    MollerTrumboreIntersection3f* moller_trumbore;
    OptimizedRayTriangleIntersection3f* optimized;
    TriangleIntersectionPolicy3f* original;
};

TEST_F(MollerTrumboreIntersectionTest, BasicIntersection) {
    Vector3f v1{0, 0, 0}, v2{1, 0, 0}, v3{0, 1, 0};
    Triangle3f triangle(v1, v2, v3, true);
    Ray3f ray(Vector3f{0.5, 0.5, -1}, Vector3f{0, 0, 1});

    auto result_moller = moller_trumbore->intersect(&triangle, ray);
    auto result_original = original->intersect(&triangle, ray);

    EXPECT_TRUE(result_moller.hit);
    EXPECT_TRUE(result_original.hit);
    EXPECT_NEAR(result_moller.t, result_original.t, 1e-5);
    EXPECT_NEAR(result_moller.normal[0], result_original.normal[0], 1e-5);
    EXPECT_NEAR(result_moller.normal[1], result_original.normal[1], 1e-5);
    EXPECT_NEAR(result_moller.normal[2], result_original.normal[2], 1e-5);
    EXPECT_NEAR(result_moller.u, result_original.u, 1e-5);
    EXPECT_NEAR(result_moller.v, result_original.v, 1e-5);
}

TEST_F(MollerTrumboreIntersectionTest, NoIntersection) {
    Vector3f v1{0, 0, 0}, v2{1, 0, 0}, v3{0, 1, 0};
    Triangle3f triangle(v1, v2, v3, true);
    Ray3f ray(Vector3f{2, 2, 0}, Vector3f{0, 0, 1});

    auto result_moller = moller_trumbore->intersect(&triangle, ray);
    auto result_original = original->intersect(&triangle, ray);

    EXPECT_FALSE(result_moller.hit);
    EXPECT_FALSE(result_original.hit);
}

TEST_F(MollerTrumboreIntersectionTest, EarlyTerminationWithMinT) {
    Vector3f v1{0, 0, 0}, v2{1, 0, 0}, v3{0, 1, 0};
    Triangle3f triangle(v1, v2, v3, true);
    Ray3f ray(Vector3f{0.5, 0.5, -1}, Vector3f{0, 0, 1});

    // Test with min_t that should reject the intersection
    float min_t = 0.5f; // t would be 1.0, so this should be rejected
    auto result_moller = moller_trumbore->intersect(&triangle, ray, min_t);

    EXPECT_FALSE(result_moller.hit);

    // Test with min_t that should accept the intersection
    min_t = 1.5f; // t would be 1.0, so this should be accepted
    result_moller = moller_trumbore->intersect(&triangle, ray, min_t);

    EXPECT_TRUE(result_moller.hit);
    EXPECT_NEAR(result_moller.t, 1.0f, 1e-5);
}

TEST_F(MollerTrumboreIntersectionTest, CornerIntersection) {
    Vector3f v1{0, 0, 0}, v2{1, 0, 0}, v3{0, 1, 0};
    Triangle3f triangle(v1, v2, v3, true);
    Ray3f ray(Vector3f{0.0, 0.0, -1}, Vector3f{0, 0, 1});

    auto result_moller = moller_trumbore->intersect(&triangle, ray);
    auto result_original = original->intersect(&triangle, ray);

    EXPECT_TRUE(result_moller.hit);
    EXPECT_TRUE(result_original.hit);
    EXPECT_NEAR(result_moller.t, result_original.t, 1e-5);
    EXPECT_NEAR(result_moller.u, result_original.u, 1e-5);
    EXPECT_NEAR(result_moller.v, result_original.v, 1e-5);
}

TEST_F(MollerTrumboreIntersectionTest, EdgeIntersection) {
    Vector3f v1{0, 0, 0}, v2{1, 0, 0}, v3{0, 1, 0};
    Triangle3f triangle(v1, v2, v3, true);
    Ray3f ray(Vector3f{0.5, 0.0, -1}, Vector3f{0, 0, 1});

    auto result_moller = moller_trumbore->intersect(&triangle, ray);
    auto result_original = original->intersect(&triangle, ray);

    EXPECT_TRUE(result_moller.hit);
    EXPECT_TRUE(result_original.hit);
    EXPECT_NEAR(result_moller.t, result_original.t, 1e-5);
    EXPECT_NEAR(result_moller.u, result_original.u, 1e-5);
    EXPECT_NEAR(result_moller.v, result_original.v, 1e-5);
}

TEST_F(MollerTrumboreIntersectionTest, NegativeT) {
    Vector3f v1{0, 0, 0}, v2{1, 0, 0}, v3{0, 1, 0};
    Triangle3f triangle(v1, v2, v3, true);
    // Ray pointing away from triangle
    Ray3f ray(Vector3f{0.5, 0.5, -1}, Vector3f{0, 0, -1});

    auto result_moller = moller_trumbore->intersect(&triangle, ray);
    auto result_original = original->intersect(&triangle, ray);

    EXPECT_FALSE(result_moller.hit);
    EXPECT_FALSE(result_original.hit);
}

TEST_F(MollerTrumboreIntersectionTest, ParallelRay) {
    Vector3f v1{0, 0, 0}, v2{1, 0, 0}, v3{0, 1, 0};
    Triangle3f triangle(v1, v2, v3, true);
    // Ray parallel to triangle plane
    Ray3f ray(Vector3f{0.5, 0.5, 0}, Vector3f{1, 0, 0});

    auto result_moller = moller_trumbore->intersect(&triangle, ray);
    auto result_original = original->intersect(&triangle, ray);

    EXPECT_FALSE(result_moller.hit);
    EXPECT_FALSE(result_original.hit);
}

TEST_F(MollerTrumboreIntersectionTest, NormalDirection) {
    Vector3f v1{0, 0, 0}, v2{1, 0, 0}, v3{0, 1, 0};
    Triangle3f triangle(v1, v2, v3, true);
    Ray3f ray(Vector3f{0.25, 0.25, -1}, Vector3f{0, 0, 1});

    auto result_moller = moller_trumbore->intersect(&triangle, ray);

    EXPECT_TRUE(result_moller.hit);
    EXPECT_NEAR(result_moller.normal[0], 0.0f, 1e-5);
    EXPECT_NEAR(result_moller.normal[1], 0.0f, 1e-5);
    EXPECT_NEAR(result_moller.normal[2], 1.0f, 1e-5);
}

// CRITICAL TEST: Verify u,v parameters match the original implementation's vertex ordering
TEST_F(MollerTrumboreIntersectionTest, UVParametersMatchOriginal) {
    Vector3f v1{0, 0, 0}, v2{1, 0, 0}, v3{0, 1, 0};
    Triangle3f triangle(v1, v2, v3, true);

    // Test multiple points to ensure u,v match across the entire triangle
    std::vector<Vector3f> test_points = {
        {0.25, 0.25, -1},
        {0.5, 0.5, -1},
        {0.1, 0.1, -1},
        {0.3, 0.2, -1},
        {0.6, 0.1, -1},
        {0.2, 0.6, -1},
        {0.0, 0.0, -1},  // Corner v0
        {1.0, 0.0, -1},  // Corner v1
        {0.0, 1.0, -1}   // Corner v2
    };

    for (const auto& point : test_points) {
        Ray3f ray(point, Vector3f{0, 0, 1});
        auto result_moller = moller_trumbore->intersect(&triangle, ray);
        auto result_original = original->intersect(&triangle, ray);

        if (result_original.hit) {
            EXPECT_TRUE(result_moller.hit) << "Point: " << point[0] << ", " << point[1];
            EXPECT_NEAR(result_moller.u, result_original.u, 1e-5)
                << "u mismatch at point: " << point[0] << ", " << point[1];
            EXPECT_NEAR(result_moller.v, result_original.v, 1e-5)
                << "v mismatch at point: " << point[0] << ", " << point[1];
        }
    }
}

// Test to verify u,v correspond to the correct vertices
TEST_F(MollerTrumboreIntersectionTest, UVCorrespondToCorrectVertices) {
    Vector3f v0{0, 0, 0}, v1{1, 0, 0}, v2{0, 1, 0};
    Triangle3f triangle(v0, v1, v2, true);

    // Ray hitting near v0 (should have u≈0, v≈0)
    Ray3f ray_v0(Vector3f{0.05, 0.05, -1}, Vector3f{0, 0, 1});
    auto result_v0 = moller_trumbore->intersect(&triangle, ray_v0);
    EXPECT_TRUE(result_v0.hit);
    EXPECT_NEAR(result_v0.u, 0.05, 1e-3);
    EXPECT_NEAR(result_v0.v, 0.05, 1e-3);

    // Ray hitting near v1 (should have u≈1, v≈0)
    Ray3f ray_v1(Vector3f{0.95, 0.05, -1}, Vector3f{0, 0, 1});
    auto result_v1 = moller_trumbore->intersect(&triangle, ray_v1);
    EXPECT_TRUE(result_v1.hit);
    EXPECT_NEAR(result_v1.u, 0.95, 1e-3);
    EXPECT_NEAR(result_v1.v, 0.05, 1e-3);

    // Ray hitting near v2 (should have u≈0, v≈1)
    Ray3f ray_v2(Vector3f{0.05, 0.95, -1}, Vector3f{0, 0, 1});
    auto result_v2 = moller_trumbore->intersect(&triangle, ray_v2);
    EXPECT_TRUE(result_v2.hit);
    EXPECT_NEAR(result_v2.u, 0.05, 1e-3);
    EXPECT_NEAR(result_v2.v, 0.95, 1e-3);
}

TEST_F(MollerTrumboreIntersectionTest, CompareWithOptimizedVersion) {
    Vector3f v1{0, 0, 0}, v2{1, 0, 0}, v3{0, 1, 0};
    Triangle3f triangle(v1, v2, v3, true);

    std::vector<Vector3f> test_points = {
        {0.25, 0.25, -1},
        {0.5, 0.5, -1},
        {0.1, 0.1, -1},
        {0.3, 0.2, -1}
    };

    for (const auto& point : test_points) {
        Ray3f ray(point, Vector3f{0, 0, 1});
        auto result_moller = moller_trumbore->intersect(&triangle, ray);
        auto result_optimized = optimized->intersect(&triangle, ray);

        EXPECT_EQ(result_moller.hit, result_optimized.hit);
        if (result_moller.hit) {
            EXPECT_NEAR(result_moller.t, result_optimized.t, 1e-5);
            EXPECT_NEAR(result_moller.u, result_optimized.u, 1e-5);
            EXPECT_NEAR(result_moller.v, result_optimized.v, 1e-5);
        }
    }
}

TEST_F(MollerTrumboreIntersectionTest, LargeTriangle) {
    Vector3f v1{0, 0, 0}, v2{100, 0, 0}, v3{0, 100, 0};
    Triangle3f triangle(v1, v2, v3, true);
    Ray3f ray(Vector3f{50, 50, -10}, Vector3f{0, 0, 1});

    auto result_moller = moller_trumbore->intersect(&triangle, ray);
    auto result_original = original->intersect(&triangle, ray);

    EXPECT_TRUE(result_moller.hit);
    EXPECT_TRUE(result_original.hit);
    EXPECT_NEAR(result_moller.t, result_original.t, 1e-3);
    EXPECT_NEAR(result_moller.u, result_original.u, 1e-5);
    EXPECT_NEAR(result_moller.v, result_original.v, 1e-5);
}

// Test using the policy mechanism
TEST(MollerTrumboreIntersectionPolicyTest, PolicyMechanism) {
    MollerTrumboreIntersection3f moller_trumbore;
    TriangleIntersectionPolicy3f::currentIntersectionPolicy = &moller_trumbore;

    Vector3f v1{0, 0, 0}, v2{1, 0, 0}, v3{0, 1, 0};
    Triangle3f triangle(v1, v2, v3, true);
    Ray3f ray(Vector3f{0.5, 0.5, -1}, Vector3f{0, 0, 1});

    auto result = triangle.intersect(ray);

    EXPECT_TRUE(result.hit);
    EXPECT_NEAR(result.t, 1.0f, 1e-5);
    EXPECT_NEAR(result.u, 0.5f, 1e-5);
    EXPECT_NEAR(result.v, 0.5f, 1e-5);
}
