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
    explicit Level1(std::string name) : Scene(std::move(name)), mUI(new UI()) {
    }

    void init() override {
        // CREACIÓN SISTEMAS DE PARTÍCULAS
        partSys.push_back(new ParticleSystem(true));
        partSys[0]->addParticleGen(new ParticleGenerator(gameConfigs::BACTERIA_GEN_1));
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
};

