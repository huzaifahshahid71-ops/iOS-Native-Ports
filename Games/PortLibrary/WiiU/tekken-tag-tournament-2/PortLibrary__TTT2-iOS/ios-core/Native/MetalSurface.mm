// UIKit owns the layer; the host holds it while the engine runs.
#import <QuartzCore/CAMetalLayer.h>
#define VK_USE_PLATFORM_METAL_EXT 1
#include <vulkan/vulkan.h>
#include <mutex>
#include <vector>
#include "host/window.h"
namespace { std::mutex layer_mutex; CAMetalLayer* __strong layer = nil; uint32_t w=0,h=0; float hz=60; }
extern "C" void TTT2SetMetalLayer(void* value, uint32_t width, uint32_t height, float rate) {
    std::lock_guard lock(layer_mutex); layer=(__bridge CAMetalLayer*)value; w=width;h=height;hz=rate>0?rate:60;
}
namespace cafe::host {
bool window_open(){std::lock_guard lock(layer_mutex);return layer!=nil;}
std::vector<const char*> vulkan_instance_extensions(){return {VK_KHR_SURFACE_EXTENSION_NAME,VK_EXT_METAL_SURFACE_EXTENSION_NAME};}
VkSurfaceKHR create_vulkan_surface(VkInstance instance){
    std::lock_guard lock(layer_mutex); if(!layer)return VK_NULL_HANDLE;
    auto create=reinterpret_cast<PFN_vkCreateMetalSurfaceEXT>(vkGetInstanceProcAddr(instance,"vkCreateMetalSurfaceEXT"));
    if(!create)return VK_NULL_HANDLE;
    VkMetalSurfaceCreateInfoEXT info{VK_STRUCTURE_TYPE_METAL_SURFACE_CREATE_INFO_EXT};info.pLayer=layer;
    VkSurfaceKHR surface=VK_NULL_HANDLE; return create(instance,&info,nullptr,&surface)==VK_SUCCESS?surface:VK_NULL_HANDLE;
}
void drawable_size(uint32_t& width,uint32_t& height){std::lock_guard lock(layer_mutex);width=w;height=h;}
void display_size(uint32_t& width,uint32_t& height){drawable_size(width,height);}
float display_refresh_rate(){std::lock_guard lock(layer_mutex);return hz;}
float window_refresh_rate(){return display_refresh_rate();}
}
