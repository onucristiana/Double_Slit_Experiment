
#include "../math/vector.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>

#define EPSILON 1e-9

static int almost_equal(double a, double b) {
    return fabs(a - b) < EPSILON;
}

void test_vector2_create(void) {
    Vector2 a = vector2_create(3, 4);

    assert(almost_equal(a.x, 3));
    assert(almost_equal(a.y, 4));
}

void test_vector2_add(void) {
    Vector2 a = vector2_create(3, 4);
    Vector2 b = vector2_create(1, 2);

    Vector2 result = vector2_add(a, b);

    assert(almost_equal(result.x, 4));
    assert(almost_equal(result.y, 6));
}

void test_vector2_subtract(void) {
    Vector2 a = vector2_create(3, 4);
    Vector2 b = vector2_create(1, 2);

    Vector2 result = vector2_subtract(a, b);

    assert(almost_equal(result.x, 2));
    assert(almost_equal(result.y, 2));
}

void test_vector2_scale(void) {
    Vector2 a = vector2_create(3, 4);

    Vector2 result = vector2_scale(a, 2);

    assert(almost_equal(result.x, 6));
    assert(almost_equal(result.y, 8));

    result = vector2_scale(a, 0);

    assert(almost_equal(result.x, 0));
    assert(almost_equal(result.y, 0));
}

void test_vector2_dot(void) {
    Vector2 a = vector2_create(3, 4);
    Vector2 b = vector2_create(1, 2);

    assert(almost_equal(vector2_dot(a, b), 11));

    Vector2 c = vector2_create(-4, 3);

    assert(almost_equal(vector2_dot(a, c), 0));
}

void test_vector2_length(void) {
    Vector2 a = vector2_create(3, 4);

    assert(almost_equal(vector2_length(a), 5));

    Vector2 zero = vector2_create(0, 0);

    assert(almost_equal(vector2_length(zero), 0));
}

void test_vector2_distance(void) {
    Vector2 a = vector2_create(3, 4);
    Vector2 b = vector2_create(0, 0);

    assert(almost_equal(vector2_distance(a, b), 5));
    assert(almost_equal(vector2_distance(a, a), 0));
    assert(almost_equal(vector2_distance(a, b),
                        vector2_distance(b, a)));
}

void test_vector2_normalize(void) {
    Vector2 a = vector2_create(3, 4);

    Vector2 result = vector2_normalize(a);

    assert(almost_equal(result.x, 0.6));
    assert(almost_equal(result.y, 0.8));
    assert(almost_equal(vector2_length(result), 1));
}

void test_vector2_normalize_zero(void) {
    Vector2 a = vector2_create(0, 0);

    Vector2 result = vector2_normalize(a);

    assert(almost_equal(result.x, 0));
    assert(almost_equal(result.y, 0));
}

void run_vector_tests(void) {
    test_vector2_create();
    test_vector2_add();
    test_vector2_subtract();
    test_vector2_scale();
    test_vector2_dot();
    test_vector2_length();
    test_vector2_distance();
    test_vector2_normalize();
    test_vector2_normalize_zero();

    printf("All vector tests passed!\n");
}
