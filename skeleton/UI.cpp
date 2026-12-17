#include "UI.h"
#include "imgui.h"
#include "ParticleSystem.h"
#include "ParticleGenerator.h"

void UI::draw() {
    ImGui::Begin("My DearImGui Window");
    ImGui::Text("hello, world");
    for (OrganismButton& org : organismsButtons) {
        if (ImGui::Button(org.text.c_str())) {
            org.system->setParticleGenState(org.generator, true);
        }
    }
    ImGui::End();
}

void UI::addOrganismButton(std::string t, ParticleSystem* s, ParticleGenerator* g) {
    organismsButtons.push_back(OrganismButton{ t, s, g });
}