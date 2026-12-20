#pragma once
#include "../../CSC8503CoreClasses/GameObject.h"
#include "../../CSC8503CoreClasses/Transform.h"
#include "../../CSC8503CoreClasses/Physics/PhysicsObject.h"
#include "../../NCLCoreClasses/KeyboardMouseController.h"
#include "../../NCLCoreClasses/Camera.h"

using namespace NCL::CSC8503;

namespace NCL::CSC8053 {
	class GameObjectController : public Behaviour {
	public:
		GameObjectController(GameObject* _object, PhysicsObject* _physics, Controller& _controller, Camera& _camera);
		~GameObjectController() = default;
		void Update(float dt) override;
		void PostPhysicsUpdate() override;
	protected:
		float force = 10000.0f;
		GameObject* object;
		PhysicsObject* physics;
		Controller* controller;
		Camera* camera;

		const Vector3 initialCamOffset = { 0, 5, -10 };
		float camOffsetDist;
	};
}