#version 330 core

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

in vec3 position;
in vec3 normal;
in vec2 tex_coord;

out vec3 norm;
out vec3 frag_pos;
out vec2 uv;

// A minimal vertex shader, it transforms the position from model
// space to the projection space. This shader can be used to display
// static geometry or CPU skinned meshes.
void main() {
  gl_Position = projection * view * model * vec4(position, 1.0);
  // vertex in world space
  frag_pos = vec3(model * vec4(position, 1.0));
  // normal in world space
  norm = vec3(model * vec4(normal, 0.0F));
  // pass through
  uv = tex_coord;
}
