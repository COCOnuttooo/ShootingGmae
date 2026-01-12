#pragma once
class ShootingEnemy;
class MainCharacter;
class ShootingEnemyBullet : public Character
{
public:
    ShootingEnemyBullet();
    ~ShootingEnemyBullet();
private:
    enum ActionType
    {
        IDLE,
        SHOOTING,
        SHOOTING2,
        SPLASH
    };
    
    ColliderCircle* collider;
    bool isSplashing = false;
    // 1945-style: slower enemy bullets so player can dodge
    float moveSpeed = 200.0f;
    float currentSpeedMultiplier = 1.0f;
    void AddAction();
    void Move();
    void HitPlayer();
public:
    void Deactivate();
    
    
    void Update();
    void Render();
    void Fire(Vector2 StartPosition, Vector2 FireDirection, float speedMultiplier = 1.0f, float bulletScale = 1.0f, bool useRandomTexture = true);
    bool CheckCollision(class MainCharacter* player); // 플레이어와 충돌 체크 - returns true if hit
    
    ColliderCircle* GetCollider() { return collider; }
    bool GetIsActive() { return isActive; }
    bool IsSplashing() { return isSplashing; }
private:
    Vector2 fireDirection = Vector2(0, -1); // 발사 방향

    
    ID3D11RasterizerState* rsState_ScissorEnabled;
    ID3D11RasterizerState* rsState_Default;
};
