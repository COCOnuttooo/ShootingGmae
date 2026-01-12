#pragma once
#include "ShootingEnemyBulletManager.h"

// Boss phase enumeration
enum class BossPhase
{
    PHASE_1,    // 100%-66% HP: Simple patterns, slow
    PHASE_2,    // 66%-33% HP: Aggressive patterns, faster
    PHASE_3     // 33%-0% HP: Complex patterns, fastest
};

// Boss attack pattern types (more complex than regular enemies)
enum class BossAttackPattern
{
    SPIRAL_DUAL,        // Two spirals rotating opposite directions
    RADIAL_16,          // 16-way radial burst
    AIMED_SPREAD_7WAY,  // 7-way aimed at player
    CROSS_LASER,        // Four cardinal direction streams
    CIRCLE_BURST,       // Expanding circle of bullets
    RANDOM_SPRAY,       // Random directions rapid fire
    HOMING_SALVO,       // Multiple aimed shots
    PHASE3_COMBO        // Combination of multiple patterns
};

class ShootingBoss : public Character
{
    enum State
    {
        IDLE,
        HIT,
        DEAD,
        ENTERING,
        PHASE_TRANSITION
    };

public:
    ShootingBoss();
    ~ShootingBoss();

    void Update();
    void Render() override;
    virtual void AddAction() override;

    // Spawning
    bool Spawn(int waveNumber);
    void Despawn();

    // Combat
    void GetHit(float damage = 1.0f);
    void Kill();

    // Accessors
    bool GetIsActive() const { return isActive; }
    bool IsBossFight() const { return isActive && state != ENTERING; }
    float GetHPPercent() const { return (maxHP > 0) ? (HP / maxHP) : 0.0f; }
    float GetHP() const { return HP; }
    float GetMaxHP() const { return maxHP; }
    ColliderCircle* GetCollider() { return collider; }
    BossPhase GetCurrentPhase() const { return currentPhase; }

    // Dependencies
    void SetBulletManager(ShootingEnemyBulletManager* manager) { bulletManager = manager; }
    void SetPlayerPosition(Vector2 pos) { playerPosition = pos; }

private:
    // HP System
    float HP;
    float maxHP;
    int waveMultiplier;

    // Phase System
    BossPhase currentPhase;
    void UpdatePhase();
    void OnPhaseTransition(BossPhase newPhase);

    // Movement
    void Move();
    void EnterScreen();
    float moveSpeed;
    float phaseSpeedMultiplier;
    Vector2 targetPosition;
    Vector2 entryPosition;
    float moveTime;

    // Movement patterns per phase
    void MovePhase1();
    void MovePhase2();
    void MovePhase3();

    // Attack System
    void FireBullets();
    void SelectAttackPattern();
    float shootTimer;
    float shootInterval;
    BossAttackPattern currentAttackPattern;
    float patternTimer;
    float patternDuration;

    // Boss-specific attack patterns
    void FireSpiralDual();
    void FireRadial16();
    void FireAimedSpread7Way();
    void FireCrossLaser();
    void FireCircleBurst();
    void FireRandomSpray();
    void FireHomingSalvo();
    void FirePhase3Combo();

    // Pattern state tracking
    float spiralAngle1;
    float spiralAngle2;
    int burstCount;
    float burstTimer;
    int laserStreamCount;

    // Collider
    ColliderCircle* collider;

    // Rendering
    ID3D11RasterizerState* rsState_ScissorEnabled;
    ID3D11RasterizerState* rsState_Default;

    // Dependencies
    ShootingEnemyBulletManager* bulletManager;
    Vector2 playerPosition;

    // Entry animation
    float entryTimer;
    float entryDuration;
    bool hasEnteredScreen;

    // Phase transition effects
    float transitionTimer;
    float transitionDuration;
    bool isInTransition;
};
