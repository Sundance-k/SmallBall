#include "pch.h"
#include "SmallBall.h"

void SmallBall::RenderSettings() {
    ImGui::TextUnformatted("A cool small plugin");

    CVarWrapper enableCvar = cvarManager->getCvar("smallBall_enabled");
    if (!enableCvar) { return; }
    bool enabled = enableCvar.getBoolValue();
    if (ImGui::Checkbox("Enable plugin", &enabled)) {
        enableCvar.setValue(enabled);
    }
    if (ImGui::IsItemHovered()) {
        ImGui::SetTooltip("Toggle Small Ball Plugin");
    }

    CVarWrapper sizeCvar = cvarManager->getCvar("smallBall_size");
    if (!sizeCvar) { return; }
    float size = sizeCvar.getFloatValue();
    if (ImGui::SliderFloat("Ball Size", &size, 0.2, 2.0, "%.05f")) {
        sizeCvar.setValue(size);
    }
    if (ImGui::IsItemHovered()) {
        std::string hoverText = "size is " + std::to_string(size);
        ImGui::SetTooltip(hoverText.c_str());
    }




    if (ImGui::Button("Apply")) {
        gameWrapper->Execute([this](GameWrapper* gw) {
            cvarManager->executeCommand("smallBall");
            });
    }

    if (ImGui::IsItemHovered()) {
        ImGui::SetTooltip("Apply Changes");
    }
}