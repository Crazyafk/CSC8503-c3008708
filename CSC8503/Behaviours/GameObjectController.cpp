#include "GameObjectController.h"

using namespace NCL::CSC8053;

GameObjectController::GameObjectController(GameObject* _object, PhysicsObject* _physics, Controller& _controller, Camera& _camera)
	: object(_object), physics(_physics), controller(&_controller), camera(&_camera) {

	//----Camera Init

	Transform& t = object->GetTransform();

	Vector3 pos = t.GetPosition();
	Quaternion rot = t.GetOrientation();
	Vector3 rotatedOffset = Quaternion::RotateVector(initialCamOffset, rot);
	camOffsetDist = Vector::Length(initialCamOffset);

	camera->SetPosition(pos + rotatedOffset);
	camera->LookTowards(pos);

	camera->SetController(*controller, false, true, true);
}

void GameObjectController::Update(float dt) {
	if (!object) return;
	if (!controller) return;
	if (!physics) return;
	if (!camera) return;

	// Forward
	float frameForce = force * dt;
	float forwardInput = controller->GetNamedAxis("Forward");
	physics->AddForce(Vector3(0, 0, forwardInput * frameForce));

	// Camera
	camera->UpdateCamera(dt);
	Vector3 pos = object->GetTransform().GetPosition();
	camera->PositionToLookTowards(pos, camOffsetDist);
}