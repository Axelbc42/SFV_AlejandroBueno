#pragma once

#include "ForceGenerator.h"

class BuoyancyForceGenerator :public ForceGenerator {
public:
    BuoyancyForceGenerator(float h, float V, float d, Particle* liquid_particle, float damping);
    BuoyancyForceGenerator(float h, float V, float d, Vector3D pY, float damping, float separation);
    virtual ~BuoyancyForceGenerator() {}

    virtual void updateForce(Particle* particle, double dt);

	void changeY(float newY) { _pos.y = newY; }

protected:
    float _height;
    float _volume;
    float _liquid_density;

    Particle* _liquid_particle = nullptr;
	Vector3D _pos = Vector3D(0, 0, 0);
    float _separation;

    float _waterDamping;
};