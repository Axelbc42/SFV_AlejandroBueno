#pragma once
#include "RenderUtils.hpp"
#include "Vector3D.h"

enum Type
{
	SPHERE,
	CUBE,
	PLANE
};

class Particle
{
public:
	Particle(Vector3D Pos, Vector3D Vel, Vector3D Acc = Vector3D(0,0,0), float m = 0.1f, float r = 1, float lifeTime = 0.0f, Vector4 color = Vector4(1, 0, 0, 1), double damping = 0.99, Type type = SPHERE);
	Particle();
	~Particle();

	void activate(Vector3D Pos, Vector3D Vel, float m, float r, double Damping, float life, Vector4 color);
	void deactivate();

	Particle(const Particle&) = delete;
	Particle& operator=(const Particle&) = delete;

	void integrateEuler(double t);
	virtual void integrateEulerSI(double t);
	void integrateVerlet(double t);

	virtual void addForce(const Vector3D& f) { force = force + f; }
	virtual float getMass() const { return mass; }
	virtual Vector3D getVel() const { return vel; }
	virtual Vector3D getPos() const { return Vector3D(pose.p.x, pose.p.y, pose.p.z); }

	bool updateLife(double t);
	bool isAlive() const { return alive; }

protected:
	Vector3D vel;
	Vector3D acc;
	Vector3D force;
	float mass;
	float invMass;
	double damping;
	bool firstVerletStep = true;
	float lifeTime;
	float life = 0.0f;
	bool alive = true;

	physx::PxTransform pose;	// A renderItem le pasaremos la direccion de este pose, para que se actualice automaticamente
	physx::PxVec3 prevPos;		// Solo necesario para Verlet
	RenderItem* renderItem = nullptr;
};
