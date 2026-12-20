#include "Window.h"

#include "Debug.h"

#include "GameComponents.h"
#include "PresentGameMode.h"

#include "./AI/StateMachines/StateMachine.h"

#include "./AI/Navigation/NavigationGrid.h"
#include "./AI/Navigation/NavigationMesh.h"

#include "PresentGame.h"
#include "TutorialGame.h"
#include "NetworkedGame.h"

#include "./AI/PushdownAutomata/PushdownMachine.h"
#include "./AI/PushdownAutomata/PushdownState.h"

#include "./AI/BehaviourTrees/BehaviourNode.h"
#include "./AI/BehaviourTrees/BehaviourSelector.h"
#include "./AI/BehaviourTrees/BehaviourSequence.h"
#include "./AI/BehaviourTrees/BehaviourAction.h"

#include "GameTechOpenGLRenderer.h"
#include "KeyboardMouseController.h"

#ifdef USE_OPENGL
#include "GameTechOpenGLRenderer.h"
#endif
#ifdef USE_VULKAN
#include "GameTechVulkanRenderer.h"
#endif

using namespace NCL;
using namespace CSC8503;

//should these be needed? no!
//will it compile without them? also no!
typedef NCL::CSC8053::PresentGameMode PresentGameMode;
typedef NCL::CSC8053::PresentGame PresentGame;

vector<Vector3> testNodes;
void TestPathfinding() {
	NavigationGrid grid("TestGrid1.txt");

	NavigationPath outPath;

	Vector3 startPos(80, 0, 10);
	Vector3 endPos(80, 0, 80);

	bool found = grid.FindPath(startPos, endPos, outPath);

	Vector3 pos;
	while (outPath.PopWaypoint(pos)) {
		testNodes.push_back(pos);
	}
}

void DisplayPathfinding() {
	for (int i = 1; i < testNodes.size(); ++i) {
		Vector3 a = testNodes[i - 1];
		Vector3 b = testNodes[i];
		Debug::DrawLine(a, b, Vector4(0, 1, 0, 1), 100);
	}
}

void TestStateMachine() {
	StateMachine* testMachine = new StateMachine();
	int data = 0;
	int stateA = testMachine->AddState([&](float dt, bool newState)->void {
		std::cout << "I'm in state A!\n";
		data++;
	});
	int stateB = testMachine->AddState([&](float dt, bool newState)->void {
		std::cout << "I'm in state B!\n";
		data--;
	});
	testMachine->AddTransition(stateA, stateB, [&]()->bool {
		return data > 10;
	});
	testMachine->AddTransition(stateB, stateA, [&]()->bool {
		return data < 0;
	});
	for (int i = 0; i < 100; ++i) {
		testMachine->Update(0.01);
	}
}

int PresentMenu() {
	int opt;
	std::cout << "Menu\n----\n"
		"0:\tQuit\n"
		"1:\tPlay (Singleplayer)\n"
		"2:\tPlay (Multiplayer: Cesium Man / Host)\n"
		"3:\tPlay (Multiplayer: Enemy / Client)\n"
		"4:\tTutorial Scene\n"
		"5:\tState Machine Test\n"
		"> ";
	std::cin >> opt;
	return opt;
}

bool GameCommonInit(GameComponents& components) {
	NCL::WindowInitialisation windotInit{
		.width = 1280,
		.height = 720,
		.windowTitle = "CSC8503 Game technology!",
	};

	components.window = Window::CreateGameWindow(windotInit);

	if (!components.window->HasInitialised()) {
		std::cout << "Window failed to initialise!";
		return false;
	}

	components.window->ShowOSPointer(false);
	components.window->LockMouseToWindow(true);

	GameWorld* world = new GameWorld();
	PhysicsSystem* physics = new PhysicsSystem(*world);
	components.world = world;
	components.physics = physics;

#ifdef USE_VULKAN
	GameTechVulkanRenderer* renderer = new GameTechVulkanRenderer(*world);
#endif
#ifdef USE_OPENGL
	GameTechOpenGLRenderer* renderer = new GameTechOpenGLRenderer(*world);
#endif
	components.renderer = renderer;

	Debug::CreateDebugFont("PressStart2P.fnt", *components.renderer->LoadTexture("PressStart2P.png"));

	components.controller = new NCL::KeyboardMouseController(*Window::GetKeyboard(), *Window::GetMouse());

	components.controller->MapAxis(0, "Sidestep");
	components.controller->MapAxis(1, "UpDown");
	components.controller->MapAxis(2, "Forward");

	components.controller->MapAxis(3, "XLook");
	components.controller->MapAxis(4, "YLook");

	return true;
}

void DestroyComponents(GameComponents& components) {
	delete components.controller;
	delete components.physics;
	delete components.world;
	Window::DestroyGameWindow();
	delete components.renderer;
}

/*

The main function should look pretty familar to you!
We make a window, and then go into a while loop that repeatedly
runs our 'game' until we press escape. Instead of making a 'renderer'
and updating it, we instead make a whole game, and repeatedly update that,
instead. 

This time, we've added some extra functionality to the window class - we can
hide or show the 

*/
int main() {
	int opt = PresentMenu();
	switch (opt) {
	case 0:
		std::cout << "Exiting!\n";
		return 0;
	case 1:
	case 2:
	case 3:
	case 4:
		break;
	case 5:
		TestStateMachine();
		return 0;
	default:
		std::cout << "Unknown option! Exiting!\n";
		return -1;
	}

	GameComponents components{};
	if (!GameCommonInit(components)) return -1;
	std::unique_ptr<GameInterface> game;

	switch (opt) {
	case 1:
		game = std::make_unique<PresentGame>(components, PresentGameMode::Singleplayer);
		break;
	case 2:
		game = std::make_unique<PresentGame>(components, PresentGameMode::Host);
		break;
	case 3:
		game = std::make_unique<PresentGame>(components, PresentGameMode::Client);
		break;
	case 4:
		game = std::make_unique<TutorialGame>(components);
		TestPathfinding();
		DisplayPathfinding();
		break;
	}

	components.window->GetTimer().GetTimeDeltaSeconds(); //Clear the timer so we don't get a larget first dt!

	//---- FINALLY: THE ACTUAL GAME LOOP!!!! -------------------------
	while (components.window->UpdateWindow() && !Window::GetKeyboard()->KeyDown(KeyCodes::ESCAPE)) {
		float dt = components.window->GetTimer().GetTimeDeltaSeconds();
		if (dt > 0.1f) {
			std::cout << "Skipping large time delta" << std::endl;
			continue; //must have hit a breakpoint or something to have a 1 second frame time!
		}
		if (Window::GetKeyboard()->KeyPressed(KeyCodes::PRIOR)) {
			components.window->ShowConsole(true);
		}
		if (Window::GetKeyboard()->KeyPressed(KeyCodes::NEXT)) {
			components.window->ShowConsole(false);
		}

		if (Window::GetKeyboard()->KeyPressed(KeyCodes::T)) {
			components.window->SetWindowPosition(0, 0);
		}

		components.window->SetTitle(game->GetWindowTitle(dt));

		game->UpdateGame(dt);
		components.world->UpdateWorld(dt);
		components.physics->Update(dt);
		game->PostPhysicsUpdate();
		components.world->PostPhysicsUpdate();

		components.renderer->RenderFrame(dt);

		Debug::UpdateRenderables(dt);
	}
	DestroyComponents(components);
}