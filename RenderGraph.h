#pragma once
#include <vector>
#include "RenderPass.h"

class RenderGraph
{
public:
	void AddPass(RenderPass* p) { passes.push_back(p); }

	void Execute() {
		for (auto* p : passes) p->Execute();
	}
private:
	std::vector<RenderPass*> passes;
};