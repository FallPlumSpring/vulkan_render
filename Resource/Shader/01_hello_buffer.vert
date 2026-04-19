#version 450


layout(location=0) in vec3 aPos;
layout(location=1) in vec2 aTexCoord;
layout(location=2) in vec3 aNormal;

layout(push_constant) uniform PushConstants{
    mat4 model;
    mat4 view;
    mat4 projection;
    uint colorType;
} uPushConstants;

layout(location=0) out vec4 vColor;

void main() {


    gl_Position=uPushConstants.projection * uPushConstants.view * uPushConstants.model * vec4(aPos, 1.0);
    vColor=uPushConstants.colorType == 0 ? vec4(aNormal.x*0.5+0.5, aNormal.y*0.5+0.5, aNormal.z*0.5+0.5, 1.0) : vec4(aTexCoord, 0.0, 1.0);
}