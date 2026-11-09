
#include "vector.h"
#include <math.h>

Vector2 vector2_create(double x, double y) {
    Vector2 result = {x, y};
    return result;
}

Vector2 vector2_add(Vector2 a, Vector2 b) {
    return vector2_create(
        a.x + b.x,
        a.y + b.y
    );
}

Vector2 vector2_subtract(Vector2 a, Vector2 b) {
    return vector2_create(
        a.x - b.x,
        a.y - b.y
    );
}

Vector2 vector2_scale(Vector2 a, double scalar) {
    return vector2_create(
        a.x * scalar,
        a.y * scalar
    );
}

double vector2_dot(Vector2 a, Vector2 b) {
    return a.x * b.x + a.y * b.y;
}

double vector2_length(Vector2 a) {
    return hypot(a.x, a.y);
}

double vector2_distance(Vector2 a, Vector2 b) {
    return vector2_length(vector2_subtract(a, b));
}

Vector2 vector2_normalize(Vector2 a) {
    double length = vector2_length(a);

    if (length == 0.0) {
        return vector2_create(0, 0);
    }

    return vector2_scale(a, 1.0 / length);
}
