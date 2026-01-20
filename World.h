#pragma once
#include <vector>
#include "ECS.h"
#include "Components.h"

class World 
{
public:
	Entity CreateEntity() { return next++;}

	std::vector<Transform> transforms;
	std::vector<Mesh> meshes;
	std::vector<Material> materials;
	std::vector<Light> lights;
private:
	Entity next = 0;
};