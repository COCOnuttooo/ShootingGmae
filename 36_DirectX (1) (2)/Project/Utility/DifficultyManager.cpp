#include "Framework.h"
#include "DifficultyManager.h"

DifficultyManager::DifficultyManager()
    : survivalTime(0.0f)
    , isActive(true)
    , killCount(0)
    , comboCount(0)
    , maxCombo(0)
{
}

DifficultyManager::~DifficultyManager()
{
}

void DifficultyManager::Update()
{
    if (isActive)
    {
        survivalTime += Time::Delta();
    }
}

void DifficultyManager::Reset()
{
    survivalTime = 0.0f;
    isActive = true;
    killCount = 0;
    comboCount = 0;
    maxCombo = 0;
}

void DifficultyManager::AddKill()
{
    killCount++;
    comboCount++;
    if (comboCount > maxCombo)
        maxCombo = comboCount;
}

void DifficultyManager::ResetCombo()
{
    comboCount = 0;
}

void DifficultyManager::ResetScore()
{
    killCount = 0;
    survivalTime = 0.0f;
    comboCount = 0;
    maxCombo = 0;
}

int DifficultyManager::GetScore() const
{
    // Balanced score system:
    // - Base kill points: 50 per kill
    // - Difficulty bonus: +50% to +150% based on when kill happened
    // - Time bonus: 5 points per second (balanced with kills)

    // Kill score: 50-125 points per kill depending on difficulty
    float difficultyBonus = 1.0f + (GetDifficultyMultiplier() / MAX_DIFFICULTY) * 1.5f;
    int killScore = static_cast<int>(killCount * 50 * difficultyBonus);

    // Time bonus: 5 points per second survived
    int timeScore = static_cast<int>(survivalTime * 5);

    return killScore + timeScore;
}

float DifficultyManager::GetDifficultyMultiplier() const
{
    // Asymptotic curve: approaches MAX_DIFFICULTY over 15 minutes
    // At t=450s (7.5min): ~63% of max, At t=900s (15min): ~86% of max
    return MAX_DIFFICULTY * (1.0f - exp(-survivalTime / DIFFICULTY_SCALE_TIME));
}

float DifficultyManager::GetFormationSpawnDelayMultiplier() const
{
    // Scales from 1.0 down to 0.2 over time (5x faster spawns at max)
    float difficulty = GetDifficultyMultiplier();
    return max(0.2f, 1.0f - (difficulty / MAX_DIFFICULTY) * 0.8f);
}

int DifficultyManager::GetBonusFormationSize() const
{
    // Add 0-8 extra enemies based on time (+1 every 90 seconds, then accelerates)
    if (survivalTime < 180.0f) return static_cast<int>(survivalTime / 90.0f);  // 0-2
    if (survivalTime < 450.0f) return 2 + static_cast<int>((survivalTime - 180.0f) / 90.0f);  // 2-5
    return min(8, 5 + static_cast<int>((survivalTime - 450.0f) / 120.0f));  // 5-8
}

int DifficultyManager::GetMinSpawnPatternIndex() const
{
    // Forces more complex patterns over time
    float difficulty = GetDifficultyMultiplier();
    return min(8, static_cast<int>(difficulty * 2.5f));
}

float DifficultyManager::GetFireRateMultiplier() const
{
    // Scales from 1.0 down to 0.25 (4x faster at max difficulty)
    float difficulty = GetDifficultyMultiplier();
    return max(0.25f, 1.0f - (difficulty / MAX_DIFFICULTY) * 0.75f);
}

int DifficultyManager::GetMaxBulletPatternIndex() const
{
    // Unlock bullet patterns over time: every 45 seconds
    int unlocked = 2 + static_cast<int>(survivalTime / PATTERN_UNLOCK_INTERVAL);
    return min(8, unlocked);
}

float DifficultyManager::GetBulletSpeedMultiplier() const
{
    // Start scaling speed after 90 seconds, up to 2.5x at max
    if (survivalTime < SPEED_SCALE_START)
        return 1.0f;

    float scaledTime = survivalTime - SPEED_SCALE_START;
    float speedDifficulty = MAX_DIFFICULTY * (1.0f - exp(-scaledTime / DIFFICULTY_SCALE_TIME));
    return 1.0f + (speedDifficulty / MAX_DIFFICULTY) * 1.5f;  // 1.0 to 2.5
}

int DifficultyManager::GetBonusSpreadBullets() const
{
    // Add 0-5 extra bullets to spread patterns over 15 minutes
    if (survivalTime < 120.0f) return 0;
    if (survivalTime < 240.0f) return 1;
    if (survivalTime < 360.0f) return 2;
    if (survivalTime < 540.0f) return 3;
    if (survivalTime < 720.0f) return 4;
    return 5;  // 12+ minutes: maximum spread
}

float DifficultyManager::GetEnemySpeedMultiplier() const
{
    // Scale from 1.0 to 1.8 (80% faster at max difficulty)
    float difficulty = GetDifficultyMultiplier();
    return 1.0f + (difficulty / MAX_DIFFICULTY) * 0.8f;
}
