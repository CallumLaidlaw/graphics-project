#version 330

layout(location = 0) in vec3 position;
layout(location = 1) in vec3 normal;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

out vec3 fragPos;
out vec3 Normal;

void main() {
    vec4 worldPosition = model * vec4(position, 1.0);
    fragPos = worldPosition.xyz;

    Normal = mat3(transpose(inverse(model))) * normal;
    gl_Position = projection * view * worldPosition;
}
