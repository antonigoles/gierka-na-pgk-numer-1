#version 330 core
layout (location = 0) in vec3 vertex_pos;
out vec2 pos;

void main()
{
    gl_Position = vec4(vertex_pos.xy, 1.0, 1.0);
    pos = vertex_pos.xy;
}
