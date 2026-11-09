
#import <Foundation/Foundation.h>
#import <Metal/Metal.h>

#include "metal_simulation.h"

#include <math.h>
#include <stdint.h>
#include <stdlib.h>

typedef struct {
    uint32_t width;
    uint32_t height;

    float wavelength_mm;
    float slit_distance_mm;
    float screen_distance_mm;
    float screen_height_mm;
    float amplitude;
} GPUParameters;

int metal_simulation_calculate(Simulation *simulation) {
    if (simulation == NULL ||
        simulation->intensity == NULL ||
        simulation->width <= 0 ||
        simulation->height <= 0) {
        return 0;
    }

    if (!isfinite(simulation->wavelength) ||
        simulation->wavelength <= 0.0 ||
        !isfinite(simulation->slit_distance) ||
        simulation->slit_distance <= 0.0 ||
        !isfinite(simulation->screen_distance) ||
        simulation->screen_distance <= 0.0 ||
        !isfinite(simulation->screen_height) ||
        simulation->screen_height <= 0.0 ||
        !isfinite(simulation->amplitude) ||
        simulation->amplitude < 0.0) {
        return 0;
    }

    @autoreleasepool {
        id<MTLDevice> device = MTLCreateSystemDefaultDevice();

        if (device == nil) {
            NSLog(@"Metal device unavailable");
            return 0;
        }

        NSError *error = nil;

        NSString *sourcePath =
            @"gpu/interference.metal";

        NSString *source = [NSString
            stringWithContentsOfFile:sourcePath
            encoding:NSUTF8StringEncoding
            error:&error
        ];

        if (source == nil) {
            NSLog(@"Shader loading failed: %@", error);
            return 0;
        }

        id<MTLLibrary> library =
            [device newLibraryWithSource:source
                                 options:nil
                                   error:&error];

        if (library == nil) {
            NSLog(@"Shader compilation failed: %@", error);
            return 0;
        }

        id<MTLFunction> function =
            [library newFunctionWithName:
                @"calculate_interference"];

        if (function == nil) {
            NSLog(@"Compute function not found");
            return 0;
        }

        id<MTLComputePipelineState> pipeline =
            [device newComputePipelineStateWithFunction:function
                                                   error:&error];

        if (pipeline == nil) {
            NSLog(@"Pipeline creation failed: %@", error);
            return 0;
        }

        size_t width = (size_t)simulation->width;
        size_t height = (size_t)simulation->height;

        if (width > SIZE_MAX / height) return 0;

        size_t count = width * height;

        if (count > SIZE_MAX / sizeof(float)) return 0;

        size_t bufferSize = count * sizeof(float);

        id<MTLBuffer> outputBuffer =
            [device newBufferWithLength:bufferSize
                                options:MTLResourceStorageModeShared];

        if (outputBuffer == nil) {
            NSLog(@"GPU buffer allocation failed");
            return 0;
        }

        GPUParameters params = {
            .width = (uint32_t)simulation->width,
            .height = (uint32_t)simulation->height,
            .wavelength_mm =
                (float)(simulation->wavelength * 1000.0),
            .slit_distance_mm =
                (float)(simulation->slit_distance * 1000.0),
            .screen_distance_mm =
                (float)(simulation->screen_distance * 1000.0),
            .screen_height_mm =
                (float)(simulation->screen_height * 1000.0),
            .amplitude = (float)simulation->amplitude
        };

        id<MTLCommandQueue> queue =
            [device newCommandQueue];

        if (queue == nil) return 0;

        id<MTLCommandBuffer> commandBuffer =
            [queue commandBuffer];

        if (commandBuffer == nil) return 0;

        id<MTLComputeCommandEncoder> encoder =
            [commandBuffer computeCommandEncoder];

        if (encoder == nil) return 0;

        [encoder setComputePipelineState:pipeline];

        [encoder setBuffer:outputBuffer
                   offset:0
                  atIndex:0];

        [encoder setBytes:&params
                   length:sizeof(params)
                  atIndex:1];

        NSUInteger threadWidth =
            pipeline.threadExecutionWidth;

        NSUInteger threadHeight =
            pipeline.maxTotalThreadsPerThreadgroup /
            threadWidth;

        MTLSize threadsPerGroup =
            MTLSizeMake(threadWidth, threadHeight, 1);

        MTLSize grid =
            MTLSizeMake(width, height, 1);

        [encoder dispatchThreads:grid
           threadsPerThreadgroup:threadsPerGroup];

        [encoder endEncoding];

        [commandBuffer commit];
        [commandBuffer waitUntilCompleted];

        if (commandBuffer.status !=
            MTLCommandBufferStatusCompleted) {
            NSLog(@"GPU execution failed: %@",
                  commandBuffer.error);
            return 0;
        }

        float *results =
            (float *)outputBuffer.contents;

        /*
         * Validate before copying results into
         * the simulation's double array.
         */
        for (size_t i = 0; i < count; i++) {
            if (!isfinite(results[i])) {
                return 0;
            }
        }

        for (size_t i = 0; i < count; i++) {
            simulation->intensity[i] =
                (double)results[i];
        }

        return 1;
    }
}
