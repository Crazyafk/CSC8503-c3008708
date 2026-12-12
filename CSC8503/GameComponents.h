#pragma once

#include <memory>

#include "Window.h"
#include "GameTechRendererInterface.h"

#include "KeyboardMouseController.h"

#include "../CSC8503CoreClasses/Physics/PhysicsSystem.h"

#ifdef USE_OPENGL
#include "GameTechOpenGLRenderer.h"
#endif
#ifdef USE_VULKAN
#include "GameTechVulkanRenderer.h"
#endif

using namespace NCL;
using namespace NCL::CSC8503;

struct GameComponents {
	Window* window = nullptr;
	Controller* controller = nullptr;
	GameWorld* world = nullptr;
	PhysicsSystem* physics = nullptr;
	GameTechRendererInterface* renderer = nullptr;
};