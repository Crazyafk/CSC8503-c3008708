#include "GameInterface.h"
#include "../CSC8503CoreClasses/Physics/PhysicsObject.h"
#include "../CSC8503CoreClasses/GLTFRenderObject.h"

GameInterface::GameInterface(GameComponents& c)
	: world(*(c.world)),
	renderer(*(c.renderer)),
	physics(*(c.physics)),
	controller(*(c.controller)) 
{
	UseGravity(false);
	InitAssets();
}

GameInterface::~GameInterface() {
	delete cubeMesh;
	delete sphereMesh;
	delete enemyMesh;
}

void GameInterface::InitAssets() {
	cubeMesh = renderer.LoadMesh("cube.msh");
	sphereMesh = renderer.LoadMesh("sphere.msh");
	capsuleMesh = renderer.LoadMesh("capsule.msh");

	defaultTex = renderer.LoadTexture("Default.png");
	checkerTex = renderer.LoadTexture("checkerboard.png");
	glassTex = renderer.LoadTexture("stainedglass.png");

	renderer.LoadGLTF("CesiumMan/CesiumMan.glTF", playerChar);
	renderer.LoadGLTF("CesiumMilkTruck/CesiumMilkTruck.glTF", playerVehicle);

	renderer.LoadGLTF("car/sportcar.017.gltf", enemyVehicle);
	enemyMesh = renderer.LoadMesh("Role_T.msh");
	enemyAnim = new MeshAnimation("Role_T.anm");

	renderer.LoadGLTF("car/sportcar.017.gltf", enemyVehicle);

	renderer.LoadGLTF("LowPolyHouse02/scene.gltf", house);

	//attempt to fix the windows. It still isn't good because the GLTF pipeline does not support double sided materials
	Matrix4 rot = Matrix::Rotation(90.0f, Vector3(0, 1, 0));
	house.sceneNodes[8].localMatrix = house.sceneNodes[8].localMatrix * rot;
	house.sceneNodes[8].worldMatrix = house.sceneNodes[8].localMatrix;

	checkerMaterial.type = MaterialType::Opaque;
	checkerMaterial.diffuseTex = checkerTex;

	glassMaterial.type = MaterialType::Transparent;
	glassMaterial.diffuseTex = glassTex;

	enemyMaterial.type = MaterialType::Opaque;
	//enemyMaterial.diffuseTex	= glassTex;

	enemyMaterial.meshLayers.push_back(
		{
			.type = MaterialType::Opaque,
			.diffuseTex = renderer.LoadTexture("/RealisticCharacter/role/hair.tga"),
		}
		);
	enemyMaterial.meshLayers.push_back(
		{
			.type = MaterialType::Opaque,
			.diffuseTex = renderer.LoadTexture("/RealisticCharacter/role/head.tga"),
		}
		);

	enemyMaterial.meshLayers.push_back(
		{
			.type = MaterialType::Opaque,
			.diffuseTex = renderer.LoadTexture("/RealisticCharacter/role/Body.tga"),
		}
		);

	enemyMaterial.meshLayers.push_back(
		{
			.type = MaterialType::Opaque,
			.diffuseTex = renderer.LoadTexture("/RealisticCharacter/weapon/weapon.tga"),
		}
		);
}

/*

A single function to add a large immoveable cube to the bottom of our world

*/
GameObject* GameInterface::AddFloorToWorld(const Vector3& position) {
	GameObject* floor = new GameObject("Floor");

	Vector3 floorSize = Vector3(200, 2, 200);
	AABBVolume* volume = new AABBVolume(floorSize);
	floor->SetBoundingVolume(volume);
	floor->GetTransform()
		.SetScale(floorSize * 2.0f)
		.SetPosition(position);

	floor->SetRenderObject(new RenderObject(floor->GetTransform(), cubeMesh, checkerMaterial));
	floor->SetPhysicsObject(new PhysicsObject(floor->GetTransform(), floor->GetBoundingVolume()));

	floor->GetPhysicsObject()->SetInverseMass(0);
	floor->GetPhysicsObject()->InitCubeInertia();

	world.AddGameObject(floor);

	return floor;
}

/*

Builds a game object that uses a sphere mesh for its graphics, and a bounding sphere for its
rigid body representation. This and the cube function will let you build a lot of 'simple'
physics worlds. You'll probably need another function for the creation of OBB cubes too.

*/
GameObject* GameInterface::AddSphereToWorld(const Vector3& position, float radius, float inverseMass) {
	GameObject* sphere = new GameObject("Sphere");

	Vector3 sphereSize = Vector3(radius, radius, radius);
	SphereVolume* volume = new SphereVolume(radius);
	sphere->SetBoundingVolume(volume);

	sphere->GetTransform()
		.SetScale(sphereSize)
		.SetPosition(position);

	sphere->SetRenderObject(new RenderObject(sphere->GetTransform(), sphereMesh, glassMaterial));
	sphere->SetPhysicsObject(new PhysicsObject(sphere->GetTransform(), sphere->GetBoundingVolume()));

	sphere->GetPhysicsObject()->SetInverseMass(inverseMass);
	sphere->GetPhysicsObject()->InitSphereInertia();

	world.AddGameObject(sphere);

	return sphere;
}

