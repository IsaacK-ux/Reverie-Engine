#version 450

out vec4 FragColor;

in vec2 TexCoords;
in vec3 FragPos;
in vec3 Normal;

uniform vec3 objectColor;
uniform vec3 lightColor;

uniform sampler2D texture_diffuse1;
uniform sampler2D texture_specular;
uniform sampler2D texture_normal;
uniform sampler2D texture_emission;
uniform sampler2D texture_ramp;  

void main()
{
  vec3 ambient = vec3(0.0f, 0.0f, 0.0f);
  vec3 norm = normalize(Normal);
  vec3 lightDir = normalize(vec3(0.0, 100.0, 100.0) - FragPos);

  float diff = max(dot(norm, lightDir), 0.0);
  vec3 diffuse = diff * lightColor;

  vec3 result = (ambient + diffuse);
  FragColor = texture(texture_diffuse1, TexCoords) * vec4(result, 1.0);
}