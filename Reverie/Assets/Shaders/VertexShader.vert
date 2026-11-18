#version 450

layout(location = 0) in vec3  aPos;
layout(location = 1) in vec3  aNormal;
layout(location = 2) in vec2  aTexCoords;
layout(location = 3) in vec3  aTangent;
layout(location = 4) in vec3  aBitangent;
layout(location = 5) in ivec4 aBoneIDs;
layout(location = 6) in vec4  aWeights;

uniform mat4 u_view;
uniform mat4 u_projection;
uniform mat4 u_model;

out vec3 FragPos;
out vec3 Normal;
out vec2 TexCoords;

void main()
{
  gl_Position = u_projection * u_view * u_model * vec4(aPos, 1.0);

  Normal = mat3(transpose(inverse(u_model))) * aNormal;
  FragPos = vec3(u_model * vec4(aPos, 1.0));
  TexCoords = aTexCoords;
}