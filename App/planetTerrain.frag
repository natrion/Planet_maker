#version 330
in vec2 uv;
in vec3 normal;
out vec4 fragment;


void main()
{
    //fragment = vec4(uv.x,uv.y,1,1);
    fragment = vec4(normal.x,normal.y,normal.z,1);
}
