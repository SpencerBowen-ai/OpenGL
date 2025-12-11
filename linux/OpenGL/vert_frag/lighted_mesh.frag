#version 430 core

in vec3 out_normal;
in vec3 out_position;

uniform float material_shininess = 1.0f;
uniform vec3 light_dir = vec3(-1.0, 0.0, 0.0);
uniform vec3 light_ambient = vec3(0.8, 0.8, 0.8);
uniform vec3 light_diffuse = vec3(0.6, 0.6, 0.6);;
uniform vec3 light_specular = vec3(0.2, 0.2, 0.2);
uniform vec3 view_position = vec3(1.0, 0.0, 0.0);;
uniform vec3 model_color = vec3(1.0, 0.0, 0.0);
uniform float alpha = 1.0f;

out vec4 fragColor;

void main()
{
	vec3 ambient = light_ambient * vec3(model_color);
	vec3 norm = normalize(out_normal);
	float diff = max(dot(norm, light_dir), 0.0);
	vec3 diffuse = light_diffuse * (diff * vec3(model_color));
	vec3 view_dir = normalize(view_position - out_position);
	vec3 reflect_dir = reflect(-light_dir, norm);
	float spec = pow(max(dot(view_dir, reflect_dir), 0.0), material_shininess);
	vec3 specular = light_specular * (spec * vec3(model_color));
	vec3 result = ambient + diffuse + specular;
	fragColor = vec4(model_color, alpha);
}
