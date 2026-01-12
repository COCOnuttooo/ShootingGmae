#include "Framework.h"
#include "ShootingEnemy.h"
#include "ShootingEnemyManager.h"  // For enum definitions

ShootingEnemy::ShootingEnemy()
{
    translation = GAME_CENTER;
    translation.y = WIN_HEIGHT/4*3;
    SetAction(IDLE);
    AddAction();

    curAction = actions[state];
    curAction->Play();

    moveSpeed = 20.0f;
    scale.x = 1.8f;
    scale.y = 1.8f;
    collider = new ColliderCircle(18.0f);
    collider->SetParent(this);

    moveTime = 0.0f;
    patternParam1 = 0.0f;
    patternParam2 = 0.0f;
    patternParam3 = 0.0f;
    patternParam4 = 0.0f;

    Device* deviceInstance = Device::GetInstance();

    rsState_ScissorEnabled = deviceInstance->GetScissorEnabledRSState();
    rsState_Default = deviceInstance->GetDefaultRSState();
    moveSpeed = 120.f;
    Dead();
}

ShootingEnemy::~ShootingEnemy()
{
}

void ShootingEnemy::Update()
{
    Move();

    const float margin = 100.0f;

    if (translation.y < GAME_BOTTOM - margin ||
        translation.y > GAME_TOP + margin ||
        translation.x < GAME_LEFT - margin ||
        translation.x > GAME_RIGHT + margin)
    {
        Dead();
        return;
    }

    FireBullet();
    collider->Update();
    Character::Update();
}

void ShootingEnemy::Render()
{
    static const D3D11_RECT scissorRect = {
        static_cast<LONG>(GAME_LEFT),
        0,
        static_cast<LONG>(GAME_RIGHT),
        static_cast<LONG>(WIN_HEIGHT)
    };

    DC->RSSetState(rsState_ScissorEnabled);
    DC->RSSetScissorRects(1, &scissorRect);
    Character::Render();
    DC->RSSetState(rsState_Default);
}

void ShootingEnemy::AddAction()
{
    // Use shared frames from cache to reduce memory (30x reduction in Frame allocations)
    const vector<Frame*>& idleFrames = EnemyAnimationCache::GetIdleFrames();
    const vector<Frame*>& hitFrames = EnemyAnimationCache::GetHitFrames();
    const vector<Frame*>& deadFrames = EnemyAnimationCache::GetDeadFrames();

    // Create animations using shared frames (ownsFrames = false)
    actions.emplace(IDLE, new Animation(idleFrames, 0.1f, false));

    actions.emplace(HIT, new Animation(hitFrames, 0.05f, false));
    actions[HIT]->SetAll(false);
    actions[HIT]->SetEndEvent([this]{this->FinishHitAnimation();});

    actions.emplace(DEAD, new Animation(deadFrames, 0.05f, false));
    actions[DEAD]->SetAll(false);
    actions[DEAD]->SetEndEvent([this]{this->Dead();});
}

