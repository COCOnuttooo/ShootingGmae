#include "Framework.h"
#include "ShootingEnemyBulletManager.h"

ShootingEnemyBulletManager::ShootingEnemyBulletManager()
{
    bullets.reserve(BULLET_POOL_SIZE);
    for (int i = 0; i < BULLET_POOL_SIZE; i++)
    {
        bullets.push_back(new ShootingEnemyBullet());
    }
}

ShootingEnemyBulletManager::~ShootingEnemyBulletManager()
{
    for (auto bullet : bullets)
    {
        delete bullet;
    }
}

void ShootingEnemyBulletManager::Update()
{
    for (auto bullet : bullets)
    {
        if (bullet->GetIsActive())
            bullet->Update();
    }
}

void ShootingEnemyBulletManager::Render()
{
    for (auto bullet : bullets)
    {
        if (bullet->GetIsActive())
            bullet->Render();
    }
}

void ShootingEnemyBulletManager::FireBullet(Vector2 position, Vector2 direction, float speedMultiplier, float bulletScale, bool useRandomTexture)
{
    // 비활성화된 총알 찾기
    for (auto bullet : bullets)
    {
        if (!bullet->GetIsActive())
        {
            bullet->Fire(position, direction, speedMultiplier, bulletScale, useRandomTexture);
            return; // 하나만 발사하고 리턴
        }
    }

    // 모든 총알이 활성화되어 있으면 발사 불가 (로그 출력 가능)
    // cout << "No available bullets in pool!" << endl;
}

bool ShootingEnemyBulletManager::CheckCollision(MainCharacter* player)
{
    bool wasHit = false;
    for (auto bullet : bullets)
    {
        if (bullet->GetIsActive() && !bullet->IsSplashing())
        {
            if (bullet->CheckCollision(player))
                wasHit = true;
        }
    }
    return wasHit;
}

void ShootingEnemyBulletManager::ClearAllBullets()
{
    for (auto bullet : bullets)
    {
        if (bullet->GetIsActive())
        {
            bullet->Deactivate();
        }
    }
}