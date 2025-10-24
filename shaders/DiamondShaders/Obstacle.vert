#version 330 core
layout (location = 0) in vec3 vertex_pos;

uniform vec2 position;
uniform float rotation;
uniform float scale;
uniform float totalTime;

uniform float finishAnimationTime;

uniform vec2 playerObjectPosition;

out vec2 colorData;
out float distanceToPlayer;

void main()
{
    float shift = sqrt((position.x - 0.88) * (position.x - 0.88) + (position.y - 0.88) * (position.y - 0.88));
    float x = max(0, finishAnimationTime - shift);
    float mult = -4 * x*x + 2.5 * x + 1;
    float eScale = max(0, scale * mult);
    
    float safeY = position.y == 0 ? 1 : position.y;
    float eRotation = rotation + sin(totalTime * 25 + (position.x / safeY) * position.x) * 0.05;

    vec2 transformed_position = position + vec2(
        vertex_pos.x * cos(eRotation) - vertex_pos.y*sin(eRotation),
        vertex_pos.x * sin(eRotation) + vertex_pos.y*cos(eRotation)
    ) * eScale;

    gl_Position = vec4(transformed_position.xy, 0.0, 1.0);

    vec2 vdiff = position - playerObjectPosition;
    distanceToPlayer = sqrt(vdiff.x * vdiff.x + vdiff.y * vdiff.y);
    colorData = vertex_pos.xy;
}
