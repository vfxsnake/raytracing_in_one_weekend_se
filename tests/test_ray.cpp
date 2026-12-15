#include <catch2/catch_test_macros.hpp>

#include <type_traits>

#include "tracer/Ray.h"

// One TEST_CASE per item of the Chapter 4 Ray checklist, numbered to match it.
// Run one item:   ./test_ray "05*"      Run all:   ./test_ray
//
// All inputs are small integers and powers of two: nothing rounds, so every check is exact.

namespace
{
void checkExact(const Vec3& v, double x, double y, double z)
{
    CHECK(v.x == x);
    CHECK(v.y == y);
    CHECK(v.z == z);
}
} // namespace

// ---------------------------------------------------------------- type

TEST_CASE("01 Ray is an aggregate", "[ray]")
{
    STATIC_CHECK(std::is_aggregate_v<Ray>);
}

TEST_CASE("02 public origin (Point3) and direction (Vec3)", "[ray]")
{
    STATIC_CHECK(std::is_same_v<decltype(Ray::origin), Point3>);
    STATIC_CHECK(std::is_same_v<decltype(Ray::direction), Vec3>);

    Ray r;
    r.origin = Point3(1.0, 2.0, 3.0);
    r.direction = Vec3(4.0, 5.0, 6.0);
    checkExact(r.origin, 1.0, 2.0, 3.0);
    checkExact(r.direction, 4.0, 5.0, 6.0);
}

TEST_CASE("03 empty braces give a zero origin and a zero direction", "[ray]")
{
    const Ray r{};
    checkExact(r.origin, 0.0, 0.0, 0.0);
    checkExact(r.direction, 0.0, 0.0, 0.0);
}

TEST_CASE("04 brace initialisation sets origin, then direction", "[ray]")
{
    const Ray r{Point3(1.0, 2.0, 3.0), Vec3(4.0, 5.0, 6.0)};
    checkExact(r.origin, 1.0, 2.0, 3.0);
    checkExact(r.direction, 4.0, 5.0, 6.0);
}

TEST_CASE("05 direction is stored as given, not normalised", "[ray]")
{
    const Ray r{Point3(0.0, 0.0, 0.0), Vec3(0.0, 0.0, -4.0)};
    checkExact(r.direction, 0.0, 0.0, -4.0);
}

// ---------------------------------------------------------------- positionAt(t)
// Called on const rays throughout: positionAt() must not modify the ray.

TEST_CASE("06 positionAt(0) is the origin", "[ray]")
{
    const Ray r{Point3(1.0, 2.0, 3.0), Vec3(4.0, 5.0, 6.0)};
    checkExact(r.positionAt(0.0), 1.0, 2.0, 3.0);
}

TEST_CASE("07 positionAt(1) is origin + direction", "[ray]")
{
    const Ray r{Point3(1.0, 2.0, 3.0), Vec3(4.0, 5.0, 6.0)};
    checkExact(r.positionAt(1.0), 5.0, 7.0, 9.0);
}

TEST_CASE("08 positionAt(t) moves t direction-lengths, not t units", "[ray]")
{
    const Ray r{Point3(1.0, 0.0, 0.0), Vec3(0.0, 0.0, -2.0)};
    checkExact(r.positionAt(0.5), 1.0, 0.0, -1.0);
    checkExact(r.positionAt(3.0), 1.0, 0.0, -6.0);
}

TEST_CASE("09 negative t lands behind the origin", "[ray]")
{
    const Ray r{Point3(1.0, 2.0, 3.0), Vec3(0.0, 1.0, 0.0)};
    checkExact(r.positionAt(-2.0), 1.0, 0.0, 3.0);
}
