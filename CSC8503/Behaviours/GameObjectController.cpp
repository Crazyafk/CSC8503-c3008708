#include "GameObjectController.h"

using namespace NCL::CSC8053;

void GameObjectController::Update(float dt) {
	if (!controller) return;
	if (!physics) return;

	float frameForce = force * dt;
	float forwardInput = controller->GetNamedAxis("Forward");
	physics->AddForce(Vector3(0, 0, forwardInput * frameForce));
}