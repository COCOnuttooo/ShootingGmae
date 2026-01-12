#pragma once

class TutorialScene : public Scene
{
public:
	TutorialScene();
	~TutorialScene();

	virtual void Update() override;
	virtual void Render() override;

private:
	Object* object;

	XMFLOAT2 translation;

	XMFLOAT4X4 S, R, T;

	XMMATRIX      worldMatrix;
	MatrixBuffer* worldBuffer;

	float theta = 0.0f;
};
