#pragma once
#include "SolidRigidScene.h"
class GeneradorFuerzaSR;
class AestheticSRScene :
    public SolidRigidScene
{
public:
public:
    AestheticSRScene();
    ~AestheticSRScene() {};

    void start() override;
    void update(float t) override;
    void cleanup() override;
    void keyPress(unsigned char key) override;
private:
    SolidoRigido* createStaticSR(PxPhysics* physics, PxScene* scene, PxTransform pose, Vector3 mitades, Vector4 color);

    SolidRigidSystem* _sistema;
    SolidoRigido* _suelo;
    SolidoRigido* _quat;

    std::vector<GeneradorFuerzaSR*> _SRforces;
};

