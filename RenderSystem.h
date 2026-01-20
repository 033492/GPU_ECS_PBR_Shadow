#pragma once
#include "RenderGraph.h"
#include "World.h"

class RenderSystem
{
public:
	RenderSystem(World& w):world(w){}
	void Render() { graph.Execute(); }

	RenderGraph graph;
	World& world;
};