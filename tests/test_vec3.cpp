#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include <cmath>
#include <sstream>
#include <type_traits>

#include "math/Vec3.h"

// One TEST_CASE per item of the Chapter 3 checklist, numbered to match it.
// Run one item:   ./test_vec3 "07*"      Run all:   ./test_vec3

using Catch::Matchers::WithinAbs;

namespace
{
constexpr double TOLERANCE = 1e-12;

// Exact: inputs are small integers combined with + - *, nothing rounds.
void checkExact(const Vec3& v, double x, double y, double z)
{
    CHECK(v.x == x);
    CHECK(v.y == y);
    CHECK(v.z == z);
}

// Near: a division by a non-power-of-two or a sqrt rounds somewhere.
void checkNear(const Vec3& v, double x, double y, double z)
{
    CHECK_THAT(v.x, WithinAbs(x, TOLERANCE));
    CHECK_THAT(v.y, WithinAbs(y, TOLERANCE));
    CHECK_THAT(v.z, WithinAbs(z, TOLERANCE));
}
} // namespace

// ---------------------------------------------------------------- type

TEST_CASE("01 default constructor is zero", "[vec3]")
{
    const Vec3 v;
    checkExact(v, 0.0, 0.0, 0.0);
}

TEST_CASE("02 constructor stores components in order", "[vec3]")
{
    const Vec3 v(1.0, 2.0, 3.0);
    checkExact(v, 1.0, 2.0, 3.0);
}

TEST_CASE("03 single-value constructor splats and is explicit", "[vec3]")
{
    const Vec3 v(0.5);
    checkExact(v, 0.5, 0.5, 0.5);
    REQUIRE_FALSE(std::is_convertible_v<double, Vec3>); // `Vec3 v = 0.5;` and `v + 0.5` must not compile
}

TEST_CASE("04 x y z are read and written directly", "[vec3]")
{
    Vec3 v(1.0, -2.0, 3.5);
    REQUIRE(v.x == 1.0);
    REQUIRE(v.y == -2.0);
    REQUIRE(v.z == 3.5);

    v.x = 7.0;
    v.y = 8.0;
    v.z = 9.0;
    checkExact(v, 7.0, 8.0, 9.0);
}

TEST_CASE("05 unary minus negates every component", "[vec3]")
{
    const Vec3 v(1.0, -2.0, 3.0);
    checkExact(-v, -1.0, 2.0, -3.0);
    checkExact(v, 1.0, -2.0, 3.0); // operand untouched
}

TEST_CASE("06 operator+= adds in place and returns *this", "[vec3]")
{
    Vec3 v(1.0, 2.0, 3.0);
    const Vec3 offset(4.0, 5.0, 6.0);
    Vec3& result = (v += offset);
    checkExact(v, 5.0, 7.0, 9.0);
    REQUIRE(&result == &v);
}

TEST_CASE("07 operator*= scales in place and returns *this", "[vec3]")
{
    Vec3 v(1.0, -2.0, 3.0);
    Vec3& result = (v *= 2.0);
    checkExact(v, 2.0, -4.0, 6.0);
    REQUIRE(&result == &v);
}

TEST_CASE("08 operator/= divides in place and returns *this", "[vec3]")
{
    Vec3 v(1.0, 2.0, 3.0);
    Vec3& result = (v /= 10.0);
    checkNear(v, 0.1, 0.2, 0.3); // 1/10 is not representable
    REQUIRE(&result == &v);
}

TEST_CASE("09 length is the euclidean norm", "[vec3]")
{
    REQUIRE(Vec3(3.0, 4.0, 0.0).length() == 5.0); // perfect square: exact
    REQUIRE(Vec3().length() == 0.0);
    REQUIRE_THAT(Vec3(1.0, 1.0, 1.0).length(), WithinAbs(1.7320508075688772, TOLERANCE));
}

TEST_CASE("10 lengthSquared is the sum of squares", "[vec3]")
{
    REQUIRE(Vec3(1.0, 2.0, 3.0).lengthSquared() == 14.0);
    REQUIRE(Vec3(-1.0, -2.0, -3.0).lengthSquared() == 14.0);
    REQUIRE(Vec3().lengthSquared() == 0.0);
}

TEST_CASE("11 Point3 is an alias of Vec3", "[vec3]")
{
    REQUIRE(std::is_same_v<Point3, Vec3>);
}

