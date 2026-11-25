#version 330 core
in vec4 fragColor;
in vec3 fragNormal;
in vec3 fragPosition;
uniform vec3 lightPos;
uniform bool unlit;
out vec4 outColor;
void main() {
    float lighting=1.0;
    if(!unlit) {
        vec3 n=normalize(fragNormal);
        if(!gl_FrontFacing) n=-n;
        float diffuse=max(dot(n,normalize(lightPos-fragPosition)),0.0);
        lighting=0.35+0.65*diffuse;
    }
    outColor=vec4(fragColor.rgb*lighting,fragColor.a);
}
