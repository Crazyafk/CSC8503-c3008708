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
	AddBehaviours();

	world.GetMainCamera().SetNearPlane(0.1f);
	world.GetMainCamera().SetFarPlane(500.0f);

	world.SetSunPosition({ -200.0f, 60.0f, -200.0f });
	world.SetSunColour({ 0.8f, 0.8f, 0.5f });

	Window::GetWindow()->ShowOSPointer(false);
	Window::GetWindow()->LockMouseToWindow(true);

	UseGravity(true);
}

PresentGame::~PresentGame() {

}

void PresentGame::UpdateGame(float dt) {
	playerController->Update(dt);
}

void PresentGame::PostPhysicsUpdate() {
	playerController->PostPhysicsUpdate();
}

void PresentGame::InitWorld() {
	world.ClearAndErase();
	physics.Clear();

	AddFloorToWorld(Vector3(0, -5, 0));
	player = AddPlayerToWorld(Vector3(0, 0, 0));
	playerVehicle = AddPlayerVehicleToWorld(Vector3(15, 0, 0));
	enemy = AddEnemyToWorld(Vector3(30, 0, 0));
	enemyVehicle = AddEnemyVehicleToWorld(Vector3(45, 0, 0));

	present = AddSphereToWorld(Vector3(0, 0, 10), 0.8, 1);

	AddHouseToWorld(Vector3(100, -3, 20));
}

void PresentGame::AddBehaviours() {
	playerController = std::make_unique<GameObjectController>(
		player, player->GetPhysicsObject(), controller,
		world.GetMainCamera()
	);
}