void ShootingEnemy::Move()
{
    const float enemyHalfWidth = 25.0f;
    const float deltaTime = Time::Delta();
    const float effectiveSpeed = moveSpeed * cachedEnemySpeedMultiplier;

    moveTime += deltaTime;

    switch (MovingPatternIndex)
    {
    case 0: // Straight down
        translation.y -= effectiveSpeed * deltaTime;
        break;

    case 1: // Sine wave
    {
        translation.y -= effectiveSpeed * deltaTime;
        float nextX = translation.x + patternParam1 * sin(patternParam2 * moveTime) * deltaTime;
        translation.x = max(GAME_LEFT + enemyHalfWidth, min(GAME_RIGHT - enemyHalfWidth, nextX));
        break;
    }

    case 2: // Diagonal dive - with boundary clamping
    {
        float nextX = translation.x + patternParam1 * (effectiveSpeed * 0.5f) * deltaTime;
        // Clamp X to stay inside boundaries
        translation.x = max(GAME_LEFT + enemyHalfWidth, min(GAME_RIGHT - enemyHalfWidth, nextX));
        translation.y -= effectiveSpeed * deltaTime * 0.3f;
        break;
    }

    case 3: // Zigzag
    {
        translation.y -= effectiveSpeed * deltaTime;
        float nextX = translation.x + patternParam1 * effectiveSpeed * deltaTime * 0.1f;

        if (nextX <= GAME_LEFT + enemyHalfWidth)
        {
            nextX = GAME_LEFT + enemyHalfWidth;
            patternParam1 = abs(patternParam1);
        }
        else if (nextX >= GAME_RIGHT - enemyHalfWidth)
        {
            nextX = GAME_RIGHT - enemyHalfWidth;
            patternParam1 = -abs(patternParam1);
        }

        translation.x = nextX;
        break;
    }

    case 4: // Circling
    {
        float currentAngle = initialAngle + patternParam2 * moveTime;
        float nextX = centerPoint.x + patternParam1 * cos(currentAngle);
        float nextY = centerPoint.y + patternParam1 * sin(currentAngle) - (effectiveSpeed * 0.5f) * moveTime;

        translation.x = max(GAME_LEFT + enemyHalfWidth, min(GAME_RIGHT - enemyHalfWidth, nextX));
        translation.y = nextY;
        break;
    }

    case 5: // Swoop from left - curve in and down
    {
        swoopPhase += deltaTime * 1.5f * cachedEnemySpeedMultiplier;

        if (swoopPhase < PIE / 2.0f)
        {
            float t = swoopPhase / (PIE / 2.0f);
            float curveX = entryPoint.x + (targetPoint.x - entryPoint.x) * sin(t * PIE / 2.0f);
            float curveY = entryPoint.y - 100.0f * t * cachedEnemySpeedMultiplier;
            // Clamp X during curve phase too
            translation.x = max(GAME_LEFT + enemyHalfWidth, min(GAME_RIGHT - enemyHalfWidth, curveX));
            translation.y = curveY;
        }
        else
        {
            translation.y -= effectiveSpeed * deltaTime;
            translation.x += sin(moveTime * 2.0f) * 20.0f * deltaTime;
            translation.x = max(GAME_LEFT + enemyHalfWidth, min(GAME_RIGHT - enemyHalfWidth, translation.x));
        }
        break;
    }

    case 6: // Swoop from right - mirror of case 5
    {
        swoopPhase += deltaTime * 1.5f * cachedEnemySpeedMultiplier;

        if (swoopPhase < PIE / 2.0f)
        {
            float t = swoopPhase / (PIE / 2.0f);
            float curveX = entryPoint.x + (targetPoint.x - entryPoint.x) * sin(t * PIE / 2.0f);
            float curveY = entryPoint.y - 100.0f * t * cachedEnemySpeedMultiplier;
            // Clamp X during curve phase too
            translation.x = max(GAME_LEFT + enemyHalfWidth, min(GAME_RIGHT - enemyHalfWidth, curveX));
            translation.y = curveY;
        }
        else
        {
            translation.y -= effectiveSpeed * deltaTime;
            translation.x += sin(moveTime * 2.0f) * 20.0f * deltaTime;
            translation.x = max(GAME_LEFT + enemyHalfWidth, min(GAME_RIGHT - enemyHalfWidth, translation.x));
        }
        break;
    }
    }
}

void ShootingEnemy::FireBullet()
{
    if (bulletManager == nullptr)
        return;

    shootTimer += Time::Delta();
    burstTimer += Time::Delta();

    // Use bullet pattern index for firing behavior
    switch (BulletPatternIndex)
    {
    case 0: // SINGLE_DOWN
        FireSingleDown();
        break;

    case 1: // AIMED_SINGLE
        FireAimedSingle();
        break;

    case 2: // SPREAD_3WAY
        FireSpread3Way();
        break;

    case 3: // SPREAD_5WAY
        FireSpread5Way();
        break;

    case 4: // BURST_3
        FireBurst3();
        break;

    case 5: // RADIAL_8
        FireRadial8();
        break;

    case 6: // SPIRAL
        FireSpiral();
        break;

    case 7: // DOUBLE_SHOT
        FireDoubleShot();
        break;

    default:
        FireSingleDown();
        break;
    }
}

void ShootingEnemy::FireSingleDown()
{
    float adjustedInterval = shootInterval * cachedFireRateMultiplier;
    if (shootTimer >= adjustedInterval)
    {
        shootTimer = 0.0f;
        bulletManager->FireBullet(translation, Vector2(0, -1), cachedBulletSpeedMultiplier);
    }
}

