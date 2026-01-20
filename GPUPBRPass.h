#pragma once
#include "RenderPass.h"
#include "World.h"
#include "glad/glad.h"
#include <vector>

//struct DrawCommand
//{
//	GLuint count;
//	GLuint instanceCount;
//	GLuint firstIndex;
//	GLuint baseVertex;
//	GLuint baseInstance;
//
//};

struct DrawCommand {
	GLuint count;          // vertexCount
	GLuint instanceCount; // 1
	GLuint first;         // first vertex
	GLuint baseInstance;  // instance id
};

class GPUPBRPass :public RenderPass
{
public:
	GPUPBRPass(World& w, unsigned int shadow) :world(w), shadowMap(shadow)
	{
		glGenBuffers(1, &ssboTransforms);
		glGenBuffers(1, &indirectBuffer);
	}

	void Execute() override
	{
		size_t N = world.meshes.size();

		// 1. 构建 Indirect Draw 命令
		std::vector<DrawCommand> cmds(N);
		for (size_t i = 0; i < N; i++)
		{
			cmds[i].count = world.meshes[i].vertexCount;
			cmds[i].instanceCount = 1;
			cmds[i].first = 0;
			cmds[i].baseInstance = i;
		}

		glBindBuffer(GL_DRAW_INDIRECT_BUFFER, indirectBuffer);
		glBufferData(GL_DRAW_INDIRECT_BUFFER, sizeof(DrawCommand) * N, cmds.data(), GL_DYNAMIC_DRAW);

		// 2. 上传 Transform 到 SSBO
		glBindBuffer(GL_SHADER_STORAGE_BUFFER, ssboTransforms);
		glBufferData(GL_SHADER_STORAGE_BUFFER, sizeof(float) * 16 * N, nullptr, GL_DYNAMIC_DRAW);

		for (size_t i = 0; i < N; i++)
		{
			glBufferSubData(GL_SHADER_STORAGE_BUFFER, sizeof(float) * 16 * i, sizeof(float) * 16, world.transforms[i].model);
		}
		glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, ssboTransforms);

		// 3. 执行 GPU Driven 绘制
		glBindFramebuffer(GL_FRAMEBUFFER, 0);
		glViewport(0, 0, 800, 600);
		for (size_t i = 0; i < N; i++)
		{
			auto& m = world.meshes[i];
			auto& mat = world.materials[i];

			glUseProgram(mat.program);

			glActiveTexture(GL_TEXTURE0);
			glBindTexture(GL_TEXTURE_2D, shadowMap);

			glBindVertexArray(m.vao);
			glDrawArraysIndirect(GL_TRIANGLES, (void*)(sizeof(DrawCommand) * i));
			//glDrawElementsIndirect(GL_TRIANGLES, GL_UNSIGNED_INT, (void*)(sizeof(DrawCommand) * i));
		}
	}



private:
	World& world;
	unsigned int shadowMap;
	unsigned int ssboTransforms;
	unsigned int indirectBuffer;
};

class GPURenderPass : public RenderPass {
public:
	GPURenderPass(World& w) : world(w) {}

	void Execute() override {
		glBindFramebuffer(GL_FRAMEBUFFER, 0);
		glViewport(0, 0, 800, 600);

		for (size_t i = 0; i < world.meshes.size(); i++) {
			glUseProgram(world.materials[i].program);
			glBindVertexArray(world.meshes[i].vao);
			glDrawArrays(GL_TRIANGLES, 0, world.meshes[i].vertexCount);
		}
	}

private:
	World& world;
};