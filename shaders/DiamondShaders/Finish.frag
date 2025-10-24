#version 330 core
in vec4 gl_FragCoord;
in vec2 colorData; 
in float distanceToPlayer;

out vec4 FragColor;

uniform float totalTime;

void main()
{
    FragColor = vec4(
        (colorData.x + 1.0) / 0.1, 
        (colorData.y + 1.0) / 0.2, 
        1.0f + (colorData.x + colorData.y) / 2, 
        1.0f
    );

    // blend FragColor with white over time
    FragColor = (FragColor + vec4(1.0f, 1.0f, 1.0f, 1.0f) * sin(2 * totalTime)) / 2.0f;

    float x = distanceToPlayer;
    float t = -0.125f * x * x + 1;
    t = t > 0 ? t : 0;

    FragColor = (1-t) * FragColor + t * vec4(0.0, 1.0, 0.2, 1.0);
}
