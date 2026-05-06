#include "menu.h"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

namespace ImGui {
    bool InputUint(const char *label, unsigned int *v, unsigned int step = 0, unsigned int step_fast = 0, const char *format = "%u", ImGuiInputTextFlags flags = 0) {
        return ImGui::InputScalar(label, ImGuiDataType_U32, (void*)v, (void*)&step, (void*)&step_fast, format, flags);
    }
}

MenuUpdates Menu::draw(Settings& settings) {
    MenuUpdates updates{};

    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
    if (!ImGui::Begin("Menu")) {
        ImGui::End();
        return updates;
    }

    if (ImGui::BeginTabBar("TabBar")) {

        if (ImGui::BeginTabItem("Settings")) {
            if (ImGui::CollapsingHeader("GTAO Parameters")) {
                auto& params{ settings.gtaoParams };
                ImGui::InputUint("Number of slices", &params.sliceNum, 1, 2);
                updates.isGtaoUpdated |= ImGui::IsItemDeactivatedAfterEdit();
                ImGui::InputUint("Number of samples per slice", &params.samplesPerSliceSide, 1, 2);
                updates.isGtaoUpdated |= ImGui::IsItemDeactivatedAfterEdit();
                ImGui::InputFloat("Effect radius", &params.nearFieldAoRadius);
                updates.isGtaoUpdated |= ImGui::IsItemDeactivatedAfterEdit();
                ImGui::InputFloat("Falloff start", &params.fallOffStartPerc);
                updates.isGtaoUpdated |= ImGui::IsItemDeactivatedAfterEdit();
                ImGui::InputFloat2("Radius bounds", &params.radiusBounds.x);
                updates.isGtaoUpdated |= ImGui::IsItemDeactivatedAfterEdit();
            }
            if (ImGui::CollapsingHeader("Temporal Reprojection Parameters")) {
                auto& params{ settings.reprojectionParams };
                ImGui::InputUint("Neighbor half size", &params.neighborHalfSize, 1, 2);
                updates.isReprojectionUpdated |= ImGui::IsItemDeactivatedAfterEdit();
                ImGui::InputFloat("Depth threshold", &params.depthThreshold, 0, 0, "%e");
                updates.isReprojectionUpdated |= ImGui::IsItemDeactivatedAfterEdit();
                ImGui::InputFloat("Normal threshold", &params.normalThreshold, 0, 0, "%e");
                updates.isReprojectionUpdated |= ImGui::IsItemDeactivatedAfterEdit();
                ImGui::InputFloat("Learning rate", &params.learningRate, 0, 0, "%e");
                updates.isReprojectionUpdated |= ImGui::IsItemDeactivatedAfterEdit();
            }
            if (ImGui::CollapsingHeader("Bilateral Filter Parameters")) {
                auto& params{ settings.filterParams };
                ImGui::InputUint("Filter half size", &params.filterHalfSize, 1, 2);
                updates.isFilterUpdated |= ImGui::IsItemDeactivatedAfterEdit();
                ImGui::InputFloat("Pixel sigma", &params.pixelSigma, 0, 0, "%e");
                updates.isFilterUpdated |= ImGui::IsItemDeactivatedAfterEdit();
                ImGui::InputFloat("Depth sigma", &params.depthSigma, 0, 0, "%e");
                updates.isFilterUpdated |= ImGui::IsItemDeactivatedAfterEdit();
            }

            ImGui::SeparatorText("General");
            ImGui::Checkbox("Temporal reprojection", &settings.isReprojectionEnabled);
            ImGui::Checkbox("Bilateral filter", &settings.isFilterEnabled);
            updates.isRestoreEnergyUpdated |= ImGui::Checkbox("Energy restore approximation", &settings.isRestoreEnergyEnabled);

            ImGui::Text("Render mode");
            renderMode = static_cast<int>(settings.mode);
            updates.isRenderModeUpdated |= ImGui::RadioButton("Albedo", &renderMode, static_cast<int>(RenderMode::Albedo));
            ImGui::SameLine();
            updates.isRenderModeUpdated |= ImGui::RadioButton("Albedo+AO", &renderMode, static_cast<int>(RenderMode::AlbedoPlusAo));
            ImGui::SameLine();
            updates.isRenderModeUpdated |= ImGui::RadioButton("AO", &renderMode, static_cast<int>(RenderMode::Ao));
            updates.isRenderModeUpdated |= ImGui::RadioButton("Normal", &renderMode, static_cast<int>(RenderMode::Normal));
            ImGui::SameLine();
            updates.isRenderModeUpdated |= ImGui::RadioButton("Depth", &renderMode, static_cast<int>(RenderMode::Depth));
            ImGui::SameLine();
            updates.isRenderModeUpdated |= ImGui::RadioButton("View position", &renderMode, static_cast<int>(RenderMode::ViewPosition));
            settings.mode = static_cast<RenderMode>(renderMode);

            ImGui::EndTabItem();
        }

        if (ImGui::BeginTabItem("About")) {
            ImGui::SeparatorText("Info");
            ImGui::TextWrapped("Custom implementation of the GTAO effect.");
            ImGui::TextWrapped("Made as a project for the \"Computer Graphics\" course.");
            ImGui::TextWrapped("Based on the original papers and the XeGTAO implementation.");
            ImGui::TextLinkOpenURL("Paper 1", "https://www.iryoku.com/downloads/Practical-Realtime-Strategies-for-Accurate-Indirect-Occlusion.pdf");
            ImGui::SameLine();
            ImGui::TextLinkOpenURL("Paper 2", "https://www.activision.com/cdn/research/Practical_Real_Time_Strategies_for_Accurate_Indirect_Occlusion_NEW%20VERSION_COLOR.pdf");
            ImGui::SameLine();
            ImGui::TextLinkOpenURL("XeGTAO", "https://github.com/GameTechDev/XeGTAO");

            ImGui::SeparatorText("Movement");
            ImGui::TextWrapped("Use WASD to move, EQ to go up and down and the arrow keys to look around.");

            ImGui::EndTabItem();
        }

        ImGui::EndTabBar();
    }

    ImGui::End();

    return updates;
}

void Menu::render() const {
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

bool Menu::wantInput() const { return ImGui::GetIO().WantCaptureKeyboard; }