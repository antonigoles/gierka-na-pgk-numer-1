#version 330 core
out vec4 FragColor;

uniform float totalTime;
in vec2 pos; 

void main()
{
    float dff = sqrt((pos.x - 0.88) * (pos.x - 0.88) + (pos.y - 0.88) * (pos.y - 0.88));

    float t = sin(20 * dff - 6*totalTime + 5);
    t = t > 0 ? t : 0;
    t = t*t;
    FragColor = ((1 - t) * vec4(0.1, 0.1, 0.2, 1.0f) + t * vec4(0.3, 0.3, 0.4, 1.0f)) * 0.1f;
}
