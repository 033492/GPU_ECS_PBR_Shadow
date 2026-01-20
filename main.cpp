#include <Windows.h>
#include <glad/glad.h>
#include "World.h"
#include "RenderSystem.h"
#include "ShadowPass.h"
#include "GPUPBRPass.h"
#include "Shader.h"
#include <cmath>

LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)
{
	if (msg == WM_DESTROY) PostQuitMessage(0);

	return DefWindowProc(hwnd, msg, wp, lp);
}

void MakePerspective(float* m, float fov, float aspect, float nearZ, float farZ) {
	float t = tanf(fov * 0.5f);
	memset(m, 0, sizeof(float) * 16);

	m[0] = 1.0f / (aspect * t);
	m[5] = 1.0f / t;
	m[10] = -(farZ + nearZ) / (farZ - nearZ);
	m[11] = -1.0f;
	m[14] = -(2.0f * farZ * nearZ) / (farZ - nearZ);
}

void MakeView(float* m, float x, float y, float z) {
	memset(m, 0, sizeof(float) * 16);
	m[0] = m[5] = m[10] = m[15] = 1.0f;
	m[12] = -x;
	m[13] = -y;
	m[14] = -z;
}

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE, LPSTR, int)
{
	WNDCLASS wc{};
	wc.lpfnWndProc = WindowProc;
	wc.hInstance = hInst;
	wc.lpszClassName = "GPUECS";
	RegisterClass(&wc);

	HWND hwnd = CreateWindow("GPUECS", "GPUECS", WS_OVERLAPPEDWINDOW | WS_VISIBLE, 100, 100,
		800, 600, nullptr, nullptr, hInst, nullptr);

	HDC dc = GetDC(hwnd);

	PIXELFORMATDESCRIPTOR pfd{ sizeof(pfd),1 };

	pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
	pfd.iPixelType = PFD_TYPE_RGBA;

	pfd.cColorBits = 32;
	pfd.cDepthBits = 24;

	int pf = ChoosePixelFormat(dc, &pfd);
	SetPixelFormat(dc, pf, &pfd);

	HGLRC rc = wglCreateContext(dc);
	wglMakeCurrent(dc, rc);
	if (!gladLoadGL()) {
		MessageBoxA(nullptr, "GLAD failed", "Error", MB_OK);
		return -1;
	}
	glEnable(GL_DEPTH_TEST);
	glViewport(0, 0, 800, 600);

	//ECS
	World world;
	world.CreateEntity();

	float Projection[16] = {
	 1.0f, 0, 0, 0,
	 0, 1.0f, 0, 0,
	 0, 0, -1.002f, -1,
	 0, 0, -0.2002f, 0
	};

	float View[16] = {
	1,0,0,0,
	0,1,0,0,
	0,0,1,0,
	0,0,-2.5f,1
	};

	float view[16];
	float proj[16];

	MakeView(view, 0.0f, 0.0f, 2.5f); // 相机往后退
	MakePerspective(proj, 45.0f * 3.14159f / 180.0f, 800.0f / 600.0f, 0.1f, 1000.0f);

	Transform t{};
	t.model[0] = t.model[5] = t.model[10] = t.model[15] = 1.0f;

	//float verts[] = { -0.5f,-0.5f,0.5f,-0.5f,0,0.0f,0.5f,0 };
	float verts[] = {
   -0.5f,-0.5f,0,
	0.5f,-0.5f,0,
	0.0f, 0.5f,0
	};
	unsigned int vao, vbo;
	glGenVertexArrays(1, &vao);
	glGenBuffers(1, &vbo);
	glBindVertexArray(vao);
	glBindBuffer(GL_ARRAY_BUFFER, vbo);
	glBufferData(GL_ARRAY_BUFFER, sizeof(verts), verts, GL_STATIC_DRAW);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);
	glEnableVertexAttribArray(0);

	unsigned int shader = CreateGPUPBRShader();

	world.transforms.push_back(t);
	world.meshes.push_back({ vao,3 });
	world.materials.push_back({ shader });

	glUseProgram(shader);
	glUniformMatrix4fv(glGetUniformLocation(shader, "uView"), 1, GL_FALSE, view);
	glUniformMatrix4fv(glGetUniformLocation(shader, "uProj"), 1, GL_FALSE, proj);


	RenderSystem renderer(world);
	auto* shadow = new ShadowPass(world);

	renderer.graph.AddPass(shadow);
	renderer.graph.AddPass(new GPUPBRPass(world, shadow->depthMap));
	//renderer.graph.AddPass(new GPURenderPass(world));

	MSG msg;
	while (true) {
		if (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
		{
			if (msg.message == WM_QUIT)break;
			DispatchMessage(&msg);
		}
		
		glClearColor(0, 0, 0, 1);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		renderer.Render();
		
		SwapBuffers(dc);
		
	}
	return 0;
}