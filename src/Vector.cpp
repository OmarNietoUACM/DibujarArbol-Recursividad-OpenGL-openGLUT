#include "Vector.h"

Vector::Vector()
{
    x = 0;
    y = 0;
    z = 0;
    //ctor
}


Vector::Vector(float x, float y, float z)
{
    this->x = x;
    this->y = y;
    this->z = z;
    //ctor
}
Vector::~Vector()
{
    //dtor
}
