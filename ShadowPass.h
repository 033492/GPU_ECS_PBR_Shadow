#pragma once
#include "World.h"
#include "glad/glad.h"

class ShadowPass : public RenderPass
{
public:
	ShadowPass(World& w) :world(w)
	{
		glGenFramebuffers(1, &fbo);
		glGenTextures(1, &depthMap);

		glBindTexture(GL_TEXTURE_2D, depthMap);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, 1024,
			1024, 0, GL_DEPTH_COMPONENT, GL_FLOAT, nullptr);

		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);

		float borderColor[] = { 1.0,1.0,1.0f,1.0 };
		glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR,borderColor);
		glBindFramebuffer(GL_FRAMEBUFFER, fbo);
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, depthMap, 0);
		glDrawBuffer(GL_NONE);
		glReadBuffer(GL_NONE);
		glBindFramebuffer(GL_FRAMEBUFFER, 0);
	}

	void Execute() override
	{
		glViewport(0, 0, 1024, 1024);
		glBindFramebuffer(GL_FRAMEBUFFER, fbo);
		glClear(GL_DEPTH_BUFFER_BIT);

		for (size_t i = 0; i < world.meshes.size(); i++)
		{
			auto& m = world.meshes[i];
			glBindVertexArray(m.vao);
			//glDrawElements(GL_TRIANGLES, m.indexCount, GL_UNSIGNED_INT, 0);
			glDrawArrays(GL_TRIANGLES, 0, m.vertexCount);
		}
		glBindFramebuffer(GL_FRAMEBUFFER, 0);
	}
	unsigned int depthMap;
private:
	World& world;
	unsigned int fbo;
};