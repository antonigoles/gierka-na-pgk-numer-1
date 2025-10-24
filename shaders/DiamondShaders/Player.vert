#version 330 core
layout (location = 0) in vec3 vertex_pos;

uniform vec2 position;
uniform float rotation;
uniform float scale;
uniform float totalTime;

out vec2 colorData; 
out float distanceToFinish;

void main()
{
    vec2 transformed_position = position + vec2(
        vertex_pos.x * cos(rotation) - vertex_pos.y*sin(rotation),
        vertex_pos.x * sin(rotation) + vertex_pos.y*cos(rotation)
    ) * scale;

    gl_Position = vec4(transformed_position.xy, 1.0, 1.0);

    colorData = vertex_pos.xy;

    vec2 vdiff = position - vec2(0.88, 0.88);
    distanceToFinish = sqrt(vdiff.x * vdiff.x + vdiff.y * vdiff.y);
    colorData = vertex_pos.xy;
}
