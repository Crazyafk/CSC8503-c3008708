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

	Transform& t = object->GetTransform();

	float frameForce = force * dt;
	Vector3 relativeForce = Vector3(
		controller->GetNamedAxis("Sidestep") * -frameForce,
		0, 
		controller->GetNamedAxis("Forward") * frameForce);

	float yaw = camera->GetYaw();
	if (yaw > 180) yaw -= 180;
	else yaw += 180;

	t.SetOrientation(Quaternion::EulerAnglesToQuaternion(0, yaw, 0));
	physics->AddForce(Quaternion::RotateVector(relativeForce, t.GetOrientation()));
	camera->UpdateCamera(dt);
}

void GameObjectController::PostPhysicsUpdate() {
	if (!object) return;
	if (!controller) return;
	if (!physics) return;
	if (!camera) return;

	Transform& t = object->GetTransform();
	camera->PositionToLookTowards(t.GetPosition(), camOffsetDist);
}