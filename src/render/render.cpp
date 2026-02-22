#include "render.hpp"
#include <algorithm>
#include <cstdint>
#include <print>
#include <project/project.hpp>
#include <window/window.hpp>
// clang-format off
#define VULKAN_HPP_NO_STRUCT_CONSTRUCTORS
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_funcs.hpp>
#include <vulkan/vulkan_structs.hpp>
#include <vulkan/vulkan_enums.hpp>
// clang-format on

namespace RenderSystem {
    vk::Instance instance = nullptr;
    vk::PhysicalDevice physical_device = nullptr;

    void _initInstance();
    vector<const char *> _getRequiredExtensions();
    void _checkForExtensions(vector<const char *> required_extensions);
    vector<const char *> _getRequiredLayers();
    void _checkForLayers(vector<const char *> required_layers);
    void _initPhysicalDevice();
    uint32_t _getPhysicalDeviceScore(const vk::PhysicalDevice &device);

    void init() {
        _initInstance();
        _initPhysicalDevice();
    }

    void _initInstance() {
        const vk::ApplicationInfo app_info = {
            .pApplicationName = Project::name.c_str(),
            .applicationVersion = VK_MAKE_VERSION(0, 0, 0),
            .apiVersion = vk::ApiVersion14,
        };

        auto extensions = _getRequiredExtensions();
        _checkForExtensions(extensions);
        auto layers = _getRequiredLayers();
        _checkForLayers(layers);

        // TODO: Validation layer!

        const vk::InstanceCreateInfo instance_info = {
            .pApplicationInfo = &app_info,
            .enabledLayerCount = static_cast<uint32_t>(layers.size()),
            .ppEnabledLayerNames = layers.data(),
            .enabledExtensionCount = static_cast<uint32_t>(extensions.size()),
            .ppEnabledExtensionNames = extensions.data(),
        };
        if (vk::createInstance(&instance_info, nullptr, &instance) != vk::Result::eSuccess) {
            throw runtime_error("Failed to create instance!");
        }
    }

    vector<const char *> _getRequiredExtensions() {
        auto required_extensions = WindowSystem::queryVkExtensions();
        return required_extensions;
    }

    void _checkForExtensions(vector<const char *> required_extensions) {
        auto available_extensions = vk::enumerateInstanceExtensionProperties();
        for (auto required : required_extensions) {
            bool is_unavailable = ranges::none_of(available_extensions, [=](auto available) { return strcmp(available.extensionName, required) == 0; });
            if (is_unavailable) {
                throw runtime_error("Required extension is missing: " + string(required) + "!");
            }
        }
    }

    vector<const char *> _getRequiredLayers() {
        vector<const char *> required_layers = {
        // clang-format off
            #ifdef DEBUG
            "VK_LAYER_KHRONOS_validation"
            #endif
            // clang-format on
        };
        return required_layers;
    }

    void _checkForLayers(vector<const char *> required_layers) {
        auto available_layers = vk::enumerateInstanceLayerProperties();
        for (auto required : required_layers) {
            bool is_unavailable = ranges::none_of(available_layers, [=](auto available) { return strcmp(available.layerName, required) == 0; });
            if (is_unavailable) {
                throw runtime_error("Required extension is missing: " + string(required) + "!");
            }
        }
    }

    void _initPhysicalDevice() {
        auto available_devices = instance.enumeratePhysicalDevices();
        if (available_devices.empty()) {
            throw runtime_error("No Vulkan supporting GPU was found!");
        }
        for (const vk::PhysicalDevice &device : available_devices) {
            uint32_t device_score = _getPhysicalDeviceScore(device);
            std::println("- {} ({})", string(device.getProperties().deviceName), device_score);
            physical_device = device;
            break;
        }
    }

    uint32_t _getPhysicalDeviceScore(const vk::PhysicalDevice &device) {
        uint32_t score = 0;
        auto properties = device.getProperties();
        auto memory = device.getMemoryProperties();

        switch (properties.deviceType) {
            case vk::PhysicalDeviceType::eDiscreteGpu: {
                score += 10;
            } break;
            case vk::PhysicalDeviceType::eIntegratedGpu: {
                score += 2;
            } break;
            case vk::PhysicalDeviceType::eCpu:
            case vk::PhysicalDeviceType::eOther:
            case vk::PhysicalDeviceType::eVirtualGpu:
            default: {
                // score += 0;
            } break;
        }

        uint64_t vram_size = 0;
        for (uint32_t i = 0; i < memory.memoryHeapCount; i++) {
            const auto &memory_heap = memory.memoryHeaps[i];
            if (memory_heap.flags & vk::MemoryHeapFlagBits::eDeviceLocal) {
                vram_size += memory_heap.size;
            }
        }

        const uint32_t byte_to_gib = 30;
        score += vram_size >> byte_to_gib;

        return score;
    }

    void deinit() {
        // TODO: physical_device
        instance.destroy();
    }
}  // namespace RenderSystem
