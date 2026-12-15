#version 450 
layout(location = 0) in vec3 inPosition;
layout(location = 1) in vec3 inColor;
layout(location = 1) out vec3 Color;
layout(push_constant) uniform PushConstants {
  mat4 mvp;
};
void main(){
  gl_Position = mvp * vec4(inPosition, 1.0);
  Color = inColor;
}
