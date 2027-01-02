#include "UI.h"
#include "imgui.h"
#include "./Particles/ParticleSystem.h"
#include "./Particles/ParticleGenerator.h"
#include "./Scenes/LevelScene.h"

void UI::draw() {
    ImGui::Begin("My DearImGui Window");
    ImGui::Text("Condiciones ambientales");
    if (ImGui::SliderFloat("Oxígeno", &mScene->getAmbience().oxygen, 0.f, 100.f)) {
        mScene->checkNewAmbience();
    }
    ImGui::Text("Organismos");
    ImGui::SameLine();
    for (OrganismButton& org : organismsButtons) {
        if (ImGui::Button(org.text.c_str())) {
            org.system->setParticleGenState(org.generator, true);
        }
    }
    
    for (auto [name, org] : orgSys) {
        if (orgSys[name].second->isActive()) {
            Vector3& pos = orgSys[name].second->getEmitPos();
            static float dragPos[2] = { pos.x, pos.z };
            std::string label = "Posición generación de " + name;
            ImGui::DragFloat2(label.c_str(), dragPos, 0.2f, -300.f, 300.f);
            pos.x = dragPos[0];
            pos.z = dragPos[1];
        }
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