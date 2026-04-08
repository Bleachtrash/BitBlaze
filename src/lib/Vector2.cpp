#include <Mine/Structs.hpp>
#include <cmath>

Vector2::Vector2(float x, float y)
{
    this->x = x;
    this->y = y;
}
Vector2::Vector2() : Vector2(0, 0){}

float Vector2::Magnitude()
{
    return sqrt(x*x + y*y);
}
Vector2 Vector2::Normalized()
{
    float magnitude = this->Magnitude();
    if(magnitude == 0)
        return Vector2();
    return Vector2(x/magnitude, y/magnitude);
}

Vector2 Vector2::operator +(const Vector2 b)
{
    return Vector2(this->x+b.x, this->y+b.y);
}
Vector2 Vector2::operator -(const Vector2 b)
{
    return Vector2(this->x-b.x, this->y-b.y);
}
void Vector2::operator +=(const Vector2 b)
{
    *this = *this+b;
}
void Vector2::operator -=(const Vector2 b)
{
    *this = *this-b;
}
Vector2 Vector2::operator *(const float b)
{
    return Vector2(this->x*b, this->y*b);
}
Vector2 Vector2::operator /(const float b)
{
    return Vector2(this->x/b, this->y/b);
}