#include "TutorialGame.h"
#include "GameWorld.h"
#include "Debug.h"

#include "./Physics/PhysicsObject.h"
#include "./Physics/PositionConstraint.h"
#include "./Physics/OrientationConstraint.h"

#include "RenderObject.h"
#include "GLTFRenderObject.h"
#include "StateGameObject.h"

using namespace NCL;
using namespace CSC8503;

TutorialGame::TutorialGame(GameComponents& c)
	: GameInterface(c)
{
	forceMagnitude	= 1000.0f;
	inSelectionMode = false;
	UseGravity(false);

	world.GetMainCamera().SetController(controller);

	world.SetSunPosition({ -200.0f, 60.0f, -200.0f });
	world.SetSunColour({ 0.8f, 0.8f, 0.5f });

	InitCamera();
	InitWorld();
}

/*

Each of the little demo scenarios used in the game uses the same 2 meshes, 
and the same texture and shader. There's no need to ever load in anything else
for this module, even in the coursework, but you can add it if you like!

*/
TutorialGame::~TutorialGame()	{
	GameInterface::~GameInterface();
	delete testStateObject;
}

void TutorialGame::UpdateGame(float dt) {
	if (!inSelectionMode) {
		world.GetMainCamera().UpdateCamera(dt);
	}
	if (lockedObject != nullptr) {
		Vector3 objPos = lockedObject->GetTransform().GetPosition();
		Vector3 camPos = objPos + lockedOffset;

		Matrix4 temp = Matrix::View(camPos, objPos, Vector3(0,1,0));

		Matrix4 modelMat = Matrix::Inverse(temp);

		Quaternion q(modelMat);
		Vector3 angles = q.ToEuler(); //nearly there now!

		world.GetMainCamera().SetPosition(camPos);
		world.GetMainCamera().SetPitch(angles.x);
		world.GetMainCamera().SetYaw(angles.y);
	}

	UpdateKeys();

	if (useGravity) {
		Debug::Print("(G)ravity on", Vector2(5, 95), Debug::RED);
	}
	else {
		Debug::Print("(G)ravity off", Vector2(5, 95), Debug::RED);
	}

	RayCollision closestCollision;

	if (Window::GetKeyboard()->KeyPressed(NCL::KeyCodes::K) && selectionObject) {
		Vector3 rayPos;
		Vector3 rayDir;

		rayDir = selectionObject->GetTransform().GetOrientation() * Vector3(0, 0, -1);

		rayPos = selectionObject->GetTransform().GetPosition();

		Ray forwards = selectionObject->GetTransform().ForwardsRay();
		Debug::DrawRay(forwards, 10.0f, Vector4(1, 0, 1, 1), 120);

		Ray r = Ray(rayPos, rayDir);

		if (world.Raycast(r, closestCollision, true, selectionObject)) {
			if (objClosest) {
				objClosest->GetRenderObject()->SetColour(Vector4(1, 1, 1, 1));
			}
			objClosest = (GameObject*)closestCollision.node;

			objClosest->GetRenderObject()->SetColour(Vector4(1, 0, 1, 1));
		}
	}

	if (testStateObject) {
		testStateObject->Update(dt);
	}

	Debug::DrawLine(Vector3(), Vector3(100, 0, 0), Vector4(1, 0, 0, 1));
	Debug::DrawLine(Vector3(), Vector3(0, 100, 0), Vector4(0, 1, 0, 1));
	Debug::DrawLine(Vector3(), Vector3(0, 0, 100), Vector4(0, 0, 1, 1));

	SelectObject();
	MoveSelectedObject();

	world.DebugDrawConstraints(dt);
}
/*
This is called after the game + physics have ran, but BEFORE rendering occurs

Should remove the appearance of jerky movement when the camera is locked to a character.

Should? As if I've actually tested this.
*/
void TutorialGame::PostPhysicsUpdate() {
	if (lockedObject != nullptr) {
		Vector3 objPos = lockedObject->GetTransform().GetPosition();
		Vector3 camPos = objPos + lockedOffset;

		Matrix4 temp = Matrix::View(camPos, objPos, Vector3(0, 1, 0));

		Matrix4 modelMat = Matrix::Inverse(temp);

		Quaternion q(modelMat);
		Vector3 angles = q.ToEuler(); //nearly there now!

		world.GetMainCamera().SetPosition(camPos);
		world.GetMainCamera().SetPitch(angles.x);
		world.GetMainCamera().SetYaw(angles.y);
	}
}

