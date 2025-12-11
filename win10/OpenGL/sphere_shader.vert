#version 430 core
layout(location = 0) in vec3 posVertex;
layout(location = 1) in vec3 normals;

uniform mat4 MVP;
uniform mat4 model_matrix;

uniform vec3 offset = vec3(0.0f, 0.0f, 0.0f);

out vec3 out_position;
out vec3 out_normal;

void main()
{
	out_position = vec3(model_matrix * vec4(posVertex + offset, 1.0));
	out_normal = mat3(transpose(inverse(model_matrix))) * normals;
	gl_Position = MVP * vec4(posVertex + offset, 1.0);
}
