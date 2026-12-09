#include "vulkan_objects.h"
#include <volk.h>
#include "utils.h"

#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#include <vulkan/vulkan_win32.h>

#include <vector>

struct PhysicalDeviceData
{
    VkPhysicalDevice physical_device;
    VkPhysicalDeviceProperties2KHR props;
    VkPhysicalDeviceMemoryProperties2KHR mem_props;
    VkPhysicalDeviceDescriptorHeapPropertiesEXT desc_heap_props;
    VkPhysicalDeviceDescriptorBufferPropertiesEXT desc_buff_props;
    uint32_t graphics_queue_family_index;
    uint32_t compute_queue_family_index;
    uint32_t transfer_queue_family_index;
};

struct SurfaceData
{
    VkSurfaceKHR surface = VK_NULL_HANDLE;
    VkPresentModeKHR present_mode;
    VkSurfaceFormat2KHR surface_format;
    VkSurfaceCapabilities2KHR capabilities;
};

static VkInstance instance = VK_NULL_HANDLE;
uint32_t vk_api_version = 0;
PhysicalDeviceData physical_device_data = {
    .props = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2,
    },
    .mem_props = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MEMORY_PROPERTIES_2,
    },
    .desc_heap_props = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_HEAP_PROPERTIES_EXT,
    },
    .desc_buff_props = {
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_BUFFER_PROPERTIES_EXT,
    }};

SurfaceData surface_data = {
    .capabilities = {
        .sType = VK_STRUCTURE_TYPE_SURFACE_CAPABILITIES_2_KHR,
    }};

void Instance_Create()
{
    std::vector<const char *> extensions = {
        VK_KHR_SURFACE_EXTENSION_NAME,
        VK_KHR_WIN32_SURFACE_EXTENSION_NAME,
        VK_KHR_GET_SURFACE_CAPABILITIES_2_EXTENSION_NAME,
#ifdef DEBUG
        VK_EXT_DEBUG_UTILS_EXTENSION_NAME
#endif
    };
    
    vk_api_version = VK_API_VERSION_1_4;
    
    uint32_t property_count = 0;
    VK_CHECK("enumerate instance extensions", vkEnumerateInstanceExtensionProperties(nullptr, &property_count, nullptr));
    
    std::vector<VkExtensionProperties> props(property_count);
    VK_CHECK("enumerate instance extensions", vkEnumerateInstanceExtensionProperties(nullptr, &property_count, props.data()));
    
    for (auto const &req_ext_name : extensions)
    {
        auto it = std::find_if(props.begin(), props.end(), [&](const VkExtensionProperties prop)
        { return (std::strcmp(prop.extensionName, req_ext_name) == 0); });
        
        if (it == props.end())
        {
            printf("Extension %s is not supported by instance", req_ext_name);
        }
    }
    
    const VkApplicationInfo app_info = {
        .sType = VK_STRUCTURE_TYPE_APPLICATION_INFO,
        .pApplicationName = "Fluffy-Enigma",
        .applicationVersion = VK_MAKE_VERSION(1, 0, 0),
        .pEngineName = "Fluffy-Enigma",
        .engineVersion = VK_MAKE_VERSION(1, 0, 0),
        .apiVersion = vk_api_version,
    };
    
    const VkInstanceCreateInfo create_info = {
        .sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO,
        .pApplicationInfo = &app_info,
        .enabledExtensionCount = static_cast<uint32_t>(extensions.size()),
        .ppEnabledExtensionNames = extensions.data(),
    };
    
    VK_CHECK("create instance", vkCreateInstance(&create_info, nullptr, &instance));

    volkLoadInstance(instance);
}

VkInstance Instance_Instance()
{
    return instance;
}

