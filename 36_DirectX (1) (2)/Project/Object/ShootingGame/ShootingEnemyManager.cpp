#include "Framework.h"
#include "ShootingEnemyManager.h"

ShootingEnemyManager::ShootingEnemyManager()
{
    Initialize();
}

ShootingEnemyManager::~ShootingEnemyManager()
{
    for (auto enemy : Enemies)
    {
        delete enemy;
    }
    delete BulletManager;
    delete boss;
}

void ShootingEnemyManager::Update()
{
    // Stage complete - don't update
    if (stageComplete)
        return;

    // Update difficulty manager for time-based scaling
    DIFFICULTY->Update();

    // Check for boss phase (after 100 enemies spawned AND all cleared)
    if (bossPhase)
    {
        // Spawn boss if not already spawned
        if (!bossSpawned && !bossDefeated)
        {
            SpawnBoss();
        }

        // Update boss if active
        if (boss && boss->GetIsActive())
        {
            boss->SetPlayerPosition(playerPosition);
            boss->Update();

            // Check if boss was defeated
            if (!boss->GetIsActive())
            {
                OnBossDefeated();
            }
        }

        // During boss fight, only update bullets (no normal enemy spawning)
        BulletManager->Update();
        return;
    }

    // Normal enemy update
    for (auto enemy : Enemies)
    {
        if (enemy->GetIsActive())
        {
            enemy->SetPlayerPosition(playerPosition);
            enemy->Update();
        }
    }
    BulletManager->Update();

    // Count enemies when they first enter the visible screen
    for (auto enemy : Enemies)
    {
        if (enemy->GetIsActive() && enemy->IsOnScreen() && !enemy->HasBeenCounted())
        {
            enemy->SetCounted();
            totalEnemiesSpawned++;
        }
    }

    // Track the highest (largest Y) active enemy for spawn spacing
    float highestActiveEnemyY = 0.0f;
    int activeEnemyCount = 0;
    for (auto enemy : Enemies)
    {
        if (enemy->GetIsActive())
        {
            activeEnemyCount++;
            if (enemy->GlobalPosition().y > highestActiveEnemyY)
                highestActiveEnemyY = enemy->GlobalPosition().y;
        }
    }
    lastSpawnGroupY = highestActiveEnemyY;

    // Continuous spawning until 100 enemies
    spawnTimer += Time::Delta();

    // Check if we should spawn a new group
    if (totalEnemiesSpawned < totalEnemiesForBoss && spawnTimer >= spawnDelay && CanSpawnNewGroup())
    {
        spawnTimer = 0.0f;
        SpawnEnemy();

        // Gradually decrease spawn delay as more enemies are spawned (min 1.5s)
        spawnDelay = max(1.5f, 2.5f - (totalEnemiesSpawned / 50.0f));
    }

    // Check if 100 enemies have been spawned AND all enemies are cleared
    // Boss only spawns after all spawned enemies have left the map or been killed
    if (totalEnemiesSpawned >= totalEnemiesForBoss && activeEnemyCount == 0)
    {
        StartBossPhase();
    }
}

bool ShootingEnemyManager::CanSpawnNewGroup()
{
    // Check if there's enough vertical space from the top of screen
    // to spawn a new group without overlapping existing enemies
    return lastSpawnGroupY < WIN_HEIGHT - minGroupSpacing;
}

void ShootingEnemyManager::Render()
{
    for (auto enemy : Enemies)
    {
        if (enemy->GetIsActive())
            enemy->Render();
    }

    // Render boss if active
    if (boss && boss->GetIsActive())
        boss->Render();

    BulletManager->Render();
}

