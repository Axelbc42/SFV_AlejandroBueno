#pragma once
#include "Scene.h"
#include "RenderUtils.hpp"
#include <vector>
#include <memory>
#include "Particle.h"
#include "Boat.h"
#include "Practica5/SistemaSolidoRigido.h"
#include "Practica5/SolidoRigido.h"

extern physx::PxPhysics* gPhysics;
extern physx::PxScene* gScene;

class SceneProyect : public Scene {
public:
    explicit SceneProyect(std::string name) : Scene(std::move(name)) {}

    void init() override {
        //  ---------- Barco ---------- 
        boat = new Boat(gPhysics, gScene, Vector3D(40, 2, 40), 3.0f, 70.0f);   // pos, maxVel, masa

        //  ---------- Gravedad ---------- 
        _gravityG = new GravityGenerator(Vector3D(0, -9.8, 0));
		_registry.add(boat, _gravityG);

        //  ---------- Mar ---------- 
        seaTr.assign(seaWidth * seaWidth, physx::PxTransform(physx::PxVec3(0, 0, 0)));
        seaItems.assign(seaWidth * seaWidth, nullptr);
        float gridHalf = (seaWidth - 1) * cellSize * 0.5f;

        for (int x = 0; x < seaWidth; x++) {
            for (int z = 0; z < seaWidth; z++) {
                int i = x * seaWidth + z;
                seaTr[i].p = physx::PxVec3(x * cellSize - gridHalf, 0.0f, z * cellSize - gridHalf);

                seaItems[i] = new RenderItem(
                    CreateShape(physx::PxBoxGeometry(cellSize * 0.5f, 0.25f, cellSize * 0.5f)),
                    &seaTr[i],
                    Vector4(0.2f, 0.5f, 1.0f, 1.0f));

                BuoyancyForceGenerator* _buoyancy = new BuoyancyForceGenerator(0.5f, 1.5f , 1000, seaTr[i].p, 180.0f, cellSize / 2);
				waves.push_back(_buoyancy);
                _registry.add(boat, _buoyancy);
            }
        }

		//  ---------- Vientos y tornados ---------- 
        float seaHalf = seaWidth * cellSize * 0.5f;
        float maxDist = seaHalf * 0.7f * 2;
        auto niebla = std::make_unique<ParticleSystem>(3600, maxDist);
        niebla->addEmitter(ParticleGenerator(
            Vector3D(0, 2, 0), Vector3D(seaHalf, 1.5f, seaHalf),
            true, Vector3D(0, 0.5f, 0), Vector3D(0.5f, 0.3f, 0.5f),
            5, 2,
            6.0f, 1.0f,
            0.05f, 0.99,
            Vector4(0.8f, 0.8f, 0.8f, 0.15f)));
        niebla->addForceGenerator(std::make_shared<TornadoGenerator>(Vector3D(0, 1.5f, 0), 10.0f, 0.5f, 2.0f, 0.0f, 10.0f));

        Vector3D corners[4] = {
            Vector3D(-seaHalf, 2, -seaHalf),
            Vector3D(seaHalf, 2, -seaHalf),
            Vector3D(seaHalf, 2,  seaHalf),
            Vector3D(-seaHalf, 2,  seaHalf)
        };

        for (int i = 0; i < 4; i++) {
            Vector3D d = corners[(i + 1) % 4] - corners[i];
            Vector3D windVel = d * 0.1f;

            niebla->addForceGenerator(std::make_shared<WindGenerator>(windVel, corners[i], seaHalf, 1.0f, 2.0f));
        }

        niebla->addBoat(boat);
        systems.push_back(std::move(niebla));

        //  ---------- Mareas ---------- 
        _mareas = new GravityGenerator(Vector3D(-0.5, 0, -0.5));
        _registry.add(boat, _mareas);

        // ---------- Rocas ---------- 
        struct RocaDef { float x, z, rx, ry, rz, giro; };
        const RocaDef rocas[5] = {
            { -30.0f, -20.0f, 2.0f, 2.5f, 2.0f, 0.3f },
            { -10.0f,  25.0f, 3.0f, 1.5f, 2.0f, 1.0f },
            {  15.0f, -35.0f, 1.5f, 3.0f, 1.5f, 0.7f },
            {  25.0f,   5.0f, 2.5f, 2.0f, 3.0f, 2.0f },
            { -40.0f,  35.0f, 2.0f, 2.0f, 2.0f, 0.5f }
        };

        for (const auto& r : rocas) {
            PxQuat giro(r.giro, PxVec3(0.0f, 1.0f, 0.0f));          // giro sobre Y para que no se vean alineadas
            _rocas.push_back(SistemaSolidoRigido::crearCajaEstatica(
                gPhysics, gScene,
                PxTransform(PxVec3(r.x, 0.0f, r.z), giro),          // centro a la altura del mar
                Vector3(r.rx, r.ry, r.rz),                          // semidimensiones
                Vector4(0.35f, 0.33f, 0.30f, 1.0f)));               // Color piedra
        }
    }

    void update(double dt) override {
        time += dt;

        for (auto& s : systems)
            s->update(dt);

        // Mueve el mar
        for (int x = 0; x < seaWidth; x++) {
            for (int z = 0; z < seaWidth; z++) {
                float distance = (x + z);
                float offset = std::sin(time * waveSpeed + distance * waveFrequency) * waveMaxHeight;
                seaTr[x * seaWidth + z].p.y = offset;
            }
        }

        for (int i = 0; i < waves.size(); i++) {
            waves[i]->changeY(seaTr[i].p.y);
        }

        _registry.updateForces(dt);

        if (_followBoat) {
            Vector3D p = boat->getPos();
            PxVec3 objetivo(p.x, p.y + 2.0f, p.z);
            Camera* cam = GetCamera();
            cam->setEye(objetivo - cam->getDir() * _camDist);
        }
    }

    void keyPress(unsigned char key, const physx::PxTransform& camera) override {
        switch (key) {
        case 'j':
            boat->rotateBoat(ROTATION_ANGLE);
            break;
        case 'l':
            boat->rotateBoat(-ROTATION_ANGLE);
            break;
        case 'c': 
            _followBoat = !_followBoat; 
            break;
        case 'z': 
            _camDist = (std::max)(5.0f, _camDist - 2.0f); 
            break;
        case 'x': 
            _camDist += 2.0f; 
            break;
        default:
            break;
        }
    }

    void cleanup() override {
        systems.clear();

        for (auto* item : seaItems)
            item->release();
        seaItems.clear();
        seaTr.clear();

		_registry.destroy();

		delete boat;
		boat = nullptr;

        for (auto* r : _rocas) delete r;
        _rocas.clear();

        delete boat;
        boat = nullptr;
    }

private:
    std::vector<std::unique_ptr<ParticleSystem>> systems;

    int   seaWidth = 50;
    float cellSize = 2.0f;
    float waveSpeed = 0.75;
    float waveFrequency = 0.5f;
    float waveMaxHeight = 0.5f;
    float time = 0.0f;
	const float ROTATION_ANGLE = physx::PxPi / 8.0f;    // 22.5 grados

    std::vector<physx::PxTransform> seaTr;      // un transform por celda
    std::vector<RenderItem*> seaItems;          // un RenderItem por celda
    std::vector<BuoyancyForceGenerator*> waves;  // un ForceGenerator por celda
    std::vector<SolidoRigido*> _rocas;

    GravityGenerator* _gravityG;
	GravityGenerator* _mareas;

    Boat* boat = nullptr;

    ParticleForceRegistry _registry;

    bool _followBoat = true;
    float _camDist = 20.0f;
};