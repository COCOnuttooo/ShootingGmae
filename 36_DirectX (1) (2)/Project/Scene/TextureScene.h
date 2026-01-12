#pragma once
#include <atomic>


namespace std
{
	class thread;
}

class TextureScene : public Scene
{
public:
	TextureScene();
	~TextureScene();

	virtual void Update() override;
	virtual void Render() override;

	virtual void PostRender() override;

private:

	ShootingBackground* bg1 = nullptr;
	ShootingBackground* bg2 = nullptr;
	//
	// ShootingBackLand* bgland1 = nullptr;
	// ShootingBackLand* bgland2 = nullptr;
	// ShootingBackLand* bgland3 = nullptr;
	// ShootingBackLand* bgland4 = nullptr;
	ShootingBackgroundAnim* backgroundAnim = nullptr;
	//ShootingSkillAnimation* SkillAnimation1 = nullptr;
	MainCharacter* MainCharacter1 = nullptr;
	ShootingRightUI* RightUI1 = nullptr;
	ShootingLeftUI* LeftUI1 = nullptr;
	ShootingHPUI* HPUI = nullptr;

	ShootingEnemyManager* EnemyManager = nullptr;
	ShootingCollisionManager* CollisionManager = nullptr;
	bool isSkillAnimationRunning = false;
	void SkillEndEvent();
	float LandResetTimer = 0.0f;
	bool isSecondLandStartRender = false;
	bool SwitchLand = true;

	void LoadAssets();
	void OnIntroComplete();

	// 로딩 상태 제어
	std::thread* loadingThread = nullptr;
	std::atomic<bool> isLoaded{ false };

	// Intro animation state - game starts after intro ends
	bool isIntroPlaying = true;
	bool isGameStarted = false;

	// Pause menu
	bool isPaused = false;
	Object* pauseOverlay = nullptr;
	Button* continueButton = nullptr;
	Button* newGameButton = nullptr;
	Button* exitButton = nullptr;

	void CreatePauseMenu();
	void TogglePause();
	void ResumeGame();
	void StartNewGame();
	void ExitToMenu();
};
