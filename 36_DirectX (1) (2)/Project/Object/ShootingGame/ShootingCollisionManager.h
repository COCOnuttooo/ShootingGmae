#pragma once

// Forward declaration
class ShootingBoss;

class ShootingCollisionManager
{
public:
    ShootingCollisionManager();
    ~ShootingCollisionManager();
    void SetEnemies(vector<ShootingEnemy*> inEnemies) { Enemies = inEnemies; }
    void SetBullets(vector<ShootingBullet*> inBullets) { Bullets = inBullets; }
    void SetMainCharacter(class MainCharacter* inMainCharacter) { Player = inMainCharacter; }
    void SetEnemyBulletManager(class ShootingEnemyBulletManager* inManager) { EnemyBulletManager = inManager; }
    void SetLeftUI(class ShootingLeftUI* inLeftUI) { LeftUI = inLeftUI; }
    void SetBoss(ShootingBoss* inBoss) { Boss = inBoss; }
    void Update();
private:
    vector<ShootingBullet*> Bullets;
    vector<ShootingEnemy*> Enemies;
    class MainCharacter* Player = nullptr;
    class ShootingEnemyBulletManager* EnemyBulletManager = nullptr;
    class ShootingLeftUI* LeftUI = nullptr;
    ShootingBoss* Boss = nullptr;
};
