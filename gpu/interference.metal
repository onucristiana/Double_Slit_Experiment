
#include <metal_stdlib>
using namespace metal;

struct GPUParameters {
    uint width;
    uint height;

    float wavelength_mm;
    float slit_distance_mm;
    float screen_distance_mm;
    float screen_height_mm;
    float amplitude;
};

kernel void calculate_interference(
    device float *output [[buffer(0)]],
    constant GPUParameters &params [[buffer(1)]],
    uint2 id [[thread_position_in_grid]]
) {
    if (id.x >= params.width ||
        id.y >= params.height) {
        return;
    }

    float y = (
        ((float)id.y + 0.5f) /
        (float)params.height - 0.5f
    ) * params.screen_height_mm;

    float half_gap = params.slit_distance_mm * 0.5f;

    float dy1 = y - half_gap;
    float dy2 = y + half_gap;

    float L = params.screen_distance_mm;

    float r1 = sqrt(L * L + dy1 * dy1);
    float r2 = sqrt(L * L + dy2 * dy2);

    /*
     * Stable path difference:
     * r2 - r1 = (r2^2 - r1^2) / (r2 + r1)
     */
    float path_difference =
        (dy2 * dy2 - dy1 * dy1) / (r1 + r2);

    float phase_difference =
        6.283185307179586f *
        path_difference / params.wavelength_mm;

    float amplitude_squared =
        params.amplitude * params.amplitude;

    float intensity =
        2.0f * amplitude_squared *
        (1.0f + cos(phase_difference));

    uint index = id.y * params.width + id.x;

    output[index] = max(intensity, 0.0f);
}