void TutorialGame::UpdateKeys() {
	if (Window::GetKeyboard()->KeyPressed(KeyCodes::F1)) {
		InitWorld(); //We can reset the simulation at any time with F1
		selectionObject = nullptr;
	}

	if (Window::GetKeyboard()->KeyPressed(KeyCodes::F2)) {
		InitCamera(); //F2 will reset the camera to a specific default place
	}

	if (Window::GetKeyboard()->KeyPressed(KeyCodes::G)) {
		UseGravity(!useGravity); //Toggle gravity!
	}
	//Running certain physics updates in a consistent order might cause some
	//bias in the calculations - the same objects might keep 'winning' the constraint
	//allowing the other one to stretch too much etc. Shuffling the order so that it
	//is random every frame can help reduce such bias.
	if (Window::GetKeyboard()->KeyPressed(KeyCodes::F9)) {
		world.ShuffleConstraints(true);
	}
	if (Window::GetKeyboard()->KeyPressed(KeyCodes::F10)) {
		world.ShuffleConstraints(false);
	}

	if (Window::GetKeyboard()->KeyPressed(KeyCodes::F7)) {
		world.ShuffleObjects(true);
	}
	if (Window::GetKeyboard()->KeyPressed(KeyCodes::F8)) {
		world.ShuffleObjects(false);
	}

	if (lockedObject) {
		LockedObjectMovement();
	}
	else {
		DebugObjectMovement();
	}
}

void TutorialGame::LockedObjectMovement() {
	Matrix4 view		= world.GetMainCamera().BuildViewMatrix();
	Matrix4 camWorld	= Matrix::Inverse(view);

	Vector3 rightAxis = Vector3(camWorld.GetColumn(0)); //view is inverse of model!

	//forward is more tricky -  camera forward is 'into' the screen...
	//so we can take a guess, and use the cross of straight up, and
	//the right axis, to hopefully get a vector that's good enough!

	Vector3 fwdAxis = Vector::Cross(Vector3(0, 1, 0), rightAxis);
	fwdAxis.y = 0.0f;
	fwdAxis = Vector::Normalise(fwdAxis);

	if (Window::GetKeyboard()->KeyDown(KeyCodes::UP)) {
		selectionObject->GetPhysicsObject()->AddForce(fwdAxis);
	}

	if (Window::GetKeyboard()->KeyDown(KeyCodes::DOWN)) {
		selectionObject->GetPhysicsObject()->AddForce(-fwdAxis);
	}

	if (Window::GetKeyboard()->KeyDown(KeyCodes::NEXT)) {
		selectionObject->GetPhysicsObject()->AddForce(Vector3(0,-10,0));
	}
}