// ----------------------------------------- free operators / static functions

TEST_CASE("12 operator<< prints components separated by spaces", "[vec3]")
{
    std::ostringstream out;
    out << Vec3(1.0, 2.5, -3.0);
    REQUIRE(out.str() == "1 2.5 -3");
}

TEST_CASE("13 operator+ adds component-wise", "[vec3]")
{
    const Vec3 a(1.0, 2.0, 3.0);
    const Vec3 b(4.0, 5.0, 6.0);
    checkExact(a + b, 5.0, 7.0, 9.0);
    checkExact(a, 1.0, 2.0, 3.0); // operands untouched
    checkExact(b, 4.0, 5.0, 6.0);
}

TEST_CASE("14 operator- subtracts component-wise", "[vec3]")
{
    const Vec3 a(1.0, 2.0, 3.0);
    const Vec3 b(4.0, 6.0, 8.0);
    checkExact(b - a, 3.0, 4.0, 5.0);
    checkExact(a - b, -3.0, -4.0, -5.0); // order matters
}

TEST_CASE("15 operator* vector * vector is component-wise", "[vec3]")
{
    const Vec3 a(1.0, 2.0, 3.0);
    const Vec3 b(4.0, 5.0, 6.0);
    checkExact(a * b, 4.0, 10.0, 18.0);
}

TEST_CASE("16 operator* scalar * vector scales", "[vec3]")
{
    const Vec3 v(1.0, -2.0, 3.0);
    checkExact(2.0 * v, 2.0, -4.0, 6.0);
}

TEST_CASE("17 operator* vector * scalar scales", "[vec3]")
{
    const Vec3 v(1.0, -2.0, 3.0);
    checkExact(v * 2.0, 2.0, -4.0, 6.0);
}

TEST_CASE("18 operator/ vector / scalar divides", "[vec3]")
{
    const Vec3 v(1.0, 2.0, 3.0);
    checkNear(v / 10.0, 0.1, 0.2, 0.3);
    checkExact(v, 1.0, 2.0, 3.0); // operand untouched
}

TEST_CASE("19 dot is the sum of component products", "[vec3]")
{
    const Vec3 a(1.0, 2.0, 3.0);
    const Vec3 b(4.0, 5.0, 6.0);
    REQUIRE(Vec3::dot(a, b) == 32.0);
    REQUIRE(Vec3::dot(b, a) == 32.0);                                      // symmetric
    REQUIRE(Vec3::dot(Vec3(1.0, 0.0, 0.0), Vec3(0.0, 1.0, 0.0)) == 0.0);   // perpendicular
    REQUIRE(Vec3::dot(Vec3(1.0, 0.0, 0.0), Vec3(-1.0, 0.0, 0.0)) == -1.0); // opposite
}

TEST_CASE("20 cross follows the right-hand rule", "[vec3]")
{
    const Vec3 x_axis(1.0, 0.0, 0.0);
    const Vec3 y_axis(0.0, 1.0, 0.0);
    const Vec3 z_axis(0.0, 0.0, 1.0);
    checkExact(Vec3::cross(x_axis, y_axis), 0.0, 0.0, 1.0);
    checkExact(Vec3::cross(y_axis, z_axis), 1.0, 0.0, 0.0);
    checkExact(Vec3::cross(z_axis, x_axis), 0.0, 1.0, 0.0);

    const Vec3 a(1.0, 2.0, 3.0);
    const Vec3 b(4.0, 5.0, 6.0);
    checkExact(Vec3::cross(a, b), -3.0, 6.0, -3.0);
    checkExact(Vec3::cross(b, a), 3.0, -6.0, 3.0); // anti-commutative
}

TEST_CASE("21 unitVector has length 1 and the same direction", "[vec3]")
{
    const Vec3 v(3.0, 4.0, 0.0);
    checkNear(Vec3::unitVector(v), 0.6, 0.8, 0.0);
    checkExact(v, 3.0, 4.0, 0.0); // operand untouched

    const Vec3 u = Vec3::unitVector(Vec3(1.0, 2.0, 3.0));
    const double length = std::sqrt(u.x * u.x + u.y * u.y + u.z * u.z);
    REQUIRE_THAT(length, WithinAbs(1.0, TOLERANCE));
}