void ShootingEnemy::FireAimedSingle()
{
    float adjustedInterval = shootInterval * 1.2f * cachedFireRateMultiplier;
    if (shootTimer >= adjustedInterval)
    {
        shootTimer = 0.0f;
        Vector2 direction = (playerPosition - translation).GetNormal();
        // Clamp aim to not shoot backward
        if (direction.y > -0.2f)
            direction = Vector2(direction.x * 0.5f, -1.0f).GetNormal();
        bulletManager->FireBullet(translation, direction, cachedBulletSpeedMultiplier);
    }
}

void ShootingEnemy::FireSpread3Way()
{
    float adjustedInterval = shootInterval * 1.5f * cachedFireRateMultiplier;
    if (shootTimer >= adjustedInterval)
    {
        shootTimer = 0.0f;
        bulletManager->FireBullet(translation, Vector2(0, -1), cachedBulletSpeedMultiplier);
        bulletManager->FireBullet(translation, Vector2(-0.2f, -1).GetNormal(), cachedBulletSpeedMultiplier);
        bulletManager->FireBullet(translation, Vector2(0.2f, -1).GetNormal(), cachedBulletSpeedMultiplier);

        // Bonus spread bullets based on difficulty
        if (cachedBonusSpreadBullets >= 1)
        {
            bulletManager->FireBullet(translation, Vector2(-0.35f, -1).GetNormal(), cachedBulletSpeedMultiplier);
            bulletManager->FireBullet(translation, Vector2(0.35f, -1).GetNormal(), cachedBulletSpeedMultiplier);
        }
    }
}

void ShootingEnemy::FireSpread5Way()
{
    float adjustedInterval = shootInterval * 2.0f * cachedFireRateMultiplier;
    if (shootTimer >= adjustedInterval)
    {
        shootTimer = 0.0f;
        bulletManager->FireBullet(translation, Vector2(0, -1), cachedBulletSpeedMultiplier);
        bulletManager->FireBullet(translation, Vector2(-0.15f, -1).GetNormal(), cachedBulletSpeedMultiplier);
        bulletManager->FireBullet(translation, Vector2(0.15f, -1).GetNormal(), cachedBulletSpeedMultiplier);
        bulletManager->FireBullet(translation, Vector2(-0.3f, -1).GetNormal(), cachedBulletSpeedMultiplier);
        bulletManager->FireBullet(translation, Vector2(0.3f, -1).GetNormal(), cachedBulletSpeedMultiplier);

        // Bonus spread bullets based on difficulty
        if (cachedBonusSpreadBullets >= 1)
        {
            bulletManager->FireBullet(translation, Vector2(-0.45f, -1).GetNormal(), cachedBulletSpeedMultiplier);
            bulletManager->FireBullet(translation, Vector2(0.45f, -1).GetNormal(), cachedBulletSpeedMultiplier);
        }
        if (cachedBonusSpreadBullets >= 2)
        {
            bulletManager->FireBullet(translation, Vector2(-0.6f, -1).GetNormal(), cachedBulletSpeedMultiplier);
            bulletManager->FireBullet(translation, Vector2(0.6f, -1).GetNormal(), cachedBulletSpeedMultiplier);
        }
    }
}

void ShootingEnemy::FireBurst3()
{
    // Fire 3 rapid shots with short delay between each
    float adjustedInterval = shootInterval * 1.8f * cachedFireRateMultiplier;
    if (shootTimer >= adjustedInterval)
    {
        float burstDelay = 0.1f * cachedFireRateMultiplier;
        if (burstCount < 3 && burstTimer >= burstDelay)
        {
            burstTimer = 0.0f;
            bulletManager->FireBullet(translation, Vector2(0, -1), cachedBulletSpeedMultiplier);
            burstCount++;
        }

        if (burstCount >= 3)
        {
            shootTimer = 0.0f;
            burstCount = 0;
        }
    }
}

void ShootingEnemy::FireRadial8()
{
    float adjustedInterval = shootInterval * 2.5f * cachedFireRateMultiplier;
    if (shootTimer >= adjustedInterval)
    {
        shootTimer = 0.0f;
        // Fire in 8 directions
        for (int i = 0; i < 8; i++)
        {
            float angle = (2.0f * PIE / 8.0f) * i;
            Vector2 dir(cos(angle), sin(angle));
            bulletManager->FireBullet(translation, dir, cachedBulletSpeedMultiplier);
        }
    }
}