void TutorialGame::DebugObjectMovement() {
//If we've selected an object, we can manipulate it with some key presses
	float angularMovement = 200;
	float linearMovement = 10;

	if (inSelectionMode && selectionObject) {
		
		//------------TORQUE-------------

		if (Window::GetKeyboard()->KeyDown(KeyCodes::LEFT)) {
			selectionObject->GetPhysicsObject()->AddTorque(Vector3(-angularMovement, 0, 0));
		}

		if (Window::GetKeyboard()->KeyDown(KeyCodes::RIGHT)) {
			selectionObject->GetPhysicsObject()->AddTorque(Vector3(angularMovement, 0, 0));
		}

		if (Window::GetKeyboard()->KeyDown(KeyCodes::NUM7)) {
			selectionObject->GetPhysicsObject()->AddTorque(Vector3(0, angularMovement, 0));
		}

		if (Window::GetKeyboard()->KeyDown(KeyCodes::NUM8)) {
			selectionObject->GetPhysicsObject()->AddTorque(Vector3(0, -angularMovement, 0));
		}

		if (Window::GetKeyboard()->KeyDown(KeyCodes::NUM5)) {
			selectionObject->GetPhysicsObject()->AddTorque(Vector3(0, 0, angularMovement));
		}

		if (Window::GetKeyboard()->KeyDown(KeyCodes::NUM6)) {
			selectionObject->GetPhysicsObject()->AddTorque(Vector3(0, 0, -angularMovement));
		}

		//----------FORCE-----------

		if (Window::GetKeyboard()->KeyDown(KeyCodes::S)) {
			selectionObject->GetPhysicsObject()->AddForce(Vector3(0, 0, -linearMovement));
		}

		if (Window::GetKeyboard()->KeyDown(KeyCodes::W)) {
			selectionObject->GetPhysicsObject()->AddForce(Vector3(0, 0, linearMovement));
		}

		if (Window::GetKeyboard()->KeyDown(KeyCodes::SHIFT)) {
			selectionObject->GetPhysicsObject()->AddForce(Vector3(0, -linearMovement, 0));
		}

		if (Window::GetKeyboard()->KeyDown(KeyCodes::SPACE)) {
			selectionObject->GetPhysicsObject()->AddForce(Vector3(0, linearMovement, 0));
		}

		if (Window::GetKeyboard()->KeyDown(KeyCodes::A)) {
			selectionObject->GetPhysicsObject()->AddForce(Vector3(linearMovement, 0, 0));
		}

		if (Window::GetKeyboard()->KeyDown(KeyCodes::D)) {
			selectionObject->GetPhysicsObject()->AddForce(Vector3(-linearMovement, 0, 0));
		}
	}
}

void TutorialGame::InitCamera() {
	world.GetMainCamera().SetNearPlane(0.1f);
	world.GetMainCamera().SetFarPlane(500.0f);
	world.GetMainCamera().SetPitch(-15.0f);
	world.GetMainCamera().SetYaw(315.0f);
	world.GetMainCamera().SetPosition(Vector3(-60, 40, 60));
	lockedObject = nullptr;
}

void TutorialGame::InitWorld() {
	world.ClearAndErase();
	physics.Clear();

	//InitMixedGridWorld(10, 10, 3.5f, 3.5f);
	BridgeConstraintTest();
	InitGameExamples();	
	InitDefaultFloor();	
	testStateObject = AddStateObjectToWorld(Vector3(100, 0, 10), Vector3(2, 2, 2), 5);
}

void TutorialGame::InitDefaultFloor() {
	AddFloorToWorld(Vector3(0, -20, 0));
}

void TutorialGame::InitGameExamples() {
	AddPlayerToWorld(Vector3(0, 5, 0));
	AddPlayerVehicleToWorld(Vector3(15, 5, 0));

	AddEnemyToWorld(Vector3(30, 5, 0));
	AddEnemyVehicleToWorld(Vector3(45, 5, 0));
}

void TutorialGame::InitSphereGridWorld(int numRows, int numCols, float rowSpacing, float colSpacing, float radius) {
	for (int x = 0; x < numCols; ++x) {
		for (int z = 0; z < numRows; ++z) {
			Vector3 position = Vector3(x * colSpacing, 10.0f, z * rowSpacing);
			AddSphereToWorld(position, radius, 1.0f);
		}
	}
	AddFloorToWorld(Vector3(0, -2, 0));
}

