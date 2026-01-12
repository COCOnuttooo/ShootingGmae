#pragma once

class MainGame
{
public:
	MainGame();
	~MainGame();

	void Update();
	void Render();

	void SetUpImGui();
	void ImGuiNewFrame();

private:
	void ChangeScene(SceneType type);

private:
	Scene* scene = nullptr;
};
