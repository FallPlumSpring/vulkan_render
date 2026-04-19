#version 450
out gl_PerVertex{//内置输出变量，必须声明才能使用gl_Position
    vec4 gl_Position;
};

layout(location=0) out vec4 vertexColor;
vec4 color[]={//归一化
    vec4(1,0,0,1),
    vec4(0,1,0,1),
    vec4(0,0,1,1)

};
vec3 vertex[]={
    vec3(-0.5,-0.5,0),
    vec3(0.5,-0.5,0),  
    vec3(0.0,0.5,0)
};//相当于固定了
void main(){
vec3 inPos=vertex[gl_VertexIndex];
gl_Position=vec4(inPos.x,-inPos.y,inPos.z,1.0);//根据顶点索引选择位置,opengl y轴向上，vulkan y轴向下，所以顶点坐标需要调整
vertexColor=color[gl_VertexIndex];//根据顶点索引选择颜色
}
//gl_Position--vec4
//gl_VertexIndex
//layout 显式写