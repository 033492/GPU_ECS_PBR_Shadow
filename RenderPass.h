#pragma once
class RenderPass
{
public:
	virtual ~RenderPass() {}
	virtual void Execute() = 0;
};