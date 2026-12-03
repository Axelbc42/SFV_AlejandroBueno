#include "BuoyancyForceGenerator.h"

BuoyancyForceGenerator::BuoyancyForceGenerator(float h, float V, float d, Particle* liquid_particle, float damping) :
    _height(h), _volume(V), _liquid_density(d), _liquid_particle(liquid_particle), _waterDamping(damping) {}

BuoyancyForceGenerator::BuoyancyForceGenerator(float h, float V, float d, Vector3D pY, float damping, float separation) :
    _height(h), _volume(V), _liquid_density(d), _pos(pY), _waterDamping(damping), _separation(separation) {}


void BuoyancyForceGenerator::updateForce(Particle* p, double dt) {
    Vector3D ref;
    if (_liquid_particle != nullptr)
        ref = _liquid_particle->getPos();
    else
        ref = _pos;

    Vector3D pPos = p->getPos();

    // Solo se aplica si la partícula está dentro del cuadrado de la celda en XZ
    if (_separation > 0.0f) {
        float dx = pPos.x - ref.x;
        float dz = pPos.z - ref.z;
        if (dx < -_separation || dx >= _separation || dz < -_separation || dz >= _separation)
            return;
    }

    float h = p->getPos().y;
    float h0;
    if (_liquid_particle != nullptr)
        h0 = _liquid_particle->getPos().y;
    else
		h0 = _pos.y;

    Vector3 f(0, 0, 0);
    float immersed = 0.0;
    if (h - h0 > _height * 0.5) 
        immersed = 0.0;
    else if (h0 - h > _height * 0.5)
        immersed = 1.0;
    else 
        immersed = (h0 - h) / _height + 0.5;

    f.y = _liquid_density * _volume * immersed - p->getVel().y * _waterDamping;

    p->addForce(f);
}