#version 330
in vec2 uv;
out vec4 fragment;


void main()
{
    fragment = vec4(uv.x,uv.y,1,1);
}
