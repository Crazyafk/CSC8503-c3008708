#pragma once
#include "GameComponents.h"
#include "../CSC8503CoreClasses/GameWorld.h"
#include "../GLTFLoader/GLTFLoader.h"
#include "GameTechRendererInterface.h"
#include "MeshAnimation.h"
#include "RenderObject.h"

/* 
A generic Game class that can be used from the Game Loop in main ( UpdateGame() and PostPhysicsUpdate() ).
It also contains:
	- default and common assets, and object creation methods for them
	- use gravity?
*/

namespace NCL::CSC8503 {
	class GameInterface {
	public:
		GameInterface(GameComponents& c);
		~GameInterface();

		virtual std::string GetWindowTitle(float dt) { return ""; };

		virtual void UpdateGame(float dt) {};
		virtual void PostPhysicsUpdate() {};
	protected:
		void InitAssets();
		void UseGravity(bool _useGravity) {
			useGravity = _useGravity;
			physics.UseGravity(useGravity);
		}

		//Default Object Creation Methods
		GameObject* AddFloorToWorld(const Vector3& position);
		GameObject* AddSphereToWorld(const Vector3& position, float radius, float inverseMass = 10.0f);
		GameObject* AddCubeToWorld(const Vector3& position, Vector3 dimensions, float inverseMass = 10.0f);

		GameObject* AddPlayerToWorld(const Vector3& position);
		GameObject* AddPlayerVehicleToWorld(const Vector3& position);

		GameObject* AddEnemyToWorld(const Vector3& position);
		GameObject* AddEnemyVehicleToWorld(const Vector3& position);

		GameObject* AddHouseToWorld(const Vector3& position);
		GameObject* AddPresentToWorld(const Vector3& position);

		//Common Attributes
		bool useGravity = false;

		//Game components
		GameWorld& world;
		GameTechRendererInterface& renderer;
		PhysicsSystem& physics;
		Controller& controller;

		//Default assets
		Rendering::Mesh* capsuleMesh = nullptr;
		Rendering::Mesh* cubeMesh = nullptr;
		Rendering::Mesh* sphereMesh = nullptr;

		Rendering::Texture* defaultTex = nullptr;
		Rendering::Texture* checkerTex = nullptr;
		Rendering::Texture* glassTex = nullptr;

		Rendering::GLTFScene playerChar;
		Rendering::GLTFScene playerVehicle;

		Rendering::Mesh* enemyMesh = nullptr;
		Rendering::GLTFScene enemyVehicle;

		Rendering::GLTFScene house;

		GameTechMaterial checkerMaterial;
		GameTechMaterial glassMaterial;
		GameTechMaterial notexMaterial;
		GameTechMaterial enemyMaterial;

		MeshAnimation* enemyAnim = nullptr;
	};
}