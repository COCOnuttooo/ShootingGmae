#pragma once

class Character : public Transform
{
public:
	Character();
	virtual ~Character();

	virtual void Update();
	virtual void Render();

	void SetAction(int state);

	virtual void AddAction() = 0;

protected:
	VertexShader* vertexShader;
	 PixelShader*  pixelShader;

	MatrixBuffer*  worldBuffer;
	 ColorBuffer*  colorBuffer;

	map<int, Animation*> actions;

	Animation* curAction = nullptr;

	int state = 0;

	float moveSpeed = 0.0f;

	Vector2 moveDir = {};

	Collider* bodyCollider;
};
