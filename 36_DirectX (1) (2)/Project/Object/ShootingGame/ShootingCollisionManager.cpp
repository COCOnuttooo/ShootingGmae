#include "Framework.h"
#include "ShootingCollisionManager.h"
#include "ShootingLeftUI.h"

ShootingCollisionManager::ShootingCollisionManager()
{
}

ShootingCollisionManager::~ShootingCollisionManager()
{
}

void ShootingCollisionManager::Update()
{
    // Player bullets vs Enemies
    for (auto bullet : Bullets)
    {
        if (!bullet->GetIsActive() || bullet->GetIsSplashing())
            continue;

        // Check against regular enemies
        for (auto enemy : Enemies)
        {
            if (!enemy->GetIsActive() || enemy->IsDying())
                continue;

            bullet->CheckCollision(enemy);

            if (!bullet->GetIsActive() || bullet->GetIsSplashing())
                break;
        }

        // Check against boss (if active)
        if (Boss && Boss->GetIsActive())
        {
            if (!bullet->GetIsActive() || bullet->GetIsSplashing())
                continue;

            // Collision check for boss
            if (bullet->GetCollider()->Collision(Boss->GetCollider()))
            {
                Boss->GetHit(1.0f);
                bullet->HitEnemy();
            }
        }
    }

    // Enemy bullets vs Player
    if (Player && EnemyBulletManager)
    {
        if (EnemyBulletManager->CheckCollision(Player))
        {
            // Reset combo when player gets hit
            DIFFICULTY->ResetCombo();

            if (LeftUI)
                LeftUI->OnHit();
        }
    }
}