void TutorialGame::InitMixedGridWorld(int numRows, int numCols, float rowSpacing, float colSpacing) {
	float sphereRadius = 1.0f;
	Vector3 cubeDims = Vector3(1, 1, 1);

	for (int x = 0; x < numCols; ++x) {
		for (int z = 0; z < numRows; ++z) {
			Vector3 position = Vector3(x * colSpacing, 10.0f, z * rowSpacing);

			if (rand() % 2) {
				AddCubeToWorld(position, cubeDims);
			}
			else {
				AddSphereToWorld(position, sphereRadius);
			}
		}
	}
}

StateGameObject* TutorialGame::AddStateObjectToWorld(const Vector3& position, Vector3 dimensions, float inverseMass) {
	StateGameObject* cube = new StateGameObject();

	AABBVolume* volume = new AABBVolume(dimensions);
	cube->SetBoundingVolume(volume);

	cube->GetTransform()
		.SetPosition(position)
		.SetScale(dimensions * 2.0f);

	cube->SetRenderObject(new RenderObject(cube->GetTransform(), cubeMesh, checkerMaterial));
	cube->SetPhysicsObject(new PhysicsObject(cube->GetTransform(), cube->GetBoundingVolume()));

	cube->GetPhysicsObject()->SetInverseMass(inverseMass);
	cube->GetPhysicsObject()->InitCubeInertia();

	world.AddGameObject(cube);

	return cube;
}

void TutorialGame::ObjectTest() {
	float sphereRadius = 1.0f;
	Vector3 cubeDims = Vector3(1, 1, 1);

	int objectCount = 40;

	Vector3 position;

	GameObject* q = AddCubeToWorld(position, cubeDims);
	q->GetRenderObject()->SetColour(Vector4(1, 0, 1, 1));
	position.x += 6;

	for (int x = 0; x < objectCount; ++x) {
		GameObject* a;

		if (x / 10 & 1) {
			a = AddCubeToWorld(position, cubeDims);
		}
		else {
			a = AddSphereToWorld(position, sphereRadius);
		}

		//if (x & 1) {
		//	a = AddCubeToWorld(position, cubeDims);
		//}
		//else {
		//	a = AddSphereToWorld(position, sphereRadius);
		//}

		//GameObject* a = AddCubeToWorld(position, cubeDims);

		if (x % 3 == 0) {
			a->GetRenderObject()->SetColour(Vector4(1, 0, 0, 1));
		}
		else if (x % 3 == 1) {
			a->GetRenderObject()->SetColour(Vector4(0, 1, 0, 1));
		}
		else if (x % 3 == 2) {
			a->GetRenderObject()->SetColour(Vector4(0, 0, 1, 1));
		}

		position.x += 6;
	}
	//AddSphereToWorld(position, sphereRadius);
	AddCubeToWorld(position, cubeDims);
}

void TutorialGame::BridgeConstraintTest() {
	//------TEST PARAMETERS------
	Vector3 cubeSize = Vector3(4, 4, 4);
	float invCubeMass = 5; //only for middle blocks, start and end are fixed
	int numMiddleBlocks = 10;
	float constraintDistance = 30;
	float cubeDistance = 28; //actual starting distance between blocks
	Vector3 startPos = Vector3(0, 40, 0);
	Vector3 bridgeDir = Vector3(1, 0, 0);

	//-------TEST SETUP STARTS---
	int numBlocks = numMiddleBlocks + 2;
	Vector3 cubeDistanceV = Vector::Normalise(bridgeDir) * cubeDistance;

	GameObject* start = AddCubeToWorld(startPos, cubeSize, 0);
	GameObject* end = AddCubeToWorld(startPos + cubeDistanceV * (float)(numBlocks - 1), cubeSize, 0);
	GameObject* previous = start;

	for (int i = 0; i < numMiddleBlocks; ++i) {
		GameObject* block = AddCubeToWorld(startPos + cubeDistanceV * (float)(i + 1),
			cubeSize, invCubeMass);
		PositionConstraint* constraint = new PositionConstraint(previous, block, constraintDistance);
		world.AddConstraint(constraint);
		previous = block;
	}
	PositionConstraint* constraint = new PositionConstraint(previous, end, constraintDistance);
	world.AddConstraint(constraint);
}

