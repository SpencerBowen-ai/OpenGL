#version 430 core

layout(location = 0) in vec3 vertex_position;
layout(location = 1) in vec3 vertex_color;

uniform mat4 MVP;

out vec3 out_color;

void main()
{
	out_color = vertex_color;
	gl_Position = MVP * vec4(vertex_position, 1.0);
	
}