#include "pch.h"
#include "SmallBall.h"

void SmallBall::RenderSettings() {
    //declaration text
    ImGui::TextUnformatted("A cool small plugin");

    //tickbox
    CVarWrapper enableCvar = cvarManager->getCvar("smallBall_enabled");
    if (!enableCvar) { return; }
    bool enabled = enableCvar.getBoolValue();
    if (ImGui::Checkbox("Enable plugin", &enabled)) {
        enableCvar.setValue(enabled);
    }
    if (ImGui::IsItemHovered()) {
        ImGui::SetTooltip("Toggle Small Ball Plugin");
    }

    //ball size slider
    CVarWrapper sizeCvar = cvarManager->getCvar("smallBall_size");
    if (!sizeCvar) { return; }
    float size = sizeCvar.getFloatValue();
    if (ImGui::SliderFloat("Ball Size", &size, 0.2, 2.0, "%.2f")) {
        sizeCvar.setValue(size);
    }
    if (ImGui::IsItemHovered()) {
        std::string hoverText = "Size is :" + std::to_string(size);
        ImGui::SetTooltip(hoverText.c_str());
    }

    //combo box
    const char* items[] = { "AAAA", "BBBB", "CCCC", "DDDD", "EEEE", "FFFF", "GGGG", "HHHH", "IIII", "JJJJ", "KKKK", "LLLLLLL", "MMMM", "OOOOOOO" };
    static int item_selected_idx = 1;

    CVarWrapper typeCvar = cvarManager->getCvar("smallBall_type");
    if (!typeCvar) { return; }
    const char* combo_preview_value = items[item_selected_idx];
    if (ImGui::BeginCombo("Ball Type", combo_preview_value, 0))
    {
        for (int n = 0; n < IM_ARRAYSIZE(items); n++)
        {
            const bool is_selected = (item_selected_idx == n);
            if (ImGui::Selectable(items[n], is_selected))
                item_selected_idx = n;

            // Set the initial focus when opening the combo (scrolling + keyboard navigation focus)
            if (is_selected)
                ImGui::SetItemDefaultFocus();
        }
        ImGui::EndCombo();
    }

    //Apply button
    if (ImGui::Button("Apply")) {
        gameWrapper->Execute([this](GameWrapper* gw) {
            cvarManager->executeCommand("smallBall");
            });
    }

    if (ImGui::IsItemHovered()) {
        ImGui::SetTooltip("Apply Changes");
    }
    
    //text box (explain ball sizes/physics issues)
    ImGui::Spacing();
    ImGui::Text("dear imgui says hello!");
    ImGui::Spacing();

    ImGui::TextWrapped(
        "This text should automatically wrap on the edge of the window. The current implementation "
        "for text wrapping follows simple rules suitable for English and possibly other languages."
        );
}