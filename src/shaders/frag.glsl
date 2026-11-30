#version 460 core
out vec4 FragColor;
in vec3 pos;

uniform sampler2D t;
in vec2 TexCoords;

void main()
{
    FragColor = vec4(texture(t, TexCoords));
    // FragColor = vec4(1,1,1,1);
}