#pragma once
#include "ShootingEnemyBulletManager.h"

// Forward declare the enums
enum class SpawnPatternType;
enum class BulletPatternType;

class ShootingEnemy : public Character
{
    enum State
    {
        IDLE,
        MOVE,
        HIT,
        DEAD
    };
public:
    ShootingEnemy();
    ~ShootingEnemy();

    void Update();
    void Render() override;
    virtual void AddAction() override;
    void Move();
    void FireBullet();
    bool GetIsActive() {return isActive;};
    bool IsDying() { return state == DEAD; }  // True when in death animation
    bool Spawn();
    bool Spawn(Vector2 SpawnTranslation, int MovingPattern, float param1, float param2, Vector2 center = Vector2(0, 0), float angle = 0.0f);
    // New spawn with bullet pattern
    bool SpawnWithPattern(Vector2 SpawnTranslation, int MovingPattern, int BulletPattern,
                          float param1, float param2, Vector2 center = Vector2(0, 0), float angle = 0.0f);
    ColliderCircle* GetCollider() {return collider;}
    void GetHit();
    void FinishHitAnimation();
    void Dead();
    void Kill();  // Force death (used by skill)
    void SetHP(int inHP) {HP = inHP;}

private:
    int MovingPatternIndex = 0;
    int BulletPatternIndex = 0;  // New: bullet pattern type
    float MoveSpeed;
    float FireRate;
    float HP = 5;
    ColliderCircle* collider;
    float moveTime;
    float patternParam1;
    float patternParam2;
    float patternParam3;  // For swoop curve control
    float patternParam4;  // For additional pattern data

    ID3D11RasterizerState* rsState_ScissorEnabled;
    ID3D11RasterizerState* rsState_Default;

    Vector2 centerPoint;
    Vector2 entryPoint;     // Where enemy enters screen
    Vector2 targetPoint;    // Where enemy is heading
    float initialAngle;

    // Swoop pattern state
    bool hasReachedTarget = false;
    float swoopPhase = 0.0f;

private:
    float shootTimer = 0.0f;
    float shootInterval = 2.0f;
    ShootingEnemyBulletManager* bulletManager = nullptr;
    Vector2 playerPosition;

    // Pattern specific shooting variables
    bool hasShotOnce = false;
    float lastZigZagDirection = 1.0f;
    int burstCount = 0;         // For burst fire patterns
    float burstTimer = 0.0f;    // Timer between burst shots
    float spiralAngle = 0.0f;   // For spiral bullet pattern

    // Cached difficulty multipliers (set at spawn time)
    float cachedFireRateMultiplier = 1.0f;
    float cachedBulletSpeedMultiplier = 1.0f;
    int cachedBonusSpreadBullets = 0;
    float cachedEnemySpeedMultiplier = 1.0f;

    // Firing pattern helpers
    void FireSingleDown();
    void FireAimedSingle();
    void FireSpread3Way();
    void FireSpread5Way();
    void FireBurst3();
    void FireRadial8();
    void FireSpiral();
    void FireDoubleShot();

public:
    void SetBulletManager(ShootingEnemyBulletManager* manager) { bulletManager = manager; }
    void SetPlayerPosition(Vector2 pos) { playerPosition = pos; }

    // Screen visibility tracking for accurate counting
    bool IsOnScreen() const { return translation.y <= WIN_HEIGHT && translation.y >= -50.0f; }
    bool HasBeenCounted() const { return hasBeenCounted; }
    void SetCounted() { hasBeenCounted = true; }
    void ResetCounted() { hasBeenCounted = false; }

private:
    bool hasBeenCounted = false;
};
