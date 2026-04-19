#version 450


layout(location=0) in vec3 aPos;
layout(location=1) in vec2 aTexCoord;
layout(location=2) in vec3 aNormal;

layout(set=0,binding=0,std140) uniform GlobalUbo{
    mat4 projection;
    mat4 view;


}globalUbo;
layout(set=0,binding=1,std140) uniform InstanceUbo{
    mat4 model;
}instanceUbo;



layout(location=1) out vec2 vTexCoord;
void main() {

//FIXME projection[1][1]*=1.0f;
    gl_Position=globalUbo.projection * globalUbo.view * instanceUbo.model * vec4(aPos, 1.0);
    vTexCoord=aTexCoord;

}