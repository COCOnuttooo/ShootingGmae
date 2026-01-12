#include "Framework.h"
#include "ShootingBullet.h"

ShootingBullet::ShootingBullet()
{
     translation = WIN_CENTER;
     AddAction();
     SetAction(SHOOTING);
//     curAction = actions[SPLASH];
//     curAction->Play();
//     moveSpeed = 200.0f;
    // Player bullet scale - small visible bullet (~12px wide)
    scale.x = 0.055f;
    scale.y = 0.055f;
    // Small bullet hitbox - 5px radius for fair collision
    collider = new ColliderCircle(5.0f);
    collider->SetParent(this);
    
}

ShootingBullet::~ShootingBullet()
{
    delete collider;
}

void ShootingBullet::Update()
{
    Move();
    collider->Update();
    Character::Update();
}

void ShootingBullet::Render()
{
    //collider->Render();
    Character::Render();
}

void ShootingBullet::Fire(Vector2 StartPosition, Vector2 FireDirection)
{
    if (isActive)
        return;
    SetAction(SHOOTING);
    translation = StartPosition;
    isSplashing = false;
    isActive = true;
    
}

void ShootingBullet::Move()
{
    if (isSplashing)
        return;

    translation.y += moveSpeed * Time::Delta();
    if (translation.y > WIN_HEIGHT)
    {
        Deactivate();
    }
}

void ShootingBullet::HitEnemy()
{
    SetAction(SPLASH);
    isSplashing= true;
}

void ShootingBullet::AddAction()
{
    // Use shared frames from cache to reduce memory (200x reduction in Frame allocations)
    const vector<Frame*>& splashFrames = BulletAnimationCache::GetSplashFrames();
    const vector<Frame*>& shootingFrames = BulletAnimationCache::GetShootingFrames();

    // Create animations using shared frames (ownsFrames = false)
    actions.emplace(SPLASH, new Animation(splashFrames, 0.03f, false));
    actions[SPLASH]->SetAll(false);
    actions[SPLASH]->SetEndEvent([this] { this->Deactivate(); });

    actions.emplace(SHOOTING, new Animation(shootingFrames, 0.03f, false));
}

void ShootingBullet::CheckCollision(ShootingEnemy* other)
{
    if (!isActive || isSplashing || !other->GetIsActive() || other->IsDying())
    {
        return;
    }
    if (other->GetCollider()->Collision(this->collider))
    {
        HitEnemy();
        other->GetHit();
    }

}

void ShootingBullet::Deactivate()
{
    translation.x = 0;
    translation.y = 0;
    isSplashing = false;
    isActive = false;
}
