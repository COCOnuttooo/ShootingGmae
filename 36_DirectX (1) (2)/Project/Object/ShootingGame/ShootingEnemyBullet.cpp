#include "Framework.h"
#include "ShootingEnemyBullet.h"

ShootingEnemyBullet::ShootingEnemyBullet()
{
    translation = WIN_CENTER;
    AddAction();
    SetAction(SHOOTING);
    //     curAction = actions[SPLASH];
    //     curAction->Play();
    //     moveSpeed = 200.0f;
    // Enemy bullet scale - small visible bullet (~10px wide)
    scale.x = 0.06f;
    scale.y = 0.06f;
    // Enemy bullet hitbox - 4px radius (slightly smaller than player bullet)
    collider = new ColliderCircle(4.0f);
    collider->SetParent(this);
    
    Device* deviceInstance = Device::GetInstance();
    
    rsState_ScissorEnabled = deviceInstance->GetScissorEnabledRSState();
    rsState_Default = deviceInstance->GetDefaultRSState();
    Deactivate();
}

ShootingEnemyBullet::~ShootingEnemyBullet()
{
    delete collider;
}

void ShootingEnemyBullet::Update()
{
    if (!isActive)
        return;
    
    Move();
    collider->Update();
    Character::Update();
}

void ShootingEnemyBullet::Render()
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

void ShootingEnemyBullet::Fire(Vector2 StartPosition, Vector2 FireDirection, float speedMultiplier, float bulletScale, bool useRandomTexture)
{
    if (isActive)
        return;

    // Select bullet texture: random for enemies, original only for boss
    ActionType shootAction = SHOOTING;
    float scaleMultiplier = 1.0f;

    if (useRandomTexture)
    {
        shootAction = (rand() % 2 == 0) ? SHOOTING : SHOOTING2;
    }

    // Second bullet scale (20x bigger)
    if (shootAction == SHOOTING2)
    {
        scaleMultiplier = 20.0f;
    }

    SetAction(shootAction);
    translation = StartPosition;
    fireDirection = FireDirection.GetNormal(); // 방향 정규화 & 저장
    currentSpeedMultiplier = speedMultiplier;

    // Apply bullet scale (default 0.06f * bulletScale)
    scale.x = 0.06f * bulletScale * scaleMultiplier;
    scale.y = 0.06f * bulletScale * scaleMultiplier;
    // Scale collider radius proportionally (default 4.0f)
    collider->SetRadius(4.0f * bulletScale * scaleMultiplier);

    // Rotate bullet to match fire direction (Z-axis rotation for 2D)
    // Sprite points down (-Y), so angle 0 = down
    // atan2 gives angle from +X axis, we need to adjust for down-pointing sprite
    rotation.z = (float)atan2(fireDirection.x, -fireDirection.y);

    isSplashing = false;
    isActive = true;
}

void ShootingEnemyBullet::Move()
{
    if (isSplashing)
        return;

    translation += fireDirection * moveSpeed * currentSpeedMultiplier * Time::Delta();

    if (translation.y < -100.0f || translation.y > WIN_HEIGHT + 100.0f ||
        translation.x < GAME_LEFT - 100.0f || translation.x > GAME_RIGHT + 100.0f)
    {
        Deactivate();
    }
}

void ShootingEnemyBullet::HitPlayer()
{
    SetAction(SPLASH);
    // Reset scale and rotation for splash animation
    scale.x = 0.06f;
    scale.y = 0.06f;
    rotation.z = 0.0f;
    isSplashing = true;
}

void ShootingEnemyBullet::AddAction()
{
    // Use shared frames from cache to reduce memory (200x reduction in Frame allocations)
    const vector<Frame*>& splashFrames = BulletAnimationCache::GetSplashFrames();
    const vector<Frame*>& shootingFrames = BulletAnimationCache::GetShootingFrames();
    const vector<Frame*>& shootingFrames2 = BulletAnimationCache::GetShootingFrames2();

    // Create animations using shared frames (ownsFrames = false)
    actions.emplace(SPLASH, new Animation(splashFrames, 0.03f, false));
    actions[SPLASH]->SetAll(false);
    actions[SPLASH]->SetEndEvent([this] { this->Deactivate(); });

    actions.emplace(SHOOTING, new Animation(shootingFrames, 0.03f, false));
    actions.emplace(SHOOTING2, new Animation(shootingFrames2, 0.03f, false));
}

bool ShootingEnemyBullet::CheckCollision(MainCharacter* player)
{
    if (!isActive || isSplashing || !player->GetIsActive())
    {
        return false;
    }

    if (player->GetCollider()->Collision(this->collider))
    {
        HitPlayer();
        player->GetHit(); // 플레이어가 맞았을 때 처리
        return true;
    }
    return false;
}

void ShootingEnemyBullet::Deactivate()
{
    translation.x = 0;
    translation.y = 0;
    isSplashing = false;
    isActive = false;
}