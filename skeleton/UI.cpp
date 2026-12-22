#include "UI.h"
#include "imgui.h"
#include "ParticleSystem.h"
#include "ParticleGenerator.h"
#include "LevelScene.h"

void UI::draw() {
    ImGui::Begin("My DearImGui Window");
    ImGui::Text("hello, world");
    if (ImGui::SliderFloat("Oxygen", &mScene->getAmbience().oxygen, 0.f, 100.f)) {
        mScene->checkNewAmbience();
    }
    for (OrganismButton& org : organismsButtons) {
        if (ImGui::Button(org.text.c_str())) {
            org.system->setParticleGenState(org.generator, true);
        }
    }
    if (orgSys["Bacteria"].second->isActive()) {
        Vector3& pos = orgSys["Bacteria"].second->getEmitPos();
        ImGui::SliderFloat("Bacteria x position", &pos.x, -200.f, 200.f);
        ImGui::SliderFloat("Bacteria z position", &pos.z, -200.f, 200.f);
    }
    ImGui::End();
}

void UI::addOrganism(std::string t, ParticleSystem* s, ParticleGenerator* g) {
    orgSys.insert({ t, std::make_pair(s, g)});
    addOrganismButton(t, s, g);
}

void UI::addOrganismButton(std::string t, ParticleSystem* s, ParticleGenerator* g) {
    organismsButtons.push_back(OrganismButton{ t, s, g });
}