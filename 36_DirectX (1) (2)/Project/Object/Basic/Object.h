#pragma once

class Object : public Transform
{
public:
	Object(Vector2 size);
	Object(wstring file, Vector2 uvStart = Vector2(0, 0), Vector2 uvEnd = Vector2(1, 1));
	~Object();

	void Render();

	Vector2 GetSize()
	{
		return Vector2
		(
			texture->GetSize().x * globalScale.x,
			texture->GetSize().y * globalScale.y
		 );
	}
	Vector2 GetTextureSize() {return texture->GetSize();};
	void SetColor(Vector4 color) { colorBuffer->SetData(color); }
	void SetTexture(wstring file) { texture = Texture::GetTexture(file); }

protected:
	vector<VertexTexture> vertices;
	vector<UINT>           indices;

	VertexBuffer* vertexBuffer;
	 IndexBuffer*  indexBuffer;

	VertexShader* vertexShader;
	 PixelShader*  pixelShader;

	MatrixBuffer*  worldBuffer;
	 ColorBuffer*  colorBuffer;

	Texture* texture;

protected:
	Vector2 TextureSize;
};
