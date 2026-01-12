#pragma once

class DifficultyManager : public Singleton<DifficultyManager>
{
    friend class Singleton;
private:
    DifficultyManager();
    ~DifficultyManager();

public:
    void Update();
    void Reset();

    float GetSurvivalTime() const { return survivalTime; }

    // Score system
    void AddKill();
    int GetKillCount() const { return killCount; }
    void ResetKillCount() { killCount = 0; }
    int GetScore() const;
    void ResetScore();

    // Combo system
    int GetComboCount() const { return comboCount; }
    int GetMaxCombo() const { return maxCombo; }
    void ResetCombo();

    // Core difficulty multiplier (0.0 to ~3.5)
    float GetDifficultyMultiplier() const;

    // === Spawn Pattern Scaling ===
    float GetFormationSpawnDelayMultiplier() const;  // 1.0 to 0.2 (5x faster spawns)
    int GetBonusFormationSize() const;               // 0 to 8 extra enemies
    int GetMinSpawnPatternIndex() const;             // Forces complex patterns

    // === Fire Pattern Scaling ===
    float GetFireRateMultiplier() const;             // 1.0 to 0.25 (4x faster)
    int GetMaxBulletPatternIndex() const;            // Unlocks patterns over time
    float GetBulletSpeedMultiplier() const;          // 1.0 to 2.5
    int GetBonusSpreadBullets() const;               // 0 to 5 extra bullets
    float GetEnemySpeedMultiplier() const;           // 1.0 to 1.8

private:
    float survivalTime;
    bool isActive;
    int killCount;
    int comboCount;
    int maxCombo;

    // Tuning constants - 15 minute scaling
    static constexpr float DIFFICULTY_SCALE_TIME = 450.0f;  // ~7.5 min to reach ~63% max
    static constexpr float MAX_DIFFICULTY = 3.5f;           // Higher max for extreme late-game
    static constexpr float PATTERN_UNLOCK_INTERVAL = 45.0f; // Slower pattern unlock
    static constexpr float SPEED_SCALE_START = 90.0f;       // Speed scaling starts later
};
