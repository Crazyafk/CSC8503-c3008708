#pragma once
#include "GameComponents.h"
#include "GameInterface.h"

#include "./Physics/PhysicsSystem.h"
#include "RenderObject.h"
#include "StateGameObject.h"

#include "MeshAnimation.h"

#include "GameTechRendererInterface.h"

namespace NCL {
	namespace CSC8503 {
		class TutorialGame : public GameInterface		{
		public:
			TutorialGame(GameComponents& c);
			~TutorialGame();

			std::string GetWindowTitle(float dt) override {
				return "TUTORIAL SCENE (dt: " + std::to_string(1000.0f * dt) + "ms)";
			}

			void UpdateGame(float dt) override;
			void PostPhysicsUpdate() override;

		protected:
			void InitCamera();
			void UpdateKeys();

			void InitWorld();

			/*
			These are some of the world/object creation functions I created when testing the functionality
			in the module. Feel free to mess around with them to see different objects being created in different
			test scenarios (constraints, collision types, and so on). 
			*/
			void InitGameExamples();

			void InitSphereGridWorld(int numRows, int numCols, float rowSpacing, float colSpacing, float radius);
			void InitMixedGridWorld(int numRows, int numCols, float rowSpacing, float colSpacing);
			void InitCubeGridWorld(int numRows, int numCols, float rowSpacing, float colSpacing, const Vector3& cubeDims);

			void ObjectTest();
			void BridgeConstraintTest();

			void InitDefaultFloor();

			bool SelectObject();
			void MoveSelectedObject();
			void DebugObjectMovement();
			void LockedObjectMovement();

			StateGameObject* AddStateObjectToWorld(const Vector3& position, Vector3 dimensions, float inverseMass);
			StateGameObject* testStateObject = nullptr;

			bool inSelectionMode;

			float		forceMagnitude;

			GameObject* selectionObject = nullptr;

			//Coursework Additional functionality	
			GameObject* lockedObject	= nullptr;
			Vector3 lockedOffset		= Vector3(0, 14, 20);
			void LockCameraToObject(GameObject* o) {
				lockedObject = o;
			}

			GameObject* objClosest = nullptr;
		};
	}
}

