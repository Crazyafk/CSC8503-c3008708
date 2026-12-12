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
}

PresentGame::~PresentGame() {

}

void PresentGame::UpdateGame(float dt) {

}

void PresentGame::PostPhysicsUpdate() {

}