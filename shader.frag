#version 450
layout (location=1) in vec3 Color;
layout (location = 0) out vec4 outColor;
void main(){
  outColor = vec4(Color, 1.0);
}