void ShootingEnemyManager::SpawnEnemy()
{
    // Don't spawn if we've reached exactly 100 successful spawns
    if (totalEnemiesSpawned >= totalEnemiesForBoss)
        return;

    // Linear bullet pattern progression based on enemies spawned
    // Progress: 0-100 enemies maps to increasingly harder bullet patterns
    float progressRatio = static_cast<float>(totalEnemiesSpawned) / static_cast<float>(totalEnemiesForBoss);
    int patternCount = static_cast<int>(BulletPatternType::COUNT);

    // Linear scaling: minimum pattern level increases as game progresses
    // At 0%: minPattern=0, maxPattern=2 (simple patterns only)
    // At 25%: minPattern=0, maxPattern=3
    // At 50%: minPattern=1, maxPattern=5
    // At 75%: minPattern=2, maxPattern=6
    // At 100%: minPattern=3, maxPattern=8 (all patterns unlocked, harder minimum)
    int minPattern = static_cast<int>(progressRatio * 3.0f);  // 0 to 3
    int maxPattern = min(patternCount, 2 + static_cast<int>(progressRatio * 6.0f));  // 2 to 8

    // Ensure valid range
    minPattern = min(minPattern, patternCount - 1);
    maxPattern = max(maxPattern, minPattern + 1);

    // Random pattern within the current difficulty range
    int patternRange = maxPattern - minPattern;
    BulletPatternType bulletPattern = static_cast<BulletPatternType>(minPattern + (rand() % patternRange));

    // Formation size: 3-5 enemies per group (guaranteed minimum of 3)
    int formationSize = 3 + (rand() % 3);  // Random 3, 4, or 5

    // Make sure we don't exceed 100 total enemies
    int remainingEnemies = totalEnemiesForBoss - totalEnemiesSpawned;
    formationSize = min(formationSize, remainingEnemies);

    if (formationSize <= 0)
        return;

    // Count available (inactive) enemies in pool
    int availableEnemies = 0;
    for (auto enemy : Enemies)
    {
        if (!enemy->GetIsActive())
            availableEnemies++;
    }

    // Don't spawn unless we have enough enemies for the FULL formation
    // This ensures spawn patterns always spawn complete formations
    if (availableEnemies < formationSize)
        return;

    // Pick random spawn pattern
    int spawnPatternCount = static_cast<int>(SpawnPatternType::COUNT);
    SpawnPatternType pattern = static_cast<SpawnPatternType>(rand() % spawnPatternCount);

    // Spawn the formation (guaranteed to have enough enemies now)
    SpawnFormation(pattern, formationSize, bulletPattern, 0.0f);
}

