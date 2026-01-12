#include "Framework.h"
#include "ShootingBoss.h"

ShootingBoss::ShootingBoss()
{
    translation = Vector2(GAME_CENTER_X, WIN_HEIGHT + 200.0f);

    // Scale up 2.5x from normal enemy (0.9 * 2.5 = 2.25)
    scale.x = 4.25f;
    scale.y = 4.25f;

    // Larger collider for bigger sprite (18.0f * 2.5 = 45.0f)
    collider = new ColliderCircle(22.5f);
    collider->SetParent(this);

    // Initialize state
    HP = 50.0f;
    maxHP = 50.0f;
    currentPhase = BossPhase::PHASE_1;
    moveSpeed = 60.0f;
    phaseSpeedMultiplier = 1.0f;

    // Attack timing
    shootTimer = 0.0f;
    shootInterval = 1.5f;
    patternTimer = 0.0f;
    patternDuration = 5.0f;
    currentAttackPattern = BossAttackPattern::SPIRAL_DUAL;

    // Pattern state
    spiralAngle1 = 0.0f;
    spiralAngle2 = PIE;
    burstCount = 0;
    burstTimer = 0.0f;
    laserStreamCount = 0;

    // Entry animation
    entryTimer = 0.0f;
    entryDuration = 2.0f;
    hasEnteredScreen = false;

    // Phase transition
    transitionTimer = 0.0f;
    transitionDuration = 1.0f;
    isInTransition = false;

    moveTime = 0.0f;
    bulletManager = nullptr;

    // Get rasterizer states
    Device* deviceInstance = Device::GetInstance();
    rsState_ScissorEnabled = deviceInstance->GetScissorEnabledRSState();
    rsState_Default = deviceInstance->GetDefaultRSState();

    AddAction();
    SetAction(IDLE);
    curAction = actions[state];
    curAction->Play();

    isActive = false;
}

ShootingBoss::~ShootingBoss()
{
    delete collider;
}

bool ShootingBoss::Spawn(int waveNumber)
{
    if (isActive) return false;

    waveMultiplier = waveNumber;

    // HP scales with stage - designed for 30+ second boss fights
    // Stage 1 = 150 HP, Stage 2 = 200 HP, etc.
    int bossLevel = waveNumber / 15;
    maxHP = 150.0f + (bossLevel - 1) * 50.0f;
    HP = maxHP;

    // Reset phase
    currentPhase = BossPhase::PHASE_1;
    phaseSpeedMultiplier = 1.0f;
    shootInterval = 1.5f;

    // Position: start above screen, enter from top
    translation = Vector2(GAME_CENTER_X, WIN_HEIGHT + 200.0f);
    entryPosition = translation;
    targetPosition = Vector2(GAME_CENTER_X, WIN_HEIGHT * 0.75f);

    // Reset timers
    entryTimer = 0.0f;
    hasEnteredScreen = false;
    shootTimer = 0.0f;
    patternTimer = 0.0f;
    moveTime = 0.0f;
    spiralAngle1 = 0.0f;
    spiralAngle2 = PIE;
    burstCount = 0;
    burstTimer = 0.0f;
    laserStreamCount = 0;
    isInTransition = false;

    SetAction(ENTERING);
    isActive = true;

    return true;
}

void ShootingBoss::Despawn()
{
    isActive = false;
    translation = Vector2(WIN_WIDTH * 2, WIN_HEIGHT * 2);
}

void ShootingBoss::Update()
{
    if (!isActive) return;

    // Handle entry animation
    if (!hasEnteredScreen)
    {
        EnterScreen();
    }
    else if (isInTransition)
    {
        // Phase transition animation
        transitionTimer += Time::Delta();
        if (transitionTimer >= transitionDuration)
        {
            isInTransition = false;
            SetAction(IDLE);
        }
    }
    else if (state != DEAD)
    {
        // Normal boss behavior
        Move();
        FireBullets();
        UpdatePhase();
    }

    collider->Update();
    Character::Update();
}

