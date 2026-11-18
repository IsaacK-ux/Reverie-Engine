// #pragma once
// #include "RHI/Context.hpp"
// #include <vulkan/vulkan.h>
// #include <vector>
// #include <optional>

// struct GLFWwindow;

// namespace Reverie
// {
//     struct QueueFamilyIndices
//     {
//         std::optional<uint32_t> GraphicsFamily;
//         std::optional<uint32_t> PresentFamily;

//         bool IsComplete() const
//         {
//             return GraphicsFamily.has_value() && PresentFamily.has_value();
//         }
//     };

//     class VKContext : public Context
//     {
//     public:
//         VKContext(GLFWwindow* window);
//         ~VKContext() override;

//         VkInstance GetInstance() const { return m_Instance; }
//         VkDevice GetDevice() const { return m_Device; }
//         VkPhysicalDevice GetPhysicalDevice() const { return m_PhysicalDevice; }
//         VkQueue GetGraphicsQueue() const { return m_GraphicsQueue; }
//         VkQueue GetPresentQueue() const { return m_PresentQueue; }
//         VkSurfaceKHR GetSurface() const { return m_Surface; }

//     private:
//         void Init(GLFWwindow* window);
//         void CreateInstance();
//         void SetupDebugMessenger();
//         void CreateSurface(GLFWwindow* window);
//         void PickPhysicalDevice();
//         void CreateLogicalDevice();

//         bool IsDeviceSuitable(VkPhysicalDevice device);
//         QueueFamilyIndices FindQueueFamilies(VkPhysicalDevice device);

//     private:
//         VkInstance m_Instance = VK_NULL_HANDLE;
//         VkDebugUtilsMessengerEXT m_DebugMessenger = VK_NULL_HANDLE;
//         VkSurfaceKHR m_Surface = VK_NULL_HANDLE;

//         VkPhysicalDevice m_PhysicalDevice = VK_NULL_HANDLE;
//         VkDevice m_Device = VK_NULL_HANDLE;

//         VkQueue m_GraphicsQueue = VK_NULL_HANDLE;
//         VkQueue m_PresentQueue = VK_NULL_HANDLE;

// #ifdef NDEBUG
//         const bool m_EnableValidationLayers = false;
// #else
//         const bool m_EnableValidationLayers = true;
// #endif
//     };
// }