void ShootingEnemyManager::SpawnFormation(SpawnPatternType pattern, int count, BulletPatternType bulletPattern, float spawnYOffset)
{
    const float playAreaWidth = GAME_AREA_WIDTH;
    const float spawnY = WIN_HEIGHT + 100.0f + spawnYOffset;
    const float centerX = GAME_CENTER_X;

    // Enemy half-width margin to keep enemies fully inside boundaries
    const float enemyMargin = 30.0f;
    const float minX = GAME_LEFT + enemyMargin;
    const float maxX = GAME_RIGHT - enemyMargin;

    int spawnCount = 0;
    int bulletPatternInt = static_cast<int>(bulletPattern);

    switch (pattern)
    {
    case SpawnPatternType::HORIZONTAL_LINE:
    {
        // Classic horizontal line formation - spawn inside boundaries
        float usableWidth = maxX - minX;
        float spacing = usableWidth / (count + 1.0f);
        for (auto enemy : Enemies)
        {
            if (spawnCount >= count) break;
            Vector2 pos(minX + spacing * (spawnCount + 1), spawnY);
            if (enemy->SpawnWithPattern(pos, 0, bulletPatternInt, 0.0f, 0.0f))
                spawnCount++;
        }
        break;
    }

    case SpawnPatternType::V_FORMATION:
    {
        // Classic 1945 V-formation - clamp to boundaries
        float vSpacing = 40.0f;  // Reduced spacing to fit better
        float vDepth = 40.0f;
        float maxOffset = (maxX - minX) / 2.0f - 10.0f;  // Max offset from center
        for (auto enemy : Enemies)
        {
            if (spawnCount >= count) break;
            int side = spawnCount % 2;  // Alternate left/right
            int depth = spawnCount / 2; // Row in the V
            float xOffset = (side == 0 ? -1.0f : 1.0f) * vSpacing * (depth + 1);
            // Clamp offset to stay within boundaries
            xOffset = max(-maxOffset, min(maxOffset, xOffset));
            float yOffset = -vDepth * (depth + 1);  // Negative: spread downward
            Vector2 pos(centerX + xOffset, spawnY + yOffset);
            if (enemy->SpawnWithPattern(pos, 0, bulletPatternInt, 0.0f, 0.0f))
                spawnCount++;
        }
        break;
    }

    case SpawnPatternType::INVERTED_V:
    {
        // Inverted V (arrow pointing down) - clamp to boundaries
        float vSpacing = 40.0f;
        float vDepth = 40.0f;
        float maxOffset = (maxX - minX) / 2.0f - 10.0f;
        for (auto enemy : Enemies)
        {
            if (spawnCount >= count) break;
            int side = spawnCount % 2;
            int depth = spawnCount / 2;
            float xOffset = (side == 0 ? -1.0f : 1.0f) * vSpacing * (depth + 1);
            xOffset = max(-maxOffset, min(maxOffset, xOffset));
            float yOffset = -vDepth * depth;  // Negative for inverted
            Vector2 pos(centerX + xOffset, spawnY + yOffset);
            if (enemy->SpawnWithPattern(pos, 0, bulletPatternInt, 0.0f, 0.0f))
                spawnCount++;
        }
        break;
    }

    case SpawnPatternType::DIAMOND:
    {
        // Diamond formation - clamp to boundaries
        float size = 50.0f;  // Reduced size
        float maxRadius = (maxX - minX) / 2.0f - 10.0f;
        float angles[] = {(float)(PIE / 2), (float)PIE, 0.0f, (float)(-PIE / 2)};
        for (auto enemy : Enemies)
        {
            if (spawnCount >= count) break;
            int ring = spawnCount / 4;
            int pos_in_ring = spawnCount % 4;
            float radius = min(size * (ring + 1), maxRadius);
            float angle = angles[pos_in_ring];
            float posX = centerX + radius * (float)cos(angle);
            posX = max(minX, min(maxX, posX));  // Clamp X
            Vector2 pos(posX, spawnY + radius * (float)sin(angle));
            if (enemy->SpawnWithPattern(pos, 0, bulletPatternInt, 0.0f, 0.0f))
                spawnCount++;
        }
        break;
    }

    case SpawnPatternType::DIAGONAL_LEFT:
    {
        // Enter from top-left corner INSIDE boundary, move diagonally right
        float spacing = 60.0f;
        for (auto enemy : Enemies)
        {
            if (spawnCount >= count) break;
            float posX = minX + 20.0f;  // Start inside left boundary
            Vector2 pos(posX, spawnY - spacing * spawnCount);  // Negative: spread downward
            // Pattern 2 = diagonal, param1 = direction (1 = right)
            if (enemy->SpawnWithPattern(pos, 2, bulletPatternInt, 1.0f, 0.0f))
                spawnCount++;
        }
        break;
    }

    case SpawnPatternType::DIAGONAL_RIGHT:
    {
        // Enter from top-right corner INSIDE boundary, move diagonally left
        float spacing = 60.0f;
        for (auto enemy : Enemies)
        {
            if (spawnCount >= count) break;
            float posX = maxX - 20.0f;  // Start inside right boundary
            Vector2 pos(posX, spawnY - spacing * spawnCount);  // Negative: spread downward
            // Pattern 2 = diagonal, param1 = direction (-1 = left)
            if (enemy->SpawnWithPattern(pos, 2, bulletPatternInt, -1.0f, 0.0f))
                spawnCount++;
        }
        break;
    }

    case SpawnPatternType::WAVE_SINE:
    {
        // Sine wave movement pattern - spawn inside with reduced amplitude
        float usableWidth = maxX - minX;
        float spacing = usableWidth / (count + 1.0f);
        // Reduce amplitude to prevent crossing boundaries
        float amplitude = min(30.0f + rand() % 15, (usableWidth / 2.0f) - 50.0f);
        float frequency = 2.5f + static_cast<float>(rand() % 20) / 10.0f;
        float offset = 0.0f;
        for (auto enemy : Enemies)
        {
            if (spawnCount >= count) break;
            Vector2 pos(minX + spacing * (spawnCount + 1), spawnY - offset);  // Negative: spread downward
            float enemyFreq = frequency + static_cast<float>(spawnCount) * 0.15f;
            if (enemy->SpawnWithPattern(pos, 1, bulletPatternInt, amplitude, enemyFreq))
            {
                spawnCount++;
                offset += 25.0f;
            }
        }
        break;
    }

    case SpawnPatternType::SWOOP_LEFT:
    {
        // Swoop in from left side - start INSIDE boundary
        float verticalSpacing = 60.0f;
        for (auto enemy : Enemies)
        {
            if (spawnCount >= count) break;
            Vector2 pos(minX + 30.0f, spawnY - verticalSpacing * spawnCount);  // Negative: spread downward
            // Pattern 5 = swoop left (curve pattern)
            if (enemy->SpawnWithPattern(pos, 5, bulletPatternInt, 1.0f, centerX,
                                        Vector2(centerX, WIN_HEIGHT * 0.5f), 0.0f))
                spawnCount++;
        }
        break;
    }

    case SpawnPatternType::SWOOP_RIGHT:
    {
        // Swoop in from right side - start INSIDE boundary
        float verticalSpacing = 60.0f;
        for (auto enemy : Enemies)
        {
            if (spawnCount >= count) break;
            Vector2 pos(maxX - 30.0f, spawnY - verticalSpacing * spawnCount);  // Negative: spread downward
            // Pattern 6 = swoop right (curve pattern)
            if (enemy->SpawnWithPattern(pos, 6, bulletPatternInt, -1.0f, centerX,
                                        Vector2(centerX, WIN_HEIGHT * 0.5f), 0.0f))
                spawnCount++;
        }
        break;
    }

    case SpawnPatternType::CIRCLE_FORMATION:
    {
        // Circular formation - limit radius to stay within boundaries
        float maxRadius = (maxX - minX) / 2.0f - 20.0f;
        float radius = min(50.0f + rand() % 30, maxRadius);
        Vector2 centerPoint(centerX, spawnY);
        float angularSpacing = 2.0f * (float)PIE / count;
        float circleSpeed = 1.5f + static_cast<float>(rand() % 10) / 10.0f;

        for (auto enemy : Enemies)
        {
            if (spawnCount >= count) break;
            float angle = angularSpacing * spawnCount;
            float posX = centerPoint.x + radius * (float)cos(angle);
            posX = max(minX, min(maxX, posX));  // Clamp X
            Vector2 pos(posX, centerPoint.y + radius * (float)sin(angle));
            if (enemy->SpawnWithPattern(pos, 4, bulletPatternInt, radius, circleSpeed, centerPoint, angle))
                spawnCount++;
        }
        break;
    }

    case SpawnPatternType::DOUBLE_LINE:
    {
        // Two horizontal lines - spawn inside boundaries
        float usableWidth = maxX - minX;
        int enemiesPerRow = max(1, count / 2);
        float spacing = usableWidth / (enemiesPerRow + 1.0f);
        float lineGap = 80.0f;
        for (auto enemy : Enemies)
        {
            if (spawnCount >= count) break;
            int row = spawnCount / (enemiesPerRow + 1);
            int col = spawnCount % (enemiesPerRow + 1);
            Vector2 pos(minX + spacing * (col + 1), spawnY - row * lineGap);  // Negative: spread downward
            if (enemy->SpawnWithPattern(pos, 0, bulletPatternInt, 0.0f, 0.0f))
                spawnCount++;
        }
        break;
    }

    case SpawnPatternType::ZIGZAG_CHAIN:
    {
        // Snake/chain pattern - stay inside boundaries
        bool startFromLeft = rand() % 2 == 0;
        float verticalSpacing = 70.0f;
        float zigSpeed = 35.0f + rand() % 20;

        for (auto enemy : Enemies)
        {
            if (spawnCount >= count) break;

            bool onLeft = (spawnCount % 2 == 0) ? startFromLeft : !startFromLeft;
            float posX = onLeft ? (minX + 20.0f) : (maxX - 20.0f);
            float posY = spawnY - verticalSpacing * spawnCount;  // Negative: spread downward
            float dir = onLeft ? 1.0f : -1.0f;

            Vector2 pos(posX, posY);
            if (enemy->SpawnWithPattern(pos, 3, bulletPatternInt, dir * zigSpeed, 0.0f))
                spawnCount++;
        }
        break;
    }

    default:
        // Fallback to horizontal line
        SpawnFormation(SpawnPatternType::HORIZONTAL_LINE, count, bulletPattern, spawnYOffset);
        return;
    }

    // Note: Enemies are counted when they enter the screen, not when spawned
    // This is handled in Update()
}