void ShootingEnemy::FireSpiral()
{
    float adjustedInterval = 0.15f * cachedFireRateMultiplier;
    if (shootTimer >= adjustedInterval)
    {
        shootTimer = 0.0f;
        spiralAngle += 0.3f;  // Rotate bullet direction

        Vector2 dir(cos(spiralAngle), sin(spiralAngle));
        bulletManager->FireBullet(translation, dir, cachedBulletSpeedMultiplier);
    }
}

void ShootingEnemy::FireDoubleShot()
{
    float adjustedInterval = shootInterval * cachedFireRateMultiplier;
    if (shootTimer >= adjustedInterval)
    {
        shootTimer = 0.0f;
        // Two parallel bullets
        Vector2 leftPos = translation + Vector2(-10.0f, 0);
        Vector2 rightPos = translation + Vector2(10.0f, 0);
        bulletManager->FireBullet(leftPos, Vector2(0, -1), cachedBulletSpeedMultiplier);
        bulletManager->FireBullet(rightPos, Vector2(0, -1), cachedBulletSpeedMultiplier);
    }
}

bool ShootingEnemy::Spawn()
{
    if (isActive)
        return false;
    translation = GAME_CENTER;
    translation.y = WIN_HEIGHT/4*3;
    SetAction(IDLE);
    HP = 1.f;
    isActive= true;
    return true;
}

bool ShootingEnemy::Spawn(Vector2 SpawnTranslation, int MovingPattern, float param1, float param2, Vector2 center,
    float angle)
{
    return SpawnWithPattern(SpawnTranslation, MovingPattern, 0, param1, param2, center, angle);
}

bool ShootingEnemy::SpawnWithPattern(Vector2 SpawnTranslation, int MovingPattern, int BulletPattern,
    float param1, float param2, Vector2 center, float angle)
{
    if (isActive) return false;

    // Validate and clamp spawn X position to game boundaries
    const float enemyHalfWidth = 30.0f;
    float clampedX = SpawnTranslation.x;
    clampedX = max(GAME_LEFT + enemyHalfWidth, min(GAME_RIGHT - enemyHalfWidth, clampedX));

    translation.x = clampedX;
    translation.y = SpawnTranslation.y;
    entryPoint = Vector2(clampedX, SpawnTranslation.y);  // Store entry position for swoop patterns

    SetAction(IDLE);
    HP = 1.f;
    isActive = true;
    MovingPatternIndex = MovingPattern;
    BulletPatternIndex = BulletPattern;
    patternParam1 = param1;
    patternParam2 = param2;
    centerPoint = center;
    targetPoint = center;  // Use center as target for swoop patterns
    initialAngle = angle;
    moveTime = 0.0f;
    swoopPhase = 0.0f;
    hasReachedTarget = false;

    shootTimer = 0.0f;
    hasShotOnce = false;
    lastZigZagDirection = (param1 > 0) ? 1.0f : -1.0f;
    burstCount = 0;
    burstTimer = 0.0f;
    spiralAngle = 0.0f;

    // Cache difficulty multipliers at spawn time
    cachedFireRateMultiplier = DIFFICULTY->GetFireRateMultiplier();
    cachedBulletSpeedMultiplier = DIFFICULTY->GetBulletSpeedMultiplier();
    cachedBonusSpreadBullets = DIFFICULTY->GetBonusSpreadBullets();
    cachedEnemySpeedMultiplier = DIFFICULTY->GetEnemySpeedMultiplier();

    // Reset counted flag - will be counted when entering screen
    hasBeenCounted = false;

    return true;
}

void ShootingEnemy::GetHit()
{
    HP -= 1;
    if (HP <= 0)
    {
        SetAction(DEAD);
        DIFFICULTY->AddKill();  // Track kill for score
    }
    else
        SetAction(HIT);
}

void ShootingEnemy::FinishHitAnimation()
{
    SetAction(IDLE);
}

void ShootingEnemy::Dead()
{
    translation.x = WIN_WIDTH;
    translation.y = WIN_HEIGHT;
    isActive = false;
}

void ShootingEnemy::Kill()
{
    SetAction(DEAD);
}
