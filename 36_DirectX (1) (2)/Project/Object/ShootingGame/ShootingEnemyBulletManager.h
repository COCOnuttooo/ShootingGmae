#pragma once
#include "ShootingEnemyBullet.h"

class ShootingEnemyBulletManager
{
    
public:
    ShootingEnemyBulletManager();
    ~ShootingEnemyBulletManager();
    
    void Update();
    void Render();
    
    // Enemy가 이 함수를 호출해서 총알 발사
    // useRandomTexture: true = random texture (enemies), false = original texture only (boss)
    void FireBullet(Vector2 position, Vector2 direction = Vector2(0, -1), float speedMultiplier = 1.0f, float bulletScale = 1.0f, bool useRandomTexture = true);
    
    // 플레이어와의 충돌 체크 - returns true if player was hit
    bool CheckCollision(class MainCharacter* player);

    // Clear all active bullets
    void ClearAllBullets();
private:
    vector<ShootingEnemyBullet*> bullets;
    const int BULLET_POOL_SIZE = 100;
};