void ShootingEnemyManager::KillAllEnemies()
{
    for (auto enemy : Enemies)
    {
        if (enemy->GetIsActive())
        {
            enemy->Kill();
            DIFFICULTY->AddKill();
        }
    }
    // Clear all enemy bullets as well
    BulletManager->ClearAllBullets();
}

void ShootingEnemyManager::Initialize()
{
    BulletManager = new ShootingEnemyBulletManager();
    Enemies.reserve(EnemiesPoolingCount);
    for (int i = 0; i < EnemiesPoolingCount; i++)
    {
        ShootingEnemy* enemy = new ShootingEnemy();
        enemy->SetBulletManager(BulletManager);
        Enemies.push_back(enemy);
    }

    // Create boss
    boss = new ShootingBoss();
    boss->SetBulletManager(BulletManager);

    // Initialize Stage 1
    InitializeStage(1);
}

void ShootingEnemyManager::InitializeStage(int stage)
{
    currentStage = stage;
    stageComplete = false;
    bossPhase = false;
    bossSpawned = false;
    bossDefeated = false;

    // Reset spawning counters
    totalEnemiesSpawned = 0;
    spawnTimer = 0.0f;
    spawnDelay = 2.5f;  // Initial delay before first spawn
    lastSpawnGroupY = WIN_HEIGHT + 500.0f;  // Start with no enemies
}

void ShootingEnemyManager::StartBossPhase()
{
    bossPhase = true;
    bossSpawned = false;
    bossDefeated = false;

    // Clear any remaining enemy bullets before boss fight
    BulletManager->ClearAllBullets();
}

void ShootingEnemyManager::SpawnBoss()
{
    // Use stage number for boss scaling (stage 1 = wave 15 equivalent)
    if (boss->Spawn(currentStage * 15))
    {
        bossSpawned = true;
        bossDefeated = false;
    }
}

void ShootingEnemyManager::OnBossDefeated()
{
    bossDefeated = true;
    bossSpawned = false;
    bossPhase = false;

    // Clear any remaining boss bullets
    BulletManager->ClearAllBullets();

    // Stage complete!
    stageComplete = true;
}

bool ShootingEnemyManager::IsBossFightActive() const
{
    return boss && boss->GetIsActive() && boss->IsBossFight();
}
