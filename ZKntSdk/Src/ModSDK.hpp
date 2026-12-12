#pragma once

#include <functional>
#include <memory>
#include <mutex>
#include <unordered_map>

#include <ini.h>

#include "IModSDK.hpp"
#include "Hooks.hpp"
#include "Functions.hpp"
#include "Globals.hpp"
#include "Rendering/ImGuiRenderer.hpp"
#include "Rendering/DirectXTKRenderer.hpp"
#include "HostServices.hpp"
#include "Util/D3DUtils.hpp"

class ZResourcePending;

struct ResourceMem;

namespace zknt {
    class ModLoader;
    class IPluginInterface;
}

namespace zknt::ui {
    class ModSelector;
    class MainMenu;
    class Console;
}

namespace zknt {
    class ModSDK : public IModSDK {
      private:
        static ModSDK* g_Instance;

      public:
        static ModSDK* GetInstance();
        static void DestroyInstance();

      public:
        ModSDK();
        ~ModSDK();

        void Startup(knt::host::HostServices* p_HostServices);

        [[nodiscard]] uintptr_t GetModuleBase() const {
            return m_ModuleBase;
        }

        [[nodiscard]] uint32_t GetSizeOfCode() const {
            return m_SizeOfCode;
        }

        [[nodiscard]] uint32_t GetImageSize() const {
            return m_ImageSize;
        }

        // Internal: called by ImGuiRenderer::Draw().
        void InvokeUICallbacks(bool p_HasFocus);

        // IModSDK (mod-facing) methods.
        ::zknt::Hooks* Hooks() override;
        ::zknt::Functions* Functions() override;
        ::zknt::Globals* Globals() override;
        ::zknt::Events* Events() override;

        void Log(spdlog::level::level_enum p_Level, std::string_view p_Msg) override;

        bool PatchCode(const char* p_Pattern, const char* p_Mask, void* p_NewCode, size_t p_CodeSize, ptrdiff_t p_Offsp_TargetOffsetet) override;
        bool PatchCodeStoreOriginal(
            const char* p_Pattern, const char* p_Mask, void* p_NewCode, size_t p_CodeSize, ptrdiff_t p_TargetOffset, void* p_OriginalCode
        ) override;

        void AllocateZString(ZString* p_Target, const char* p_Str, uint32_t p_Size) override;
        void FreeZString(ZString* p_Target) override;

        bool LoadCppEntity(
            const ZString& p_BlueprintJson, const ZString& p_BlueprintMetaJson, const ZString& p_EntityJson, const ZString& p_EntityMetaJson,
            TResourcePtr<ZCppEntityBlueprintFactory>& p_OutBlueprintFactory, TResourcePtr<ZCppEntityFactory>& p_OutTemplateFactory
        ) override;

        // Plugin settings
        void SetPluginSetting(IPluginInterface* p_Plugin, const ZString& p_Section, const ZString& p_Name, const ZString& p_Value) override;

        void SetPluginSettingInt(IPluginInterface* p_Plugin, const ZString& p_Section, const ZString& p_Name, int64_t p_Value) override;

        void SetPluginSettingUInt(IPluginInterface* p_Plugin, const ZString& p_Section, const ZString& p_Name, uint64_t p_Value) override;

        void SetPluginSettingDouble(IPluginInterface* p_Plugin, const ZString& p_Section, const ZString& p_Name, double p_Value) override;

        void SetPluginSettingBool(IPluginInterface* p_Plugin, const ZString& p_Section, const ZString& p_Name, bool p_Value) override;

        void GetPluginSetting(
            IPluginInterface* p_Plugin, const ZString& p_Section, const ZString& p_Name, const ZString& p_DefaultValue, ZString& p_OutValue
        ) override;

        int64_t GetPluginSettingInt(IPluginInterface* p_Plugin, const ZString& p_Section, const ZString& p_Name, int64_t p_DefaultValue) override;

        uint64_t GetPluginSettingUInt(IPluginInterface* p_Plugin, const ZString& p_Section, const ZString& p_Name, uint64_t p_DefaultValue) override;

        double GetPluginSettingDouble(IPluginInterface* p_Plugin, const ZString& p_Section, const ZString& p_Name, double p_DefaultValue) override;

        bool GetPluginSettingBool(IPluginInterface* p_Plugin, const ZString& p_Section, const ZString& p_Name, bool p_DefaultValue) override;

        bool HasPluginSetting(IPluginInterface* p_Plugin, const ZString& p_Section, const ZString& p_Name) override;
        void RemovePluginSetting(IPluginInterface* p_Plugin, const ZString& p_Section, const ZString& p_Name) override;
        void ReloadPluginSettings(IPluginInterface* p_Plugin) override;

        bool WorldToScreen(const SVector3& p_WorldPos, SVector2& p_Out) override;
        bool ScreenToWorld(const SVector2& p_ScreenPos, SVector3& p_OutWorldPos, SVector3& p_OutDirection) override;

        SMatrix GetViewMatrix() const override;
        SMatrix GetProjectionMatrix() const override;

        void GetEntityName(const ZEntityRef& p_EntityRef, ZString& p_OutEntityName) const override;
        IEntityBlueprintFactory* GetBlueprintFactory(const ZEntityRef& p_EntityRef) const override;
        IEntityBlueprintFactory* GetContainingBlueprintFactory(const ZEntityRef& p_EntityRef, uint64_t& p_OutSubEntityIndex) const override;

        void RequestUIFocus() override;
        void ReleaseUIFocus() override;

