#pragma once

// Forward declarations
class ShootingBoss;

// 1945-style spawn pattern types
enum class SpawnPatternType
{
    HORIZONTAL_LINE,    // Straight line across screen
    V_FORMATION,        // Classic V shape
    INVERTED_V,         // Inverted V shape
    DIAMOND,            // Diamond formation
    DIAGONAL_LEFT,      // Diagonal from top-left
    DIAGONAL_RIGHT,     // Diagonal from top-right
    WAVE_SINE,          // Sine wave movement
    SWOOP_LEFT,         // Swoop in from left, curve down
    SWOOP_RIGHT,        // Swoop in from right, curve down
    CIRCLE_FORMATION,   // Circular group
    DOUBLE_LINE,        // Two horizontal lines
    ZIGZAG_CHAIN,       // Zigzag snake pattern
    COUNT
};

// 1945-style bullet pattern types
enum class BulletPatternType
{
    SINGLE_DOWN,        // Single shot downward
    AIMED_SINGLE,       // Single shot aimed at player
    SPREAD_3WAY,        // 3-way spread
    SPREAD_5WAY,        // 5-way spread
    BURST_3,            // 3 rapid shots
    RADIAL_8,           // 8-way radial burst
    SPIRAL,             // Spiral pattern
    DOUBLE_SHOT,        // Two parallel shots
    COUNT
};

class ShootingEnemyManager
{
public:
    ShootingEnemyManager();
    ~ShootingEnemyManager();
    void Update();
    void Render();
    void SpawnEnemy();
    void KillAllEnemies();

    void Initialize();
    vector<ShootingEnemy*> GetEnemies() {return Enemies;};
    ShootingEnemyBulletManager* GetBulletManager() { return BulletManager; }

    // Stage system
    int GetCurrentStage() const { return currentStage; }
    int GetTotalEnemiesSpawned() const { return totalEnemiesSpawned; }
    int GetTotalEnemiesForBoss() const { return totalEnemiesForBoss; }
    bool IsStageComplete() const { return stageComplete; }
    bool IsBossFight() const { return bossPhase && boss && boss->GetIsActive(); }
    void SetPlayerPosition(Vector2 pos) { playerPosition = pos; }
    // Boss system
    bool IsBossWave() const { return bossPhase; }
    bool IsBossFightActive() const;
    ShootingBoss* GetBoss() { return boss; }
    void OnBossDefeated();

private:
    void SpawnFormation(SpawnPatternType pattern, int count, BulletPatternType bulletPattern, float spawnYOffset);
    void StartBossPhase();
    void InitializeStage(int stage);
    bool CanSpawnNewGroup();  // Check if there's enough vertical space for new spawn group

    vector<ShootingEnemy*> Enemies;
    int EnemiesPoolingCount = 60;  // Larger pool to ensure 100 enemies can spawn
    float SpawnTimer = 0.0f;
    ShootingEnemyBulletManager* BulletManager = nullptr;

    // Stage system
    int currentStage = 1;
    bool stageComplete = false;
    bool bossPhase = false;

    // Continuous spawning system (100 enemies before boss)
    int totalEnemiesForBoss = 100;
    int totalEnemiesSpawned = 0;
    float spawnDelay = 2.0f;           // Time between spawn groups
    float spawnTimer = 0.0f;

    // Spawn group tracking (to prevent overlap)
    float lastSpawnGroupY = 0.0f;      // Y position of last spawn group
    float minGroupSpacing = 150.0f;    // Minimum vertical spacing between groups

    Vector2 playerPosition;

    // Boss system
    ShootingBoss* boss = nullptr;
    bool bossSpawned = false;
    bool bossDefeated = false;
    void SpawnBoss();
};
