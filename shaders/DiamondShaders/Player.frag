#version 330 core
in vec4 gl_FragCoord;
in vec2 colorData; 
in float distanceToFinish;

out vec4 FragColor;

void main()
{
    float t = ((colorData.x + 1.0)/2.0);
    FragColor = t * vec4(0.8, 0.7, 0.5, 1.0) + (1-t) * vec4(0.1, 0.3, 0.8, 1.0);
    
    float x = distanceToFinish;
    float t2 = -0.125f * x * x + 1;
    t2 = t2 > 0 ? t2 : 0;
    t2 = pow(t2, 6);

    FragColor = (1-t2) * FragColor + t2 * vec4(0.2, 0.1, 0.0, 1.0);
}
