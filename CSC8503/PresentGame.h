#pragma once
#include "GameComponents.h"
#include "GameInterface.h"
#include "PresentGameMode.h"

#include "./Physics/PhysicsSystem.h"
#include "RenderObject.h"

#include "MeshAnimation.h"
#include "../GLTFLoader/GLTFLoader.h"

#include "GameTechRendererInterface.h"

#include "Behaviours/GameObjectController.h"

namespace NCL::CSC8053 {
	class PresentGame : public GameInterface {
	public:
		PresentGame(GameComponents& c, PresentGameMode _mode);
		~PresentGame();

		std::string GetWindowTitle(float dt) override {
			return "PRESENT GAME (mode: " + mode_str + "; dt: " + std::to_string(1000.0f * dt) + "ms)";
		}

		void UpdateGame(float dt) override;
		void PostPhysicsUpdate() override;

	protected:
		void InitWorld();
		void InitCamera();

		const Vector3 initialCamOffset = { 0, 5, -10 };
		float camOffsetDist;

		PresentGameMode mode;
		std::string mode_str = "";

		GameObject* player;
		GameObject* playerVehicle;
		GameObject* enemy;
		GameObject* enemyVehicle;

		std::unique_ptr<GameObjectController> playerController;
	};
}