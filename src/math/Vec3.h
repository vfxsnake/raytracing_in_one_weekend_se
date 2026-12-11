#pragma once

#include <cmath>
#include <ostream>

struct Vec3
{
    double x = 0.0;
    double y = 0.0;
    double z = 0.0;

    Vec3() = default;

    Vec3(double x_value, double y_value, double z_value)
    {
        x = x_value;
        y = y_value;
        z = z_value;
    }

    explicit Vec3(double value)
    {
        x = value;
        y = value;
        z = value;
    }

    Vec3 operator -() const
    {
        return {-x, -y, -z};
    }

    Vec3& operator +=(Vec3 a)
    {
        x += a.x;
        y += a.y;
        z += a.z;
        return *this;
    }

    Vec3& operator *=(double a)
    {
        x *= a;
        y *= a;
        z *= a;
        return *this;
    }

    Vec3& operator /=(double a)
    {
        x /= a;
        y /= a;
        z /= a;
        return *this;
    }

    double lengthSquared() const
    {
        return (x * x) + (y * y) + (z * z);
    }

    double length() const
    {
        return std::sqrt(this->lengthSquared());
    }

    static double dot(const Vec3& a, const Vec3& b)
    {
        return (a.x * b.x) + (a.y * b.y) + (a.z * b.z);
    }

    static Vec3 cross(const Vec3& a, const Vec3& b)
    {
        return {
            (a.y * b.z) - (a.z * b.y),
            (a.z * b.x) - (a.x * b.z),
            (a.x * b.y) - (a.y * b.x) 
        };
    }

    static Vec3 unitVector(const Vec3& a)
    {
        double length = a.length();
        return { a.x / length, a.y / length, a.z / length};
    }
};


using Point3 = Vec3;

// Operator overloads
inline std::ostream& operator <<(std::ostream& os, const Vec3& a)
{
    return os << "(" << a.x << ", " << a.y << ", " << a.z << ")";  
}

inline Vec3 operator +(const Vec3& a, const Vec3& b)
{
    return {a.x + b.x, a.y + b.y, a.z + b.z};
}

inline Vec3 operator -(const Vec3& a, const Vec3& b)
{
    return {a.x - b.x, a.y - b.y, a.z - b.z};
}

inline Vec3 operator *(const Vec3& a, const Vec3& b)
{
    return {a.x * b.x, a.y * b.y, a.z * b.z};
}

inline Vec3 operator *(double a, const Vec3& b)
{
    return {b.x * a, b.y * a, b.z *a};
}

inline Vec3 operator *(const Vec3& a, double b)
{
    return {a.x * b, a.y * b, a.z * b};
}

inline Vec3 operator /(const Vec3& a, double b)
{
    return {a.x / b, a.y / b, a.z / b};
}