void Instance_GetPhysicalDeviceData()
{
    uint32_t physical_device_count = 0;
    VK_CHECK("enumerate physical devices", vkEnumeratePhysicalDevices(instance, &physical_device_count, nullptr));

    std::vector<VkPhysicalDevice> physical_devices(physical_device_count);
    VK_CHECK("enumerate physical devices", vkEnumeratePhysicalDevices(instance, &physical_device_count, physical_devices.data()));

    physical_device_data.desc_heap_props.pNext = &physical_device_data.desc_buff_props;
    physical_device_data.props.pNext = &physical_device_data.desc_heap_props;

    for (auto const &physical_device : physical_devices)
    {
        vkGetPhysicalDeviceProperties2(physical_device, &physical_device_data.props);

        if (physical_device_data.props.properties.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU)
        {
            uint32_t q_fly_cnt = 0;
            vkGetPhysicalDeviceQueueFamilyProperties2(physical_device, &q_fly_cnt, nullptr);

            std::vector<VkQueueFamilyProperties2KHR> q_fly_props(q_fly_cnt, {.sType = VK_STRUCTURE_TYPE_QUEUE_FAMILY_PROPERTIES_2});
            vkGetPhysicalDeviceQueueFamilyProperties2(physical_device, &q_fly_cnt, q_fly_props.data());

            // find graphics queue
            for (uint32_t q = 0; q < q_fly_cnt; ++q)
            {
                VkBool32 is_supported = false;
                vkGetPhysicalDeviceSurfaceSupportKHR(physical_device, q, surface_data.surface, &is_supported);

                if (is_supported &&
                    // SDL_Vulkan_GetPresentationSupport(instance, physical_device, q) &&
                    q_fly_props[q].queueFamilyProperties.queueFlags & VK_QUEUE_GRAPHICS_BIT)
                {
                    physical_device_data.physical_device = physical_device;
                    physical_device_data.graphics_queue_family_index = q;
                    physical_device_data.transfer_queue_family_index = q;
                    physical_device_data.compute_queue_family_index = q;

                    vkGetPhysicalDeviceMemoryProperties2(physical_device, &physical_device_data.mem_props);

                    break;
                }
            }

            // Find transfer queue
            for (int32_t q = (int32_t)q_fly_cnt - 1; q >= 0; --q)
            {
                if ((q_fly_props.at(q).queueFamilyProperties.queueFlags & VK_QUEUE_TRANSFER_BIT) && !(q_fly_props.at(q).queueFamilyProperties.queueFlags & VK_QUEUE_GRAPHICS_BIT) && !(q_fly_props[q].queueFamilyProperties.queueFlags & VK_QUEUE_COMPUTE_BIT))
                {
                    physical_device_data.transfer_queue_family_index = q;
                    break;
                }
            }

            if (physical_device_data.transfer_queue_family_index == VK_QUEUE_FAMILY_IGNORED)
            {
                for (int32_t q = (int32_t)q_fly_cnt - 1; q >= 0; --q)
                {
                    if (q_fly_props.at(q).queueFamilyProperties.queueFlags & VK_QUEUE_TRANSFER_BIT)
                    {
                        physical_device_data.transfer_queue_family_index = q;
                        break;
                    }
                }
            }

            // Find compute queue
            for (int32_t q = (int32_t)q_fly_cnt - 1; q >= 0; --q)
            {
                if ((q_fly_props.at(q).queueFamilyProperties.queueFlags & VK_QUEUE_COMPUTE_BIT) && !(q_fly_props.at(q).queueFamilyProperties.queueFlags & VK_QUEUE_GRAPHICS_BIT))
                {
                    physical_device_data.compute_queue_family_index = q;
                    break;
                }
            }

            if (physical_device_data.compute_queue_family_index == VK_QUEUE_FAMILY_IGNORED)
            {
                for (int32_t q = (int32_t)q_fly_cnt - 1; q >= 0; --q)
                {
                    if (q_fly_props.at(q).queueFamilyProperties.queueFlags & VK_QUEUE_COMPUTE_BIT)
                    {
                        physical_device_data.compute_queue_family_index = q;
                        break;
                    }
                }
            }
        }
    }
}

void Instance_Destroy()
{
    if (instance != VK_NULL_HANDLE)
    {
        vkDestroyInstance(instance, nullptr);
    }
}