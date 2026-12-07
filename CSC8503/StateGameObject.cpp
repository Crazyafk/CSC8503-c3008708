#include "StateGameObject.h"
#include "./AI/StateMachines/StateMachine.h"
#include "./Physics/PhysicsObject.h"

using namespace NCL;
using namespace CSC8503;

StateGameObject::StateGameObject() {
	stateMachine = new StateMachine();
	counter = 0.0f;

	int state_goLeft = stateMachine->AddState([&](float dt, bool newState)->void {
		this->MoveLeft(dt);
	});
	int state_goRight = stateMachine->AddState([&](float dt, bool newState)->void {
		this->MoveRight(dt);
	});

	stateMachine->AddTransition(state_goLeft, state_goRight, [&]()->bool {
		return counter > 3.0f;
	});
	stateMachine->AddTransition(state_goRight, state_goLeft, [&]()->bool {
		return counter < 0.0f;
	});
}

StateGameObject::~StateGameObject() {
	delete stateMachine;
}

void StateGameObject::Update(float dt) {
	stateMachine->Update(dt);
}

void StateGameObject::MoveLeft(float dt) {
	GetPhysicsObject() -> AddForce({ -1 , 0 , 0 });
	counter += dt;
}

void StateGameObject::MoveRight(float dt) {
	GetPhysicsObject()->AddForce({ 1 , 0 , 0 });
	counter -= dt;
}