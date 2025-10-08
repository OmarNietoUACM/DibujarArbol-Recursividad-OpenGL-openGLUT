#ifndef VECTOR_H
#define VECTOR_H


class Vector
{
public:
    float x;
    float y;
    float z;

    public:
        Vector();
        Vector(float x, float y, float z);
        virtual ~Vector();
};

#endif // VECTOR_H
