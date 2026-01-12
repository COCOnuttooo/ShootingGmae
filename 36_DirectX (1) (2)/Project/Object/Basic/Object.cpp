#include "Framework.h"
#include "Object.h"

Object::Object(Vector2 size)
{
    texture = nullptr;  // Initialize to nullptr for solid color rendering

    Vector3 pos  = { 0, 0, 0 };

    float L = pos.x - size.x * 0.5f;
    float R = pos.x + size.x * 0.5f;
    float B = pos.y - size.y * 0.5f;
    float T = pos.y + size.y * 0.5f;
    TextureSize = size;
	vertices =
    {
        { Vector3(L, T, 0.0f), Vector2(0.0f, 0.0f) }, //LT
        { Vector3(R, T, 0.0f), Vector2(1.0f, 0.0f) }, //RT
        { Vector3(L, B, 0.0f), Vector2(0.0f, 1.0f) }, //LB
        { Vector3(R, B, 0.0f), Vector2(1.0f, 1.0f) }, //RB
        //BackFace Culling

        //Polygon
    };

    indices =
    {
        0, 1, 2,
        2, 1, 3
    };


    vertexBuffer = new VertexBuffer(vertices);
     indexBuffer = new  IndexBuffer(indices);

    vertexShader = new VertexShader(L"VertexTexture");
     pixelShader = new  PixelShader(L"PixelTexture");

     worldBuffer = new MatrixBuffer();
     colorBuffer = new  ColorBuffer();
}

Object::Object(wstring file, Vector2 uvStart, Vector2 uvEnd)
{
    texture = Texture::GetTexture(file);

    Vector3 pos  = { 0, 0, 0 };
    Vector2 size = texture->GetSize();

    float L = pos.x - size.x * 0.5f;
    float R = pos.x + size.x * 0.5f;
    float B = pos.y - size.y * 0.5f;
    float T = pos.y + size.y * 0.5f;

	vertices =
    {
        { Vector3(L, T, 0.0f), Vector2(uvStart.x, uvStart.y) }, //LT
        { Vector3(R, T, 0.0f), Vector2(  uvEnd.x, uvStart.y) }, //RT
        { Vector3(L, B, 0.0f), Vector2(uvStart.x,   uvEnd.y) }, //LB
        { Vector3(R, B, 0.0f), Vector2(  uvEnd.x,   uvEnd.y) }, //RB
    };

    indices =
    {
        0, 1, 2,
        2, 1, 3
    };


    vertexBuffer = new VertexBuffer(vertices);
     indexBuffer = new  IndexBuffer(indices);

    vertexShader = new VertexShader(L"VertexTexture");
     pixelShader = new  PixelShader(L"PixelTexture");

     worldBuffer = new MatrixBuffer();
     colorBuffer = new  ColorBuffer();
}

Object::~Object()
{
    delete vertexBuffer;
    delete  indexBuffer;
    delete vertexShader;
    delete  pixelShader;
    delete  worldBuffer;
    delete  colorBuffer;
}

void Object::Render()
{
    vertexBuffer->SetBuffer();
     indexBuffer->SetBuffer();

    vertexShader->SetShader();
     pixelShader->SetShader();

     worldBuffer->SetData(world);
     worldBuffer->VSSetBuffer(0);

     colorBuffer->PSSetBuffer(0);

     if (texture)
         texture->SetPS();
     else
     {
         // Unbind any previous texture to avoid ghost rendering
         ID3D11ShaderResourceView* nullSRV = nullptr;
         DC->PSSetShaderResources(0, 1, &nullSRV);
     }

    DC->DrawIndexed(indices.size(), 0, 0);
}
