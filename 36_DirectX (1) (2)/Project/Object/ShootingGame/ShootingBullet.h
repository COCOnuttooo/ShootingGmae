#pragma once
#include "ShootingEnemy.h"

class ShootingBullet : public Character
{
    enum State
    {
        IDLE,
        SHOOTING,
        SPLASH
    };
public:
    ShootingBullet();
    ~ShootingBullet();
    void Update();
    void Render();
    void Fire(Vector2 StartPosition, Vector2 FireDirection = Vector2(0, 1));
    void Move();
    void HitEnemy();
    bool GetIsActive() const { return isActive; }
    bool GetIsSplashing() const { return isSplashing; }
    Vector2 GetLocation() { return translation; }
    ColliderCircle* GetCollider() { return collider; }
public:
    virtual void AddAction() override;
    void CheckCollision(ShootingEnemy* other);
private:
    bool isActive = false;
    // 1945-style: fast player bullets
    float moveSpeed = 600.0f;
    void Deactivate();
    ColliderCircle* collider;
    bool isSplashing = false;
};