GameObject* GameInterface::AddCubeToWorld(const Vector3& position, Vector3 dimensions, float inverseMass) {
	GameObject* cube = new GameObject("Cube");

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

GameObject* GameInterface::AddPlayerToWorld(const Vector3& position) {
	float meshSize = 2.5f;
	float inverseMass = 0.5f;
	Vector3 meshOffset = { 0, 0, -1.5 }; //for some reason the z offset seems to affect up/down

	GameObject* character = new GameObject("Player");

	AABBVolume* volume = new AABBVolume(Vector3(0.3f, 0.9f, 0.3f) * meshSize);
	character->SetBoundingVolume(volume);

	character->GetTransform()
		.SetScale(Vector3(meshSize, meshSize, meshSize))
		.SetPosition(position);

	character->SetRenderObject(new GLTFRenderObject(character->GetTransform(), playerChar));
	character->GetRenderObject()->SetDrawOffset(meshOffset);

	character->SetPhysicsObject(new PhysicsObject(character->GetTransform(), character->GetBoundingVolume()));

	character->GetRenderObject()->SetAnimation(*playerChar.animations[0]);

	character->GetPhysicsObject()->SetInverseMass(inverseMass);
	character->GetPhysicsObject()->SetElasticity(0.99f);
	character->GetPhysicsObject()->InitCubeInertia();

	world.AddGameObject(character);

	return character;
}

GameObject* GameInterface::AddPlayerVehicleToWorld(const Vector3& position) {
	float meshSize = 2.0f;
	float inverseMass = 0.05f;
	Vector3 boundingSize = Vector3(2, 2.5, 4);
	Vector3 meshOffset = Vector3(0, 0, 1.4); //for some reason the z offset seems to affect up/down
	//this particular mesh needs a reversed z offset ???

	GameObject* player = new GameObject("Player Vehicle");
	AABBVolume* volume = new AABBVolume(boundingSize);

	player->SetBoundingVolume(volume);

	player->GetTransform()
		.SetScale(Vector3(meshSize, meshSize, meshSize))
		.SetPosition(position);

	player->SetRenderObject(new GLTFRenderObject(player->GetTransform(), playerVehicle));
	player->GetRenderObject()->SetDrawOffset(meshOffset);

	player->SetPhysicsObject(new PhysicsObject(player->GetTransform(), player->GetBoundingVolume()));

	player->GetPhysicsObject()->SetInverseMass(inverseMass);
	player->GetPhysicsObject()->InitCubeInertia();

	world.AddGameObject(player);

	return player;
}

GameObject* GameInterface::AddEnemyToWorld(const Vector3& position) {
	float meshSize = 2.0f;
	float inverseMass = 0.5f;
	float boundingRadius = 2.0f;
	Vector3 meshOffset = Vector3(0, -1, 0);

	GameObject* character = new GameObject("Enemy");
	SphereVolume* volume = new SphereVolume(boundingRadius);

	character->SetBoundingVolume(volume);

	character->GetTransform()
		.SetScale(Vector3(meshSize, meshSize, meshSize))
		.SetPosition(position);

	character->SetRenderObject(new RenderObject(character->GetTransform(), enemyMesh, enemyMaterial));
	character->GetRenderObject()->SetDrawOffset(meshOffset);

	character->SetPhysicsObject(new PhysicsObject(character->GetTransform(), character->GetBoundingVolume()));

	character->GetPhysicsObject()->SetInverseMass(inverseMass);
	character->GetPhysicsObject()->InitSphereInertia();

	character->GetRenderObject()->SetAnimation(*enemyAnim);

	world.AddGameObject(character);

	return character;
}


GameObject* GameInterface::AddEnemyVehicleToWorld(const Vector3& position) {
	float meshSize = 0.025f;
	float inverseMass = 0.05f;
	Vector3 boundingSize = Vector3(2, 1.35f, 4);
	Vector3 meshOffset = Vector3(0, 0, -0.65f); //for some reason the z offset seems to affect up/down

	GameObject* character = new GameObject("Enemy Vehicle");

	AABBVolume* volume = new AABBVolume(boundingSize);
	character->SetBoundingVolume(volume);

	character->GetTransform()
		.SetScale(Vector3(meshSize, meshSize, meshSize))
		.SetPosition(position);

	character->SetRenderObject(new GLTFRenderObject(character->GetTransform(), enemyVehicle));
	character->GetRenderObject()->SetDrawOffset(meshOffset);

	character->SetPhysicsObject(new PhysicsObject(character->GetTransform(), character->GetBoundingVolume()));

	character->GetPhysicsObject()->SetInverseMass(inverseMass);
	character->GetPhysicsObject()->InitCubeInertia();

	world.AddGameObject(character);

	return character;
}

GameObject* GameInterface::AddHouseToWorld(const Vector3& position) {
	float meshSize = 5.0f;
	float inverseMass = 0;
	Vector3 boundingSize = Vector3(28, 1, 10);
	Vector3 meshOffset = Vector3(0, 0, 0); //for some reason the z offset seems to affect up/down

	GameObject* character = new GameObject("House");

	AABBVolume* volume = new AABBVolume(boundingSize);
	character->SetBoundingVolume(volume);

	character->GetTransform()
		.SetScale(Vector3(meshSize, meshSize, meshSize))
		.SetPosition(position);

	character->SetRenderObject(new GLTFRenderObject(character->GetTransform(), house));
	character->GetRenderObject()->SetDrawOffset(meshOffset);

	character->SetPhysicsObject(new PhysicsObject(character->GetTransform(), character->GetBoundingVolume()));

	character->GetPhysicsObject()->SetInverseMass(inverseMass);
	character->GetPhysicsObject()->InitCubeInertia();

	world.AddGameObject(character);

	return character;
}