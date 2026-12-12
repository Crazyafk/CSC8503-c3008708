#pragma once
#include "GameComponents.h"
#include "../CSC8503CoreClasses/GameWorld.h"

namespace NCL::CSC8503 {
	class GameInterface {
	public:
		GameInterface(GameComponents& c)
			: world(*(c.world)),
			renderer(*(c.renderer)),
			physics(*(c.physics)),
			controller(*(c.controller)) { }

		~GameInterface() = default;

		virtual std::string GetWindowTitle(float dt) { return ""; };

		virtual void UpdateGame(float dt) {};
		virtual void PostPhysicsUpdate() {};
	protected:
		GameWorld& world;
		GameTechRendererInterface& renderer;
		PhysicsSystem& physics;
		Controller& controller;
	};
}