#include <vulkan/vulkan.h>
#include <cstdio>
#include <cstring>
#include <vector>
#include <algorithm>
int main() {
 uint32_t api=VK_API_VERSION_1_0; vkEnumerateInstanceVersion(&api);
 printf("Vulkan instance API %u.%u.%u\n",VK_API_VERSION_MAJOR(api),VK_API_VERSION_MINOR(api),VK_API_VERSION_PATCH(api));
 uint32_t n=0; vkEnumerateInstanceExtensionProperties(nullptr,&n,nullptr); std::vector<VkExtensionProperties> ex(n); vkEnumerateInstanceExtensionProperties(nullptr,&n,ex.data());
 auto has=[](const auto& list,const char* name){return std::any_of(list.begin(),list.end(),[&](const auto& e){return !strcmp(e.extensionName,name);});};
 std::vector<const char*> enabled; VkInstanceCreateInfo ci{VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO}; VkApplicationInfo ai{VK_STRUCTURE_TYPE_APPLICATION_INFO}; ai.apiVersion=std::min(api,VK_API_VERSION_1_3); ci.pApplicationInfo=&ai;
 if(has(ex,VK_KHR_PORTABILITY_ENUMERATION_EXTENSION_NAME)){enabled.push_back(VK_KHR_PORTABILITY_ENUMERATION_EXTENSION_NAME); ci.flags|=VK_INSTANCE_CREATE_ENUMERATE_PORTABILITY_BIT_KHR;}
 ci.enabledExtensionCount=enabled.size();ci.ppEnabledExtensionNames=enabled.data(); VkInstance inst{}; auto r=vkCreateInstance(&ci,nullptr,&inst); if(r!=VK_SUCCESS){printf("vkCreateInstance: %d\n",r);return 1;}
 n=0;vkEnumeratePhysicalDevices(inst,&n,nullptr); std::vector<VkPhysicalDevice> dev(n); vkEnumeratePhysicalDevices(inst,&n,dev.data()); int compatible=0;
 for(auto d:dev){VkPhysicalDeviceProperties p{}; vkGetPhysicalDeviceProperties(d,&p);printf("Device: %s Vulkan %u.%u\n",p.deviceName,VK_API_VERSION_MAJOR(p.apiVersion),VK_API_VERSION_MINOR(p.apiVersion));uint32_t count=0;vkEnumerateDeviceExtensionProperties(d,nullptr,&count,nullptr);std::vector<VkExtensionProperties> e(count);vkEnumerateDeviceExtensionProperties(d,nullptr,&count,e.data());bool ok=p.apiVersion>=VK_API_VERSION_1_3;
 for(auto name:{VK_KHR_SWAPCHAIN_EXTENSION_NAME,VK_EXT_EXTERNAL_MEMORY_HOST_EXTENSION_NAME,VK_KHR_PUSH_DESCRIPTOR_EXTENSION_NAME}){bool b=has(e,name);printf("%s: %s\n",name,b?"YES":"NO");ok&=b;}
 VkPhysicalDeviceVulkan13Features f13{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES}; VkPhysicalDeviceVulkan12Features f12{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES};f12.pNext=&f13;VkPhysicalDeviceFeatures2 f{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2};f.pNext=&f12;vkGetPhysicalDeviceFeatures2(d,&f);
 auto check=[&](const char* name,VkBool32 b){printf("%s: %s\n",name,b?"YES":"NO");ok&=!!b;};check("bufferDeviceAddress",f12.bufferDeviceAddress);check("dynamicRendering",f13.dynamicRendering);check("synchronization2",f13.synchronization2);check("shaderDemoteToHelperInvocation",f13.shaderDemoteToHelperInvocation);check("vertexPipelineStoresAndAtomics",f.features.vertexPipelineStoresAndAtomics);check("textureCompressionBC",f.features.textureCompressionBC);check("timelineSemaphore",f12.timelineSemaphore);printf("Desktop renderer feature gate: %s\n",ok?"PASS":"FAIL");compatible+=ok;
 if(has(e,VK_EXT_EXTERNAL_MEMORY_HOST_EXTENSION_NAME)){VkPhysicalDeviceExternalMemoryHostPropertiesEXT hp{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTERNAL_MEMORY_HOST_PROPERTIES_EXT};VkPhysicalDeviceProperties2 pp{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2};pp.pNext=&hp;vkGetPhysicalDeviceProperties2(d,&pp);printf("Host import alignment: %llu bytes\n",(unsigned long long)hp.minImportedHostPointerAlignment);}}
 vkDestroyInstance(inst,nullptr);return compatible?0:2;
}
