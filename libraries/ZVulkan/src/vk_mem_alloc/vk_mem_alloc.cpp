#include "volk/volk.h"
#define VMA_IMPLEMENTATION
#define VMA_STATIC_VULKAN_FUNCTIONS 1

// zvulkan's vulkan.h avoids <windows.h>, which VMA's Win32 external memory code needs (CloseHandle etc.)
#define VMA_EXTERNAL_MEMORY_WIN32 0

#define VMA_NULLABLE
#define VMA_NOT_NULL

#include "vk_mem_alloc/vk_mem_alloc.h"