        bool CreateDDSTextureFromMemory(
            const void* p_Data, size_t p_DataSize, ScopedD3DRef<ID3D12Resource>& p_OutTexture, ImGuiTexture& p_OutImGuiTexture
        ) override;

        bool
        CreateDDSTextureFromFile(const std::string& p_Path, ScopedD3DRef<ID3D12Resource>& p_OutTexture, ImGuiTexture& p_OutImGuiTexture) override;

        bool CreateWICTextureFromMemory(
            const void* p_Data, size_t p_DataSize, ScopedD3DRef<ID3D12Resource>& p_OutTexture, ImGuiTexture& p_OutImGuiTexture
        ) override;

        bool
        CreateWICTextureFromFile(const std::string& p_Path, ScopedD3DRef<ID3D12Resource>& p_OutTexture, ImGuiTexture& p_OutImGuiTexture) override;

        bool CreateImGuiTextureSRV(ID3D12Resource* p_Texture, ImGuiTexture& p_OutImGuiTexture) override;

        void DestroyImGuiTextureSRV(ImGuiTexture& p_Texture) override;

        void DestroyImGuiTexture(ScopedD3DRef<ID3D12Resource>& p_Texture, ImGuiTexture& p_ImGuiTexture) override;

        // SDK-internal methods.
        IImGuiRenderer* GetImGuiRenderer() const;
        IDirectXTKRenderer* GetDirectXTKRenderer() const;
        ModLoader* GetModLoader() const;
        ui::ModSelector* GetUIModSelector() const;
        ui::Console* GetUIConsole() const;

        [[nodiscard]] bool IsEngineInitialized() const {
            return m_EngineInitialized;
        }

        uint8_t GetConsoleScanCode() const {
            return m_ConsoleScanCode;
        }

        uint8_t GetUIToggleScanCode() const {
            return m_UIToggleScanCode;
        }

        bool HasShownUIToggleWarning() const {
            return m_HasShownUIToggleWarning.load(std::memory_order_acquire);
        }

        void SetHasShownUIToggleWarning();

        bool PatchCodeInternal(
            const char* p_Pattern, const char* p_Mask, void* p_NewCode, size_t p_CodeSize, ptrdiff_t p_TargetOffset, void* p_OriginalCode
        );

        void UpdateSDKIni(const std::string& p_Section, const std::string& p_Key, const std::string& p_Value);

        // SDK-internal UI callback registry.
        using UICallback = std::function<void(bool p_HasFocus)>;
        void RegisterUICallback(void* p_Token, UICallback p_Callback);
        void UnregisterUICallback(void* p_Token);

        // Called by ModLoader when a mod completes registration.
        void OnModLoaded(const std::string& p_Name, IPluginInterface* p_Plugin, bool p_LiveLoad) const;
        void OnModUnloading(const std::string& p_Name, IPluginInterface* p_Plugin);
        void OnModUnloaded(const std::string& p_Name) const;

      private:
        void HandleEngineInitialized(bool p_SyncHostState);

        void LoadConfiguration();

        static void OnConsoleCommand(void* p_Context, TArray<ZString>& p_Args);

        static std::tuple<ZResourceIndex, ZRuntimeResourceID>
        LoadResourceFromBIN1(ResourceMem* p_ResourceMem, std::string_view p_MetaJson, std::function<void(ZResourcePending*)> p_Install);

        // Detours
        DECLARE_DETOUR_WITH_CONTEXT(ModSDK, bool, Engine_Init, void* th, void* a2);
        DECLARE_DETOUR_WITH_CONTEXT(ModSDK, void, SPassExecution_ExecutePass, SPassExecution* th, int32_t renderDeviceContextIndex);
        DECLARE_DETOUR_WITH_CONTEXT(ModSDK, void, ZKntStartingCheckpoint_Start, ZKntStartingCheckpoint* th);
        DECLARE_DETOUR_WITH_CONTEXT(ModSDK, void, ZEntitySceneContext_CreateScene, ZEntitySceneContext* th);

        bool m_UIEnabled = true;
        uint8_t m_ConsoleScanCode = 0x29;  // Grave / Tilde key
        uint8_t m_UIToggleScanCode = 0x57; // F11
        std::atomic<bool> m_HasShownUIToggleWarning = false;

        // The checkpoint the game starts at instead of its main menu, by name, from auto_load_checkpoint in sdk.ini's
        // [general] section. Every mission is in the one boot scene and starts at a checkpoint, so this starts one.
        // Only the first start is changed, so that the game's menus still work afterwards.
        std::string m_AutoLoadCheckpoint;
        bool m_AutoLoadCheckpointDone = false;

        uintptr_t m_ModuleBase;
        uint32_t m_SizeOfCode;
        uint32_t m_ImageSize;

        bool m_StartedUp = false;
        bool m_EngineInitialized = false;

        knt::host::HostServices* m_HostServices = nullptr;
        std::unique_ptr<::zknt::Hooks> m_Hooks;
        std::unique_ptr<::zknt::Functions> m_Functions;
        std::unique_ptr<::zknt::Globals> m_Globals;
        std::unique_ptr<::zknt::Events> m_Events;
        std::unique_ptr<rendering::ImGuiRenderer> m_ImGuiRenderer;
        std::shared_ptr<rendering::DirectXTKRenderer> m_DirectXTKRenderer;
        std::unique_ptr<ModLoader> m_ModLoader;
        std::unique_ptr<ui::ModSelector> m_ModSelector;
        std::unique_ptr<ui::MainMenu> m_MainMenu;
        std::unique_ptr<ui::Console> m_Console;

        std::mutex m_UICallbacksMutex;
        std::unordered_map<void*, UICallback> m_UICallbacks;
    };
}
