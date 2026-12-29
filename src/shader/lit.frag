#version 330 core

in vec3 norm;
in vec3 frag_pos;
in vec3 uv;

uniform vec3 light;
uniform sampler2D tex0;

out vec4 color;

// directional light + texture sampling
void main() {
  vec4 diffuse_color = texture(tex0, uv);

  vec3 n = normalize(norm);
  vec3 l = normalize(light);
  float diffuse_intensity = clamp(dot(n, l), 0, 1);
  color = diffuse_color * diffuse_intensity;
}
