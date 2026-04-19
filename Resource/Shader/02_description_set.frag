#version 450
layout(location = 1) in  vec2 vTexCoord;
layout(set=0,binding=2) uniform sampler2D uTexture0;
layout(set=0,binding=3) uniform sampler2D uTexture1;

layout(location = 0) out vec4 fColor;

void main(){
    fColor=mix(texture(uTexture0, vTexCoord), texture(uTexture1, vTexCoord), 0.5);
}