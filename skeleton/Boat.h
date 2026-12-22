#pragma once
#include "Particle.h"
#include "Practica5/SolidoRigido.h"

class Boat : public Particle
{
public:
	Boat(PxPhysics* physics, PxScene* scene, Vector3D pos, float maxVel, float masa);
	Boat();
	~Boat();	// scene->removeActor(*_actor); _actor->release();

	void integrateEulerSI(double t) override;
	void rotateBoat(float angle);
	Vector3D getRotDir() const { PxVec3 d = _actor->getGlobalPose().q.rotate(PxVec3(0, 0, -1)); return Vector3D(d.x, d.y, d.z); }

	void addForce(const Vector3D& f) override { _actor->addForce(PxVec3(f.x, f.y, f.z)); }
	float getMass() const override { return _actor->getMass(); }
	Vector3D getVel() const override { PxVec3 v = _actor->getLinearVelocity(); return Vector3D(v.x, v.y, v.z); }
	Vector3D getPos() const override { PxVec3 p = _actor->getGlobalPose().p; return Vector3D(p.x, p.y, p.z); }
	Vector3D getSailNormal() const { PxVec3 normal = _actor->getGlobalPose().q.rotate(PxVec3(1, 0, 0)); return Vector3D(normal.x, normal.y, normal.z); }

private:
	float maxVel;
	RenderItem* Wood = nullptr;
	RenderItem* Sail = nullptr;

	physx::PxTransform wPos;
	physx::PxTransform sPos;

	PxScene* _scene = nullptr;
	PxRigidDynamic* _actor = nullptr;
};

