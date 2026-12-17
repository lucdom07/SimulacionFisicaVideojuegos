#pragma once
#include "Scene.h"
#include "RenderUtils.hpp"
#include "UI.h"
#include "ParticleSystem.h"
#include "ParticleGenerator.h"
#include "GameConfigs.h"
#include "CollisionSystem.h"
#include <vector>
#include <iostream>

class Level1 : public Scene {
public:
    explicit Level1(std::string name) : Scene(std::move(name)), mUI(nullptr), collSys(nullptr), bactSys(nullptr) {
    }

    void init() override {
        mUI = new UI();
        collSys = new CollisionSystem();

        // CREACIÓN SISTEMAS DE PARTÍCULAS
        bactSys = new ParticleSystem(ParticleSystem::ORGANISM);
        bactGen = new ParticleGenerator(gameConfigs::BACTERIA_GEN_1);
        bactSys->addParticleGen(bactGen);
        bactSys->setParticleGenState(bactGen, false);
        partSys.push_back(bactSys);

        petrolSys = new ParticleSystem(ParticleSystem::POLLUTANT);
        petrolGen = new ParticleGenerator(gameConfigs::PETROL_GEN_1);
        petrolSys->addParticleGen(petrolGen);
        petrolSys->setParticleGenState(petrolGen, false);
        petrolSys->generateParticles(petrolGen, 300);
        partSys.push_back(petrolSys);

        // Registro de partículas en el sistema de colisiones
        std::vector<Particle*> bactParts = bactSys->getParticles();
        std::vector<Particle*> petrolParts = petrolSys->getParticles();
        for (Particle* b : bactParts) {
            for (Particle* p : petrolParts) {
                collSys->registerPair(b, p);
            }
        }

        // Añade los botones de organismos disponibles en el nivel a la UI de ImGUI
        mUI->addOrganismButton("Bacteria", bactSys, bactGen);
    }

    void update(double dt) override {
        for (ParticleSystem* s : partSys) {
            s->update(dt);
        }
        collSys->checkCollision();
    }

    void keyPress(unsigned char key, const physx::PxTransform& camera) override {

    }

    void cleanup() override {
        for (ParticleSystem* p : partSys) {
            delete p;
        }
        delete collSys;
        delete mUI;
    }

    void drawIMGUI() override {
        if (mUI)
        {
            mUI->draw();
        }
    }

private:
    UI* mUI;
    CollisionSystem* collSys;

    std::vector<ParticleSystem*> partSys;

    ParticleSystem* bactSys;
    ParticleGenerator* bactGen;

    ParticleSystem* petrolSys;
    ParticleGenerator* petrolGen;
};

