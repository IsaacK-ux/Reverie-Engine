// #include "VKContext.hpp"
// #include <GLFW/glfw3.h>
// #include <set>
// #include <iostream>
// #include <stdexcept>

// namespace Reverie
// {
//     const std::vector<const char*> validationLayers = { "VK_LAYER_KHRONOS_validation" };
//     const std::vector<const char*> deviceExtensions = { VK_KHR_SWAPCHAIN_EXTENSION_NAME };

//     VKContext::VKContext(GLFWwindow* window)
//     {
//         Init(window);
//     }

//     VKContext::~VKContext()
//     {
//         if (m_Device) vkDestroyDevice(m_Device, nullptr);
//         if (m_Surface) vkDestroySurfaceKHR(m_Instance, m_Surface, nullptr);
//         if (m_Instance) vkDestroyInstance(m_Instance, nullptr);
//     }

//     void VKContext::Init(GLFWwindow* window)
//     {
//         CreateInstance();
//         CreateSurface(window);
//         PickPhysicalDevice();
//         CreateLogicalDevice();
//     }

//     void VKContext::CreateInstance()
//     {
//         VkApplicationInfo appInfo{};
//         appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
//         appInfo.pApplicationName = "Reverie Engine";
//         appInfo.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
//         appInfo.pEngineName = "Reverie";
//         appInfo.engineVersion = VK_MAKE_VERSION(1, 0, 0);
//         appInfo.apiVersion = VK_API_VERSION_1_3;

//         uint32_t glfwExtensionCount = 0;
//         const char** glfwExtensions = glfwGetRequiredInstanceExtensions(&glfwExtensionCount);
//         std::vector<const char*> extensions(glfwExtensions, glfwExtensions + glfwExtensionCount);

//         VkInstanceCreateInfo createInfo{};
//         createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
//         createInfo.pApplicationInfo = &appInfo;
//         createInfo.enabledExtensionCount = static_cast<uint32_t>(extensions.size());
//         createInfo.ppEnabledExtensionNames = extensions.data();
//         createInfo.enabledLayerCount = m_EnableValidationLayers
//             ? static_cast<uint32_t>(validationLayers.size()) : 0;
//         createInfo.ppEnabledLayerNames = m_EnableValidationLayers
//             ? validationLayers.data() : nullptr;

//         if (vkCreateInstance(&createInfo, nullptr, &m_Instance) != VK_SUCCESS)
//         {
//             std::cout << "FAILED TO CREATE VULKAN INSTANCE" << "\n";
//             return;
//         }
//     }

//     void VKContext::CreateSurface(GLFWwindow* window)
//     {
//         if (glfwCreateWindowSurface(m_Instance, window, nullptr, &m_Surface) != VK_SUCCESS)
//         {
//             std::cout << "FAILED TO CREATE WINDOW SURFACE" << "\n";
//         }
//     }

//     void VKContext::PickPhysicalDevice()
//     {
//         uint32_t deviceCount = 0;
//         vkEnumeratePhysicalDevices(m_Instance, &deviceCount, nullptr);
//         if (deviceCount == 0)
//         {
//             std::cout << "NO GPUS WITH VULKAN SUPPORT FOUND" << "\n";
//             return;
//         }

//         std::vector<VkPhysicalDevice> devices(deviceCount);
//         vkEnumeratePhysicalDevices(m_Instance, &deviceCount, devices.data());

//         for (const auto& device : devices)
//         {
//             if (IsDeviceSuitable(device))
//             {
//                 m_PhysicalDevice = device;
//                 break;
//             }
//         }

//         if (m_PhysicalDevice == VK_NULL_HANDLE)
//         {
//             std::cout << "FAILED TO FIND A SUITABLE GPU" << "\n";
//         }
//     }

//     bool VKContext::IsDeviceSuitable(VkPhysicalDevice device)
//     {
//         QueueFamilyIndices indices = FindQueueFamilies(device);
//         return indices.IsComplete();
//     }

//     QueueFamilyIndices VKContext::FindQueueFamilies(VkPhysicalDevice device)
//     {
//         QueueFamilyIndices indices;

//         uint32_t queueFamilyCount = 0;
//         vkGetPhysicalDeviceQueueFamilyProperties(device, &queueFamilyCount, nullptr);
//         std::vector<VkQueueFamilyProperties> queueFamilies(queueFamilyCount);
//         vkGetPhysicalDeviceQueueFamilyProperties(device, &queueFamilyCount, queueFamilies.data());

//         int i = 0;
//         for (const auto& queueFamily : queueFamilies)
//         {
//             if (queueFamily.queueFlags & VK_QUEUE_GRAPHICS_BIT)
//                 indices.GraphicsFamily = i;

//             VkBool32 presentSupport = false;
//             vkGetPhysicalDeviceSurfaceSupportKHR(device, i, m_Surface, &presentSupport);
//             if (presentSupport)
//                 indices.PresentFamily = i;

//             if (indices.IsComplete()) break;
//             i++;
//         }

//         return indices;
//     }

//     void VKContext::CreateLogicalDevice()
//     {
//         QueueFamilyIndices indices = FindQueueFamilies(m_PhysicalDevice);

//         std::vector<VkDeviceQueueCreateInfo> queueCreateInfos;
//         std::set<uint32_t> uniqueQueueFamilies = { indices.GraphicsFamily.value(), indices.PresentFamily.value() };

//         float queuePriority = 1.0f;
//         for (uint32_t queueFamily : uniqueQueueFamilies)
//         {
//             VkDeviceQueueCreateInfo queueCreateInfo{};
//             queueCreateInfo.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
//             queueCreateInfo.queueFamilyIndex = queueFamily;
//             queueCreateInfo.queueCount = 1;
//             queueCreateInfo.pQueuePriorities = &queuePriority;
//             queueCreateInfos.push_back(queueCreateInfo);
//         }

//         VkPhysicalDeviceFeatures deviceFeatures{};

//         VkDeviceCreateInfo createInfo{};
//         createInfo.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
//         createInfo.queueCreateInfoCount = static_cast<uint32_t>(queueCreateInfos.size());
//         createInfo.pQueueCreateInfos = queueCreateInfos.data();
//         createInfo.pEnabledFeatures = &deviceFeatures;
//         createInfo.enabledExtensionCount = static_cast<uint32_t>(deviceExtensions.size());
//         createInfo.ppEnabledExtensionNames = deviceExtensions.data();

//         if (vkCreateDevice(m_PhysicalDevice, &createInfo, nullptr, &m_Device) != VK_SUCCESS)
//         {
//             std::cout << "FAILED TO CREATE LOGICAL DEVICE" << "\n";
//             return;
//         }

//         vkGetDeviceQueue(m_Device, indices.GraphicsFamily.value(), 0, &m_GraphicsQueue);
//         vkGetDeviceQueue(m_Device, indices.PresentFamily.value(), 0, &m_PresentQueue);
//     }
// }