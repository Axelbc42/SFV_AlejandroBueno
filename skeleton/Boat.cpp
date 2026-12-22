#include "Boat.h"
#include <cmath>
#include <iostream>

Boat::Boat(PxPhysics* physics, PxScene* scene, Vector3D pos, float mVel, float masa) :
	Particle(pos, Vector3D(0, 0, 0), Vector3D(0, 0, 0), masa), maxVel(mVel), _scene(scene) {
	wPos = physx::PxTransform(pos);
	sPos = physx::PxTransform(pos);

	if (renderItem) {	// Para que no se renderice la particula
		renderItem->release(); 
		renderItem = nullptr; 
	}

	_actor = physics->createRigidDynamic(PxTransform(PxVec3(pos.x, pos.y, pos.z)));

	// Formas FISICAS (colision): casco en el origen del actor, vela encima (misma pose que en el dibujo)
	PxShape* cascoF = CreateShape(PxBoxGeometry(2.0f, 0.25f, 2.0f));
	PxShape* velaF = CreateShape(PxBoxGeometry(0.1f, 2.0f, 1.0f));
	velaF->setLocalPose(PxTransform(PxVec3(0.0f, 2.25f, 0.0f)));
	_actor->attachShape(*cascoF);
	_actor->attachShape(*velaF);


	PxRigidBodyExt::setMassAndUpdateInertia(*_actor, masa);      // despues de adjuntar las formas
	_actor->setActorFlag(PxActorFlag::eDISABLE_GRAVITY, true);   // usamos nuestra gravedad
	_actor->setMaxLinearVelocity(mVel);
	_actor->setRigidDynamicLockFlags(PxRigidDynamicLockFlag::eLOCK_ANGULAR_X | PxRigidDynamicLockFlag::eLOCK_ANGULAR_Z);   // no vuelca
	scene->addActor(*_actor);

	Wood = new RenderItem(CreateShape(physx::PxBoxGeometry(2.0f, 0.25f, 2.0f)), &wPos, Vector4(0.45f, 0.25f, 0.15f, 1.0f));
	Sail = new RenderItem(CreateShape(physx::PxBoxGeometry(0.1f, 2.0f, 1.0f)), &sPos, Vector4(1.0f, 1.0f, 1.0f, 1.0f));
}

Boat::Boat() : Particle() {
	Wood = new RenderItem(CreateShape(physx::PxBoxGeometry(2.0f, 0.25f, 2.0f)), &pose, Vector4(0.45f, 0.25f, 0.15f, 1.0f));
	Sail = new RenderItem(CreateShape(physx::PxBoxGeometry(0.1f, 2.0f, 1.0f)), &pose, Vector4(1.0f, 1.0f, 1.0f, 1.0f));
}

Boat::~Boat() {
	if (Wood) { Wood->release(); Wood = nullptr; }
	if (Sail) { Sail->release(); Sail = nullptr; }
	if (_actor) {
		_scene->removeActor(*_actor);
		_actor->release();
		_actor = nullptr;
	}
}

void Boat::integrateEulerSI(double t) {
	PxTransform a = _actor->getGlobalPose();
	wPos = a;                                          // el casco esta en el origen del actor
	sPos = a * PxTransform(PxVec3(0.0f, 2.25f, 0.0f));
}

void Boat::rotateBoat(float angle) {
	PxTransform t = _actor->getGlobalPose();
	t.q = PxQuat(angle, PxVec3(0, 1, 0)) * t.q;
	_actor->setGlobalPose(t);
}
