#pragma once

enum class SceneType
{
	START_MENU,
	GAME
};

class SceneManager : public Singleton<SceneManager>
{
public:
	SceneManager() = default;
	~SceneManager() = default;

	void RequestSceneChange(SceneType type)
	{
		nextScene = type;
		sceneChangeRequested = true;
	}

	bool IsSceneChangeRequested() const { return sceneChangeRequested; }

	SceneType GetNextScene()
	{
		sceneChangeRequested = false;
		return nextScene;
	}

private:
	SceneType nextScene = SceneType::START_MENU;
	bool sceneChangeRequested = false;
};
