#version 330 core
in vec2 colorData; 
in float distanceToPlayer;

out vec4 FragColor;


void main()
{
    FragColor = vec4(
        (colorData.x + 1.0) / 2, 
        (colorData.y + 1.0) / 2, 
        1.0f + (colorData.x + colorData.y) / 2, 
        1.0f
    );

    float x = distanceToPlayer;
    float t = -10*x * x + 1;
    t = t > 0 ? t : 0;

    FragColor = (1-t) * FragColor + t * vec4(1.0, 1.0, 1.0, 1.0);
}
