#pragma once

class ShootingEnemyManager;

class ShootingRightUI
{
public:
    ShootingRightUI();
    ~ShootingRightUI();

    void Update();
    void Render();
    void PostRender();

    void SetEnemyManager(ShootingEnemyManager* manager) { enemyManager = manager; }

    // Intro animation system
    void PlayIntroAnimation();
    void SetIntroEndCallback(function<void()> callback) { introEndCallback = callback; }
    bool IsIntroPlaying() const { return isIntroPlaying; }

private:
    Object* BackgroundPanel;
    Object* MainCharacterImage1;
    Object* InteriorImage_Idle;
    Object* InteriorImage_Alert;
    Object* MonitorScreen;
    RightCharacterImages* RightCharacterImages1;
    ShootingEnemyManager* enemyManager = nullptr;

    // Decorative UI elements to fill blank spaces
    vector<Object*> decorativeMoons;
    vector<Object*> decorativeStars;
    void StartHitEffect();
    void EndHitEffect();
    void GetHitEffect();
    void RenderScoreScreen();
    void OnIntroAnimationEnd();
    bool IsIdleState = true;
    bool IsGetHit = false;
    float AlarmRate = 0.1f;
    float AlarmTime = 0.0f;
    vector<Object*> Gauges;
    int GaugeIndex = 0;

    // Intro animation state
    bool isIntroPlaying = false;
    function<void()> introEndCallback = nullptr;
};
