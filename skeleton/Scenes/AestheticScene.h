#pragma once
#include "Scene.h"
#include "../RenderUtils.hpp"
#include <vector>
#include <iostream>
#include "../Particles/Particle.h"
#include "../Forces/BuoyancyGenerator.h"
#include "../Forces/GravityGenerator.h"
#include "../ForceRegistry.h"
class AestheticScene : public Scene {
public:
    explicit AestheticScene(std::string name) : Scene(std::move(name)), fReg(nullptr) {
    }

    void init() override {
        fReg = new ForceRegistry();

        // CREACIÓN PARTÍCULAS
        parts.push_back(new Particle(Vector3D(0.f, -1.f, 0.f), Vector3D(), Vector3D(1.f, 1.f, 1.f), 500.f, -1, 5.f, 10.f, 5.f));
        parts.push_back(new Particle(Vector3D(50.f, -1.f, 0.f), Vector3D(), Vector3D(1.f, 0.6f, 0.3f), 2000.f, -1, 10.f, 10.f, 10.f));

        // CREACIÓN FUERZAS
        buoyancy = new BuoyancyGenerator(0.f, 3.f, 1000.f);
        fReg->registerPair(parts[0], buoyancy);
        fReg->registerPair(parts[1], buoyancy);
        forces.push_back(buoyancy);
        GravityGenerator* grav = new GravityGenerator(9.81f);
        fReg->registerPair(parts[0], grav);
        fReg->registerPair(parts[1], grav);
        forces.push_back(grav);
    }

    void update(double dt) override {
        fReg->applyForce(dt);
        for (Particle* p : parts) {
            p->integrateSemiEuler(dt);
        }
    }

    void keyPress(unsigned char key, const physx::PxTransform& camera) override {

    }

    void cleanup() override {
        delete fReg;
        for (ForceGenerator* f : forces) {
            delete f;
        }
        for (Particle* p : parts) {
            delete p;
        }
    }

private:
    BuoyancyGenerator* buoyancy;
    std::vector<ForceGenerator*> forces;
    std::vector<Particle*> parts;
    ForceRegistry* fReg;
};