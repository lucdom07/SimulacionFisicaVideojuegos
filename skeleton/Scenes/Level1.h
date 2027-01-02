#pragma once
#include "LevelScene.h"

class Level1 : public LevelScene {
public:
    explicit Level1(std::string name) : LevelScene(std::move(name)), bactAmbInter(gameConfigs::BACTERIA_1_INTER) {
    }

    void init() override {
        LevelScene::init();

        // CREACIÓN SISTEMAS DE PARTÍCULAS
        ParticleSystem* pseudomonaSys = new ParticleSystem(ParticleSystem::ORGANISM, GameParticle::DIESEL, GameParticle::PSEUDOMONAS);
        addOrganismToScene("Bacteria Pseudomona Putida", pseudomonaSys, new ParticleGenerator(gameConfigs::BACTERIA_GEN_1));
        ParticleSystem* petrolSys = new ParticleSystem(ParticleSystem::POLLUTANT, GameParticle::DIESEL);
        ParticleGenerator* petrolGen = new ParticleGenerator(gameConfigs::PETROL_GEN_1);
        addPollutantToScene(petrolSys, petrolGen);
        petrolSys->generateParticles(petrolGen, 300);

        // Registro de partículas en el sistema de colisiones
        registerCollisionPairs(pseudomonaSys->getParticles(), petrolSys->getParticles());
    }

    void update(double dt) override {
        LevelScene::update(dt);
    }

    void keyPress(unsigned char key, const physx::PxTransform& camera) override {
        if (key == 'p' || key == 'P') {
            mOrgSys[0]->setParticleGenState(mOrgGens[0], true);
        }
    }

    void cleanup() override {
        LevelScene::cleanup();
    }

    void checkNewAmbience() override {
        bool newEat = mAmbience.oxygen >= bactAmbInter.oxygenInter.first && mAmbience.oxygen <= bactAmbInter.oxygenInter.second;
        checkIfStateChanged(newEat, 0);
    }

private:
    gameConfigs::AmbienceIntervals bactAmbInter;
};

