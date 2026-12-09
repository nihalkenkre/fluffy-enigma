#pragma once

#include <volk.h>
#include <stdio.h>
#include <stdarg.h>

#define SDL_CHECK(result)                \
    if (!result)                         \
    {                                    \
        SDL_Log("%s\n", SDL_GetError()); \
    }

#define VK_CHECK(action, result)           \
    if (result != VK_SUCCESS)              \
    {                                      \
        printf("%s %d\n", action, result); \
    }

inline void DEBUG_LOG(const char *fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    vfprintf(stdout, fmt, args);
    va_end(args);
}

typedef enum EDescriptorMode
{
    DescHeap,
    DescBuffer,
    DescIndex,
} EDescriptorMode;

extern EDescriptorMode descriptor_mode;

inline static VkDeviceSize ALIGNED_SIZE(VkDeviceSize size, VkDeviceSize alignment)
{
    return (size + alignment - 1) & ~(alignment - 1);
}

void Utils_SetObjectName(VkDevice device, VkObjectType type, uint64_t handle, const char *name);