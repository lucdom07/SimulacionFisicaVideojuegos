#pragma once
#include "Scene.h"
#include "RenderUtils.hpp"
#include "UI.h"
#include "ParticleSystem.h"
#include "ParticleGenerator.h"
#include "GameConfigs.h"
#include <vector>
#include <iostream>

class Level1 : public Scene {
public:
    explicit Level1(std::string name) : Scene(std::move(name)), mUI(new UI()), bactSys(nullptr) {
    }

    void init() override {
        // CREACIÓN SISTEMAS DE PARTÍCULAS
        bactSys = new ParticleSystem(true);
        bactSys->addParticleGen(new ParticleGenerator(gameConfigs::BACTERIA_GEN_1));
        partSys.push_back(bactSys);

        petrolSys = new ParticleSystem(true);
        petrolSys->addParticleGen(new ParticleGenerator(gameConfigs::PETROL_GEN_1));
        partSys.push_back(petrolSys);
    }

    void update(double dt) override {
        for (ParticleSystem* s : partSys) {
            s->update(dt);
        }
    }

    void keyPress(unsigned char key, const physx::PxTransform& camera) override {

    }

    void cleanup() override {
        for (ParticleSystem* p : partSys) {
            delete p;
        }
    }

    void drawIMGUI() override {
        if (mUI)
        {
            mUI->draw();
        }
    }

private:
    UI* mUI;
    std::vector<ParticleSystem*> partSys;
    ParticleSystem* bactSys;
    ParticleSystem* petrolSys;
};

