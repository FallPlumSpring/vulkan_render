
#version 450
layout(location=0) in vec4 vertexColor; // 从顶点着色器传入的颜色
layout(location=0) out vec4 fragmentColor; // 输出到帧缓冲的颜色
void main(){
    fragmentColor=vertexColor; // 将顶点颜色直接输出为片段颜色
}