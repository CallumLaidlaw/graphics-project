#version 400

layout(location = 0) in vec3 position; // The position variable has attribute position 0
layout(location = 1) in vec3 normal; // The normal variable has attribute position 1
layout(location = 2) in vec2 texcoord; // The texcoord variable has attribute position 2

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

out vec3 FragPos;
out vec3 Normal;
out vec2 ftexcoord;

void main() {
	vec4 worldPosition = model * vec4(position, 1.0);	
	FragPos = worldPosition.xyz;

	mat3 normalMatrix = transpose(inverse(mat3(model)));
	Normal = normalize(normalMatrix * normal);

	ftexcoord = texcoord;

	gl_Position = projection * view * worldPosition;
}