void ShootingBoss::Render()
{
    if (!isActive) return;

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

void ShootingBoss::AddAction()
{
    // Use shared frames from cache to reduce memory (reuses enemy frames)
    const vector<Frame*>& idleFrames = EnemyAnimationCache::GetIdleFrames();
    const vector<Frame*>& hitFrames = EnemyAnimationCache::GetHitFrames();
    const vector<Frame*>& deadFrames = EnemyAnimationCache::GetDeadFrames();

    // Create animations using shared frames (ownsFrames = false)
    actions.emplace(IDLE, new Animation(idleFrames, 0.1f, false));

    actions.emplace(HIT, new Animation(hitFrames, 0.03f, false));
    actions[HIT]->SetAll(false);
    actions[HIT]->SetEndEvent([this] { SetAction(IDLE); });

    actions.emplace(DEAD, new Animation(deadFrames, 0.08f, false));
    actions[DEAD]->SetAll(false);
    actions[DEAD]->SetEndEvent([this] { Despawn(); });

    // ENTERING animation (reuses idle frames)
    actions.emplace(ENTERING, new Animation(idleFrames, 0.08f, false));

    // PHASE_TRANSITION animation (reuses hit frames for flashing effect)
    actions.emplace(PHASE_TRANSITION, new Animation(hitFrames, 0.05f, false));
}

void ShootingBoss::EnterScreen()
{
    entryTimer += Time::Delta();
    float t = entryTimer / entryDuration;

    if (t >= 1.0f)
    {
        t = 1.0f;
        hasEnteredScreen = true;
        SetAction(IDLE);
        SelectAttackPattern();
    }

    // Smooth easing for entry (ease out quad)
    float easedT = 1.0f - (1.0f - t) * (1.0f - t);
    translation.x = entryPosition.x + (targetPosition.x - entryPosition.x) * easedT;
    translation.y = entryPosition.y + (targetPosition.y - entryPosition.y) * easedT;
}

void ShootingBoss::UpdatePhase()
{
    float hpPercent = GetHPPercent();
    BossPhase newPhase = currentPhase;

    if (hpPercent > 0.66f)
        newPhase = BossPhase::PHASE_1;
    else if (hpPercent > 0.33f)
        newPhase = BossPhase::PHASE_2;
    else
        newPhase = BossPhase::PHASE_3;

    if (newPhase != currentPhase)
    {
        OnPhaseTransition(newPhase);
    }
}

void ShootingBoss::OnPhaseTransition(BossPhase newPhase)
{
    currentPhase = newPhase;
    isInTransition = true;
    transitionTimer = 0.0f;
    transitionDuration = 1.0f;

    SetAction(PHASE_TRANSITION);

    // Adjust difficulty per phase
    switch (newPhase)
    {
    case BossPhase::PHASE_2:
        phaseSpeedMultiplier = 1.4f;
        shootInterval = 1.0f;
        break;
    case BossPhase::PHASE_3:
        phaseSpeedMultiplier = 1.8f;
        shootInterval = 0.6f;
        break;
    default:
        phaseSpeedMultiplier = 1.0f;
        shootInterval = 1.5f;
        break;
    }

    // Select new attack pattern
    SelectAttackPattern();
}

void ShootingBoss::Move()
{
    moveTime += Time::Delta();

    switch (currentPhase)
    {
    case BossPhase::PHASE_1:
        MovePhase1();
        break;
    case BossPhase::PHASE_2:
        MovePhase2();
        break;
    case BossPhase::PHASE_3:
        MovePhase3();
        break;
    }
}

void ShootingBoss::MovePhase1()
{
    // Simple side-to-side movement
    const float margin = 80.0f;
    const float amplitude = (GAME_AREA_WIDTH - margin * 2) / 2.0f * 0.6f;

    translation.x = GAME_CENTER_X + sin(moveTime * 0.5f) * amplitude;
}

void ShootingBoss::MovePhase2()
{
    // Figure-8 pattern
    const float centerY = WIN_HEIGHT * 0.7f;

    float t = moveTime * 0.8f * phaseSpeedMultiplier;
    translation.x = GAME_CENTER_X + sin(t) * 100.0f;
    translation.y = centerY + sin(t * 2.0f) * 50.0f;
}

void ShootingBoss::MovePhase3()
{
    // Erratic, aggressive movement
    const float centerY = WIN_HEIGHT * 0.65f;

    float t = moveTime * phaseSpeedMultiplier;
    translation.x = GAME_CENTER_X + sin(t * 1.2f) * 120.0f + sin(t * 2.7f) * 40.0f;
    translation.y = centerY + sin(t * 0.9f) * 60.0f + cos(t * 1.8f) * 30.0f;
}

void ShootingBoss::FireBullets()
{
    if (!bulletManager) return;

    shootTimer += Time::Delta();
    patternTimer += Time::Delta();

    // Switch patterns periodically
    if (patternTimer >= patternDuration)
    {
        patternTimer = 0.0f;
        SelectAttackPattern();
    }

    // Execute current pattern
    switch (currentAttackPattern)
    {
    case BossAttackPattern::SPIRAL_DUAL:
        FireSpiralDual();
        break;
    case BossAttackPattern::RADIAL_16:
        FireRadial16();
        break;
    case BossAttackPattern::AIMED_SPREAD_7WAY:
        FireAimedSpread7Way();
        break;
    case BossAttackPattern::CROSS_LASER:
        FireCrossLaser();
        break;
    case BossAttackPattern::CIRCLE_BURST:
        FireCircleBurst();
        break;
    case BossAttackPattern::RANDOM_SPRAY:
        FireRandomSpray();
        break;
    case BossAttackPattern::HOMING_SALVO:
        FireHomingSalvo();
        break;
    case BossAttackPattern::PHASE3_COMBO:
        FirePhase3Combo();
        break;
    }
}

void ShootingBoss::SelectAttackPattern()
{
    // Available patterns depend on phase
    switch (currentPhase)
    {
    case BossPhase::PHASE_1:
        switch (rand() % 3)
        {
        case 0: currentAttackPattern = BossAttackPattern::SPIRAL_DUAL; break;
        case 1: currentAttackPattern = BossAttackPattern::AIMED_SPREAD_7WAY; break;
        case 2: currentAttackPattern = BossAttackPattern::RADIAL_16; break;
        }
        patternDuration = 6.0f;
        break;

    case BossPhase::PHASE_2:
        switch (rand() % 5)
        {
        case 0: currentAttackPattern = BossAttackPattern::SPIRAL_DUAL; break;
        case 1: currentAttackPattern = BossAttackPattern::CROSS_LASER; break;
        case 2: currentAttackPattern = BossAttackPattern::CIRCLE_BURST; break;
        case 3: currentAttackPattern = BossAttackPattern::HOMING_SALVO; break;
        case 4: currentAttackPattern = BossAttackPattern::RADIAL_16; break;
        }
        patternDuration = 4.0f;
        break;

    case BossPhase::PHASE_3:
        switch (rand() % 4)
        {
        case 0: currentAttackPattern = BossAttackPattern::PHASE3_COMBO; break;
        case 1: currentAttackPattern = BossAttackPattern::RANDOM_SPRAY; break;
        case 2: currentAttackPattern = BossAttackPattern::CIRCLE_BURST; break;
        case 3: currentAttackPattern = BossAttackPattern::CROSS_LASER; break;
        }
        patternDuration = 3.0f;
        break;
    }

    // Reset pattern-specific counters
    burstCount = 0;
    laserStreamCount = 0;
}

void ShootingBoss::FireSpiralDual()
{
    // Slower interval, fewer but bigger bullets
    float interval = 0.2f / phaseSpeedMultiplier;
    if (shootTimer >= interval)
    {
        shootTimer = 0.0f;

        spiralAngle1 += 0.3f;
        spiralAngle2 -= 0.3f;

        Vector2 dir1(cos(spiralAngle1), sin(spiralAngle1));
        Vector2 dir2(cos(spiralAngle2), sin(spiralAngle2));

        // Boss bullets are 2.5x bigger
        bulletManager->FireBullet(translation, dir1, 1.0f, 2.5f, false);
        bulletManager->FireBullet(translation, dir2, 1.0f, 2.5f, false);
    }
}

void ShootingBoss::FireRadial16()
{
    // Reduced from 16 to 8 bullets, bigger size
    float interval = 1.8f / phaseSpeedMultiplier;
    if (shootTimer >= interval)
    {
        shootTimer = 0.0f;

        for (int i = 0; i < 8; i++)
        {
            float angle = (2.0f * PIE / 8.0f) * i;
            Vector2 dir(cos(angle), sin(angle));
            bulletManager->FireBullet(translation, dir, 0.9f, 2.5f, false);
        }
    }
}

void ShootingBoss::FireAimedSpread7Way()
{
    // Reduced from 7 to 5 bullets, slower, bigger
    float interval = 1.0f / phaseSpeedMultiplier;
    if (shootTimer >= interval)
    {
        shootTimer = 0.0f;

        Vector2 toPlayer = playerPosition - translation;
        float length = sqrt(toPlayer.x * toPlayer.x + toPlayer.y * toPlayer.y);
        Vector2 baseDir = (length > 0.0f) ? Vector2(toPlayer.x / length, toPlayer.y / length) : Vector2(0, -1);

        if (baseDir.y > -0.1f) baseDir = Vector2(0, -1);

        float baseAngle = atan2(baseDir.y, baseDir.x);
        float spreadAngle = 0.2f;

        for (int i = -2; i <= 2; i++)
        {
            float angle = baseAngle + i * spreadAngle;
            Vector2 dir(cos(angle), sin(angle));
            bulletManager->FireBullet(translation, dir, 1.1f, 2.5f, false);
        }
    }
}

void ShootingBoss::FireCrossLaser()
{
    // Slower interval, bigger bullets
    float interval = 0.15f / phaseSpeedMultiplier;
    if (shootTimer >= interval)
    {
        shootTimer = 0.0f;
        laserStreamCount++;

        // Four cardinal directions with big bullets
        bulletManager->FireBullet(translation, Vector2(0, -1), 1.3f, 2.5f, false);
        bulletManager->FireBullet(translation, Vector2(0, 1), 1.3f, 2.5f, false);
        bulletManager->FireBullet(translation, Vector2(-1, 0), 1.3f, 2.5f, false);
        bulletManager->FireBullet(translation, Vector2(1, 0), 1.3f, 2.5f, false);

        // Every 8th shot, add diagonals (less frequent)
        if (laserStreamCount % 8 == 0)
        {
            bulletManager->FireBullet(translation, Vector2(-0.707f, -0.707f), 1.3f, 2.5f, false);
            bulletManager->FireBullet(translation, Vector2(0.707f, -0.707f), 1.3f, 2.5f, false);
        }
    }
}

void ShootingBoss::FireCircleBurst()
{
    // Reduced from 12 to 6 bullets, bigger
    float interval = 0.5f / phaseSpeedMultiplier;
    burstTimer += Time::Delta();

    if (shootTimer >= interval)
    {
        shootTimer = 0.0f;
        burstCount++;

        float angleOffset = burstCount * 0.3f;
        for (int i = 0; i < 6; i++)
        {
            float angle = angleOffset + (2.0f * PIE / 6.0f) * i;
            Vector2 dir(cos(angle), sin(angle));
            bulletManager->FireBullet(translation, dir, 0.7f + burstCount * 0.1f, 2.5f, false);
        }
    }
}

void ShootingBoss::FireRandomSpray()
{
    // Slower spray, bigger bullets
    float interval = 0.12f / phaseSpeedMultiplier;
    if (shootTimer >= interval)
    {
        shootTimer = 0.0f;

        float randomAngle = ((float)(rand() % 1000) / 1000.0f - 0.5f) * PIE;
        Vector2 dir(sin(randomAngle), -cos(randomAngle) * 0.8f - 0.2f);
        float length = sqrt(dir.x * dir.x + dir.y * dir.y);
        if (length > 0.0f)
        {
            dir.x /= length;
            dir.y /= length;
        }

        bulletManager->FireBullet(translation, dir, 1.2f, 2.5f, false);
    }
}

void ShootingBoss::FireHomingSalvo()
{
    // Reduced from 3 to 2 bullets, bigger, slower interval
    float interval = 0.4f / phaseSpeedMultiplier;
    if (shootTimer >= interval)
    {
        shootTimer = 0.0f;

        Vector2 toPlayer = playerPosition - translation;
        float length = sqrt(toPlayer.x * toPlayer.x + toPlayer.y * toPlayer.y);
        Vector2 dir = (length > 0.0f) ? Vector2(toPlayer.x / length, toPlayer.y / length) : Vector2(0, -1);

        if (dir.y > 0) dir.y = -0.3f;
        length = sqrt(dir.x * dir.x + dir.y * dir.y);
        if (length > 0.0f)
        {
            dir.x /= length;
            dir.y /= length;
        }

        bulletManager->FireBullet(translation + Vector2(-25, 0), dir, 1.0f, 2.5f, false);
        bulletManager->FireBullet(translation + Vector2(25, 0), dir, 1.0f, 2.5f, false);
    }
}

void ShootingBoss::FirePhase3Combo()
{
    // Slower combo, bigger bullets
    float interval = 0.2f;
    if (shootTimer >= interval)
    {
        shootTimer = 0.0f;

        int subPattern = (int)(patternTimer * 2.0f) % 3;
        switch (subPattern)
        {
        case 0:
            spiralAngle1 += 0.35f;
            bulletManager->FireBullet(translation,
                Vector2(cos(spiralAngle1), sin(spiralAngle1)), 1.1f, 2.5f, false);
            break;
        case 1:
            {
                Vector2 toPlayer = playerPosition - translation;
                float length = sqrt(toPlayer.x * toPlayer.x + toPlayer.y * toPlayer.y);
                Vector2 dir = (length > 0.0f) ? Vector2(toPlayer.x / length, toPlayer.y / length) : Vector2(0, -1);
                if (dir.y > 0) dir.y = -0.2f;
                length = sqrt(dir.x * dir.x + dir.y * dir.y);
                if (length > 0.0f) { dir.x /= length; dir.y /= length; }
                bulletManager->FireBullet(translation, dir, 1.3f, 2.5f, false);
            }
            break;
        case 2:
            // Reduced from 3 to 2 bullets
            bulletManager->FireBullet(translation, Vector2(0, -1), 1.2f, 2.5f, false);
            {
                Vector2 left(-0.4f, -1.0f);
                float len = sqrt(left.x * left.x + left.y * left.y);
                left.x /= len; left.y /= len;
                bulletManager->FireBullet(translation, left, 1.2f, 2.5f, false);
            }
            break;
        }
    }
}

void ShootingBoss::GetHit(float damage)
{
    if (state == DEAD || !isActive) return;

    HP -= damage;

    if (HP <= 0)
    {
        HP = 0;
        SetAction(DEAD);

        // Big score bonus for boss kill (10x normal)
        for (int i = 0; i < 10; i++)
            DIFFICULTY->AddKill();
    }
    else
    {
        SetAction(HIT);
    }
}

void ShootingBoss::Kill()
{
    HP = 0;
    SetAction(DEAD);
}
