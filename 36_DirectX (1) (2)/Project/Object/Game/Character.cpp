#include "Framework.h"
#include "Character.h"

Character::Character()
{
	vertexShader = new VertexShader(L"VertexTexture");
	 pixelShader = new  PixelShader(L"PixelTexture");

	 worldBuffer = new MatrixBuffer();
	 colorBuffer = new  ColorBuffer();
}

Character::~Character()
{
	for (pair<int, Animation*> action : actions)
		delete action.second;

	actions.clear();

	delete worldBuffer;
	delete colorBuffer;

	delete vertexShader;
	delete  pixelShader;
}

void Character::Update()
{
	if (curAction == nullptr)
		return;

	curAction->Update();
	Transform::Update();
}

void Character::Render()
{
	if (curAction == nullptr)
		return;

	worldBuffer->SetData(world);
	worldBuffer->VSSetBuffer(0);

	vertexShader->SetShader();
	 pixelShader->SetShader();

	colorBuffer->PSSetBuffer(0);

	curAction->Render();
}

void Character::SetAction(int state)
{
	if (this->state == state)
		return;

	this->state = state;

	curAction = actions[state];
	curAction->Play();
}

