#version 330 core
layout(location=0) in vec3 position;
layout(location=1) in vec4 color;
layout(location=2) in vec3 normal;
uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
out vec4 fragColor;
out vec3 fragNormal;
out vec3 fragPosition;
void main() {
    fragPosition=vec3(model*vec4(position,1));
    fragNormal=mat3(transpose(inverse(model)))*normal;
    fragColor=color; gl_Position=projection*view*vec4(fragPosition,1);
}
