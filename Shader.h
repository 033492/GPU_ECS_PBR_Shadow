#pragma once
#include "glad/glad.h"

inline unsigned int CreateGPUPBRShader()
{
	const char* vs = R"(
#version 450 core
layout(location = 0) in vec3 aPos;

layout(std430,binding=0) buffer Transforms{
    mat4 models[];
};

 uniform mat4 uView;
 uniform mat4 uProj;

out vec FragPos;
void main(){
	mat4 model = models[gl_BaseInstance];
	FragPos = vec3(model * vec4(aPos,1.0));
	gl_Position = uProj * uView * model * vec4(aPos,1.0);
}
)";

	const char* fs = R"(
#version 450 core
out vec4 FragColor;
uniform sampler2D shadowMap;

void main(){
FragColor = vec4(1,1,1,1.0);
}

)";
	auto compile = [](GLenum t, const char* s) {
		unsigned int sh = glCreateShader(t);
		glShaderSource(sh, 1, &s, nullptr);
		glCompileShader(sh);
		return sh;
		};

	unsigned int prog = glCreateProgram();
	unsigned int v = compile(GL_VERTEX_SHADER, vs);
	unsigned int f = compile(GL_FRAGMENT_SHADER, fs);

	glAttachShader(prog, v);
	glAttachShader(prog, f);
	glLinkProgram(prog);

	glDeleteShader(v);
	glDeleteShader(f);
	return prog;


}