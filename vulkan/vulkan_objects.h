#pragma once

#include <volk.h>

#ifdef __cplusplus
extern "C"
{
#endif
	void Instance_Create();
	VkInstance Instance_Instance();
	void Instance_GetPhysicalDeviceData();
	void Instance_Destroy();
#ifdef __cplusplus
}
#endif