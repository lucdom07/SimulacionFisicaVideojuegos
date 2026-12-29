#include "SceneManager.h"
#include <iostream>

void SceneManager::initSRScenes(physx::PxPhysics* physics, physx::PxScene* scene) {
    for (auto [name, SRscene] : m_SRfactories) {
        SRscene->init(physics, scene);
    }
}

// Solicita el cambio de escena. Si el nombre no está registrado, se escribe
// un error en stderr y la solicitud se ignora.
void SceneManager::changeScene(const std::string& name) {
    if (m_factories.find(name) == m_factories.end()) {
        std::cerr << "[SceneManager Error] Escena no registrada: " << name << "\n";
        return;
    }
    m_pendingSceneName = name;
    m_hasPendingChange = true;
}

// Realiza la transición a la escena pendiente: limpia la escena actual,
// crea la nueva usando la fábrica y la inicializa.
void SceneManager::applyPendingSceneChange() {
    if (!m_hasPendingChange) return;

    if (m_currentScene) {
        m_currentScene->cleanup();
        // Si hay una escena de sólidos rígidos, se limpia y desactiva
        if (m_SRcurrentScene) {
            m_SRcurrentScene->cleanup();
            m_SRcurrentScene->setActive(false);
        }
    }

    m_currentScene = m_factories[m_pendingSceneName]();
    // Si hay una escena de sólidos rígidos, la guardamos para activarla. Si no, se pone nullptr
    (m_SRfactories.find(m_pendingSceneName) != m_SRfactories.end()) ? 
        m_SRcurrentScene = m_SRfactories[m_pendingSceneName] : m_SRcurrentScene = nullptr;
    
    if (m_currentScene) {
        m_currentScene->init();
        // Si hay una escena de sólidos rígidos, se inicializa con start y se activa
        if (m_SRcurrentScene) {
            m_SRcurrentScene->start();
            m_SRcurrentScene->setActive(true);
        }
        std::cout << "[SceneManager] Escena cargada: " << m_pendingSceneName << "\n";
    }

    m_hasPendingChange = false;
    m_pendingSceneName.clear();
}

// Llamada por frame: aplica el cambio pendiente antes de actualizar la escena
// para evitar modificar la escena mientras está siendo usada.
void SceneManager::update(double dt) {
    if (m_hasPendingChange) {
        applyPendingSceneChange();
    }

    if (m_currentScene) {
        m_currentScene->update(dt);
    }
    if (m_SRcurrentScene) {
        m_SRcurrentScene->update(dt);
    }
}

// Reenvía eventos de teclado a la escena actual. Mantener este método simple
// permite centralizar atajos globales si se desea en el futuro.
void SceneManager::keyPress(unsigned char key, const physx::PxTransform& cameraTransform) {
    // Teclas globales de navegación entre prácticas
    if (key == 'V') {
        changeScene("EscenaVacia");
        return; // Consumimos el evento para que no interfiera con la escena
    }
    else if (key == 'q') {
        changeScene("Debug");
        return; // Consumimos el evento para que no interfiera con la escena
    }
    else if (key == '1') {
        changeScene("Level1");
        return; // Consumimos el evento para que no interfiera con la escena
    }

    // Si no es una tecla de navegación global, se la pasamos a la escena activa
    if (m_currentScene != nullptr) {
        m_currentScene->keyPress(key, cameraTransform);
    }

    if (m_SRcurrentScene) {
        m_SRcurrentScene->keyPress(key);
    }
}

void SceneManager::drawIMGUI() {
    if (m_currentScene != nullptr) {
        m_currentScene->drawIMGUI();
    }
}