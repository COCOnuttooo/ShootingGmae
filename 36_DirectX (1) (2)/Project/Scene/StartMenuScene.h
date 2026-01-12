#pragma once

class StartMenuScene : public Scene
{
public:
	StartMenuScene();
	~StartMenuScene();

	virtual void Update() override;
	virtual void Render() override;
	virtual void PostRender() override;

private:
	Object* background = nullptr;
	ShootingBackgroundAnim* backgroundAnim = nullptr;
	Object* titleImage = nullptr;
	
	Button* startButton = nullptr;
	Button* exitButton = nullptr;
};
