#pragma once
#include "../../CSC8503CoreClasses/Physics/PhysicsObject.h"
#include "../../NCLCoreClasses/KeyboardMouseController.h"

using namespace NCL::CSC8503;

namespace NCL::CSC8053 {
	class GameObjectController {
	public:
		GameObjectController(PhysicsObject* _physics, const Controller& _controller)
			: physics(_physics), controller(&_controller) { }
		~GameObjectController() = default;
		void Update(float dt);
	protected:
		float force = 10000.0f;
		PhysicsObject* physics;
		const Controller* controller;
	};
}