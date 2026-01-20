#pragma once

struct Transform 
{
	float model[16];
};

struct Mesh
{
	unsigned int vao;
	//unsigned int indexCount;
	unsigned int vertexCount;//顶点数量（非索引绘制）
};

struct Material
{
	unsigned int program;
};

struct Light
{
	float direction[3];
};