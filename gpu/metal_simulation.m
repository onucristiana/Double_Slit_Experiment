
#import <Foundation/Foundation.h>
#import <Metal/Metal.h>

#include "metal_simulation.h"
#include <stdint.h>
#include <stdlib.h>
#include <math.h>
#include <stdio.h>

typedef struct {
    uint32_t width;
    uint32_t height;
    float wavelength_mm;
    float slit_distance_mm;
    float screen_distance_mm;
    float screen_height_mm;
    float amplitude;
} GPUParameters;

static id<MTLDevice> device = nil;
static id<MTLCommandQueue> commandQueue = nil;
static id<MTLComputePipelineState> pipeline = nil;
static id<MTLBuffer> outputBuffer = nil;
static NSUInteger bufferCapacity = 0;

int metal_simulation_init(void) {
    @autoreleasepool {
        if (pipeline != nil) {
            return 1;
        }

        device = MTLCreateSystemDefaultDevice();

        if (device == nil) {
            fprintf(stderr, "Metal device unavailable.\n");
            return 0;
        }

        NSError *error = nil;

        NSString *path = @"gpu/interference.metal";
        NSString *source =
            [NSString stringWithContentsOfFile:path
                                       encoding:NSUTF8StringEncoding
                                          error:&error];

        if (source == nil) {
            NSLog(@"Shader loading failed: %@", error);
            metal_simulation_destroy();
            return 0;
        }

        id<MTLLibrary> library =
            [device newLibraryWithSource:source
                                 options:nil
                                   error:&error];

        if (library == nil) {
            NSLog(@"Shader compilation failed: %@", error);
            metal_simulation_destroy();
            return 0;
        }

        id<MTLFunction> function =
            [library newFunctionWithName:@"calculate_interference"];

        if (function == nil) {
            fprintf(stderr, "Metal kernel not found.\n");
            metal_simulation_destroy();
            return 0;
        }

        pipeline =
            [device newComputePipelineStateWithFunction:function
                                                   error:&error];

        if (pipeline == nil) {
            NSLog(@"Pipeline creation failed: %@", error);
            metal_simulation_destroy();
            return 0;
        }

        commandQueue = [device newCommandQueue];

        if (commandQueue == nil) {
            fprintf(stderr, "Command queue creation failed.\n");
            metal_simulation_destroy();
            return 0;
        }

        return 1;
    }
}

int metal_simulation_calculate(Simulation *simulation) {
    @autoreleasepool {
        if (simulation == NULL ||
            simulation->intensity == NULL ||
            simulation->width <= 0 ||
            simulation->height <= 0 ||
            simulation->wavelength <= 0.0 ||
            simulation->slit_distance <= 0.0 ||
            simulation->screen_distance <= 0.0 ||
            simulation->screen_height <= 0.0 ||
            !isfinite(simulation->wavelength) ||
            !isfinite(simulation->slit_distance) ||
            !isfinite(simulation->screen_distance) ||
            !isfinite(simulation->screen_height) ||
            !isfinite(simulation->amplitude) ||
            simulation->amplitude < 0.0) {
            return 0;
        }

        if (!metal_simulation_init()) {
            return 0;
        }

        size_t width = (size_t)simulation->width;
        size_t height = (size_t)simulation->height;

        if (width > SIZE_MAX / height) {
            return 0;
        }

        size_t count = width * height;

        if (count > SIZE_MAX / sizeof(float) ||
            count > SIZE_MAX / sizeof(double)) {
            return 0;
        }

        size_t bytes = count * sizeof(float);

        if (bytes > bufferCapacity) {
            outputBuffer =
                [device newBufferWithLength:bytes
                                    options:MTLResourceStorageModeShared];

            if (outputBuffer == nil) {
                fprintf(stderr, "GPU buffer allocation failed.\n");
                return 0;
            }

            bufferCapacity = bytes;
        }

        GPUParameters params = {
            .width = (uint32_t)simulation->width,
            .height = (uint32_t)simulation->height,
            .wavelength_mm = (float)(simulation->wavelength * 1000.0),
            .slit_distance_mm = (float)(simulation->slit_distance * 1000.0),
            .screen_distance_mm = (float)(simulation->screen_distance * 1000.0),
            .screen_height_mm = (float)(simulation->screen_height * 1000.0),
            .amplitude = (float)simulation->amplitude
        };

        id<MTLCommandBuffer> commandBuffer =
            [commandQueue commandBuffer];

        if (commandBuffer == nil) {
            return 0;
        }

        id<MTLComputeCommandEncoder> encoder =
            [commandBuffer computeCommandEncoder];

        if (encoder == nil) {
            return 0;
        }

        [encoder setComputePipelineState:pipeline];
        [encoder setBuffer:outputBuffer offset:0 atIndex:0];
        [encoder setBytes:&params
                   length:sizeof(params)
                  atIndex:1];

        NSUInteger threadWidth = pipeline.threadExecutionWidth;
        NSUInteger maxThreads = pipeline.maxTotalThreadsPerThreadgroup;

        NSUInteger threadHeight = maxThreads / threadWidth;

        if (threadHeight == 0) {
            threadHeight = 1;
        }

        if (threadHeight > 8) {
            threadHeight = 8;
        }

        MTLSize threadsPerGroup =
            MTLSizeMake(threadWidth, threadHeight, 1);

        MTLSize grid =
            MTLSizeMake(width, height, 1);

        [encoder dispatchThreads:grid
          threadsPerThreadgroup:threadsPerGroup];

        [encoder endEncoding];

        [commandBuffer commit];
        [commandBuffer waitUntilCompleted];

        if (commandBuffer.status != MTLCommandBufferStatusCompleted) {
            NSLog(@"GPU execution failed: %@", commandBuffer.error);
            return 0;
        }

        float *results = (float *)outputBuffer.contents;

        if (results == NULL) {
            return 0;
        }

        for (size_t i = 0; i < count; i++) {
            if (!isfinite(results[i])) {
                return 0;
            }

            simulation->intensity[i] = (double)results[i];
        }

        return 1;
    }
}

void metal_simulation_destroy(void) {
    outputBuffer = nil;
    pipeline = nil;
    commandQueue = nil;
    device = nil;
    bufferCapacity = 0;
}
