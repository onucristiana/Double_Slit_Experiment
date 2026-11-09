
#ifndef VECTOR_H
#define VECTOR_H

typedef struct {
    double x;
    double y;
} Vector2;


//Creates a 2D vector.
//:return: the created vector.
Vector2 vector2_create(double x, double y);


//Adds two 2D vectors.
Vector2 vector2_add(Vector2 a, Vector2 b);


//Subtracts two 2D vectors.
Vector2 vector2_subtract(Vector2 a, Vector2 b);


//Multiplies a vector by a scalar.
Vector2 vector2_scale(Vector2 a, double scalar);


//Calculates the dot product of two vectors..
double vector2_dot(Vector2 a, Vector2 b);


//Calculates the length of a vector.
double vector2_length(Vector2 a);


//Calculates the distance between two points.
double vector2_distance(Vector2 a, Vector2 b);


// Normalizes a vector to length 1.
// :return: the unit vector, or zero vector if the input vector has zero length.
Vector2 vector2_normalize(Vector2 a);

#endif
