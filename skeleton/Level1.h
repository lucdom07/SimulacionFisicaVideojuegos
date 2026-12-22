#pragma once
#include "LevelScene.h"

class Level1 : public LevelScene {
public:
    explicit Level1(std::string name) : LevelScene(std::move(name)), bactAmbInter(gameConfigs::BACTERIA_1_INTER), bactSys(nullptr), bactGen(nullptr), petrolSys(nullptr), petrolGen(nullptr) {
    }

    void init() override {
        LevelScene::init();

        mCurrBactEating = false;

        // CREACIÓN SISTEMAS DE PARTÍCULAS
        bactSys = new ParticleSystem(ParticleSystem::ORGANISM);
        bactGen = new ParticleGenerator(gameConfigs::BACTERIA_GEN_1);
        bactSys->addParticleGen(bactGen);
        bactSys->setParticleGenState(bactGen, false);
        mPartSystems.push_back(bactSys);

        petrolSys = new ParticleSystem(ParticleSystem::POLLUTANT);
        petrolGen = new ParticleGenerator(gameConfigs::PETROL_GEN_1);
        petrolSys->addParticleGen(petrolGen);
        petrolSys->setParticleGenState(petrolGen, false);
        petrolSys->generateParticles(petrolGen, 300);
        mPartSystems.push_back(petrolSys);

        // Registro de partículas en el sistema de colisiones
        registerCollisionPairs(bactSys->getParticles(), petrolSys->getParticles());

        // Registra los organismos disponibles en el nivel en la UI de ImGUI para que pueda mostrar sus controles correspondientes
        mUI->addOrganism("Bacteria", bactSys, bactGen);
    }

    void update(double dt) override {
        LevelScene::update(dt);
    }

    void keyPress(unsigned char key, const physx::PxTransform& camera) override {
        LevelScene::keyPress(key, camera);
    }

    void cleanup() override {
        LevelScene::cleanup();
    }

    void checkNewAmbience() override {
        bool bactEat = mAmbience.oxygen >= bactAmbInter.oxygenInter.first && mAmbience.oxygen <= bactAmbInter.oxygenInter.second;
        std::cout << bactEat << '\n';
        // Si los cambios ambientales no afectan al estado de la bacteria, salimos y evitamos hacer un bucle innecesario
        if (mCurrBactEating == bactEat) return;
        mCurrBactEating = bactEat;
        std::vector<Particle*> bacts = bactSys->getParticles();
        for (Particle* p : bacts) {
            Organism* bacteria = static_cast<Organism*>(p);
            bacteria->setEatingState(mCurrBactEating);
        }
    }

private:
    gameConfigs::AmbienceIntervals bactAmbInter;
    // Indica si las bacterias actualmente pueden comer petróleo. Sirve para comprobar si el cambio ambiental al estado actual de las bacterias o no
    bool mCurrBactEating;
    ParticleSystem* bactSys;
    ParticleGenerator* bactGen;

    ParticleSystem* petrolSys;
    ParticleGenerator* petrolGen;
};

