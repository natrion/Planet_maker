#version 330
in vec2 uv;
out vec4 fragment;


void main()
{
    fragment = vec4(uv.x,uv.y,1,1);
    /*
    float SubdivideTriangleVisualIndex = 100;

    float colorMulX = round(uv.x *SubdivideTriangleVisualIndex)-SubdivideTriangleVisualIndex;
    float colorMulY = round(uv.y *SubdivideTriangleVisualIndex)-SubdivideTriangleVisualIndex;
    float mul= (0.5-abs(colorMulY)) *2 + (0.5-abs(colorMulX))*2 ;
    mul = pow(mul,4);
    mul *=  10;
    mul = min(mul,1);
    fragment = vec4(mul,mul,mul,1);*/
}
