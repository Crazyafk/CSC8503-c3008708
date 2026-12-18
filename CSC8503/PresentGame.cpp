#include "PresentGame.h"

using namespace NCL::CSC8053;

PresentGame::PresentGame(GameComponents& c, PresentGameMode _mode)
: GameInterface(c), mode(_mode)
{
	switch (mode) {
	case Singleplayer:
		mode_str = "SINGLEPLAYER";
		std::cout << "Launching Game in Singleplayer\n";
		break;
	case Host:
		mode_str = "HOST";
		std::cout << "Game mode (Host) unimplemented!!\n";
		break;
	case Client:
		mode_str = "CLIENT";
		std::cout << "Game mode (Client) unimplemented!!\n";
		break;
	}
	InitWorld();

	playerController = std::make_unique<GameObjectController>(
		player->GetPhysicsObject(), controller
	);

	world.GetMainCamera().SetNearPlane(0.1f);
	world.GetMainCamera().SetFarPlane(500.0f);

	world.SetSunPosition({ -200.0f, 60.0f, -200.0f });
	world.SetSunColour({ 0.8f, 0.8f, 0.5f });

	InitCamera();

	Window::GetWindow()->ShowOSPointer(false);
	Window::GetWindow()->LockMouseToWindow(true);
}

PresentGame::~PresentGame() {

}

void PresentGame::UpdateGame(float dt) {
	world.GetMainCamera().UpdateCamera(dt);
	Vector3 playerPos = player->GetTransform().GetPosition();
	world.GetMainCamera().PositionToLookTowards(playerPos, camOffsetDist);

	playerController->Update(dt);
}

void PresentGame::PostPhysicsUpdate() {

}

void PresentGame::InitWorld() {
	world.ClearAndErase();
	physics.Clear();

	AddFloorToWorld(Vector3(0, -20, 0));
	player = AddPlayerToWorld(Vector3(0, 5, 0));
	playerVehicle = AddPlayerVehicleToWorld(Vector3(15, 5, 0));
	enemy = AddEnemyToWorld(Vector3(30, 5, 0));
	enemyVehicle = AddEnemyVehicleToWorld(Vector3(45, 5, 0));
}

void PresentGame::InitCamera() {
	Vector3 playerPos = player->GetTransform().GetPosition();
	Quaternion playerRot = player->GetTransform().GetOrientation();
	Vector3 rotatedOffset = Quaternion::RotateVector(initialCamOffset, playerRot);
	camOffsetDist = Vector::Length(initialCamOffset);

	world.GetMainCamera().SetPosition(playerPos + rotatedOffset);
	world.GetMainCamera().LookTowards(playerPos);

	world.GetMainCamera().SetController(controller, false, true, true);
}