void TutorialGame::InitCubeGridWorld(int numRows, int numCols, float rowSpacing, float colSpacing, const Vector3& cubeDims) {
	for (int x = 1; x < numCols+1; ++x) {
		for (int z = 1; z < numRows+1; ++z) {
			Vector3 position = Vector3(x * colSpacing, 10.0f, z * rowSpacing);
			AddCubeToWorld(position, cubeDims, 1.0f);
		}
	}
}

/*
Every frame, this code will let you perform a raycast, to see if there's an object
underneath the cursor, and if so 'select it' into a pointer, so that it can be 
manipulated later. Pressing Q will let you toggle between this behaviour and instead
letting you move the camera around. 

*/
bool TutorialGame::SelectObject() {
	if (Window::GetKeyboard()->KeyPressed(NCL::KeyCodes::Q)) {
		inSelectionMode = !inSelectionMode;
		if (inSelectionMode) {
			Window::GetWindow()->ShowOSPointer(true);
			Window::GetWindow()->LockMouseToWindow(false);
		}
		else {
			Window::GetWindow()->ShowOSPointer(false);
			Window::GetWindow()->LockMouseToWindow(true);
		}
	}
	if (inSelectionMode) {
		Debug::Print("Press Q to change to camera mode!", Vector2(5, 85));

		if (Window::GetMouse()->ButtonDown(NCL::MouseButtons::Left)) {
			if (selectionObject) {	//set colour to deselected;
				selectionObject->GetRenderObject()->SetColour(Vector4(1, 1, 1, 1));
				selectionObject = nullptr;
			}

			Ray ray = NCL::CollisionDetection::BuildRayFromMouse(world.GetMainCamera());

			RayCollision closestCollision;
			if (world.Raycast(ray, closestCollision, true)) {
				selectionObject = (GameObject*)closestCollision.node;
				selectionObject->GetRenderObject()->SetColour(Vector4(0, 1, 0, 1));
				return true;
			}
			else {
				return false;
			}
		}
		if (Window::GetKeyboard()->KeyPressed(NCL::KeyCodes::L)) {
			if (selectionObject) {
				if (lockedObject == selectionObject) {
					lockedObject = nullptr;
				}
				else {
					lockedObject = selectionObject;
				}
			}
		}
	}
	else {
		//Debug::Print("Press Q to change to select mode!", Vector2(5, 85));
	}
	return false;
}

/*
If an object has been clicked, it can be pushed with the right mouse button, by an amount
determined by the scroll wheel. In the first tutorial this won't do anything, as we haven't
added linear motion into our physics system. After the second tutorial, objects will move in a straight
line - after the third, they'll be able to twist under torque aswell.
*/

void TutorialGame::MoveSelectedObject() {
	Debug::Print("Click Force:" + std::to_string(forceMagnitude), Vector2(5, 90));
	forceMagnitude += Window::GetMouse()->GetWheelMovement() * 1000.0f;

	if (!selectionObject) {
		return;//we haven't selected anything!
	}
	//Push the selected object!
	if (Window::GetMouse()->ButtonPressed(NCL::MouseButtons::Right)) {
		Ray ray = NCL::CollisionDetection::BuildRayFromMouse(world.GetMainCamera());

		RayCollision closestCollision;
		if (world.Raycast(ray, closestCollision, true)) {
			if (closestCollision.node == selectionObject) {
				std::cout << "applied click force to object!\n";
				selectionObject->GetPhysicsObject()->AddForceAtPosition(ray.GetDirection() * forceMagnitude, closestCollision.collidedAt);
			}
		}
	}
}