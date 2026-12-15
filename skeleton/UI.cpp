#include "UI.h"
#include "imgui.h"
void UI::draw() {
    ImGui::Begin("My DearImGui Window");
    ImGui::Text("hello, world");
    ImGui::End();
}