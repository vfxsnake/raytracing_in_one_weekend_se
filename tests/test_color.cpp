#include <catch2/catch_test_macros.hpp>

#include <type_traits>

#include "framebuffer/Color.h"

// One TEST_CASE per item of the Chapter 3 conversion checklist, numbered to match it.
// Run one item:   ./test_color "03*"      Run all:   ./test_color

namespace
{
// Compared as int so a failure prints a number, not a raw byte character.
void checkBytes(const RGBA_8& p, int r, int g, int b, int a)
{
    CHECK(static_cast<int>(p.r) == r);
    CHECK(static_cast<int>(p.g) == g);
    CHECK(static_cast<int>(p.b) == b);
    CHECK(static_cast<int>(p.a) == a);
}
} // namespace

TEST_CASE("01 Color is an alias of Vec3", "[color]")
{
    STATIC_REQUIRE(std::is_same_v<Color, Vec3>);
}

TEST_CASE("02 black maps to 0", "[color]")
{
    checkBytes(RGBA_8::fromColor(Color(0.0, 0.0, 0.0)), 0, 0, 0, 255);
}

TEST_CASE("03 white maps to 255", "[color]")
{
    checkBytes(RGBA_8::fromColor(Color(1.0, 1.0, 1.0)), 255, 255, 255, 255);
}

TEST_CASE("04 mid grey truncates to 127", "[color]")
{
    checkBytes(RGBA_8::fromColor(Color(0.5)), 127, 127, 127, 255);
}

TEST_CASE("05 channels map independently and in order", "[color]")
{
    checkBytes(RGBA_8::fromColor(Color(1.0, 0.0, 0.0)), 255, 0, 0, 255);
    checkBytes(RGBA_8::fromColor(Color(0.0, 1.0, 0.0)), 0, 255, 0, 255);
    checkBytes(RGBA_8::fromColor(Color(0.0, 0.0, 1.0)), 0, 0, 255, 255);
    checkBytes(RGBA_8::fromColor(Color(0.25, 0.5, 0.75)), 63, 127, 191, 255);
}

TEST_CASE("06 alpha is always opaque", "[color]")
{
    CHECK(static_cast<int>(RGBA_8::fromColor(Color(0.0)).a) == 255);
    CHECK(static_cast<int>(RGBA_8::fromColor(Color(0.3, 0.6, 0.9)).a) == 255);
}
