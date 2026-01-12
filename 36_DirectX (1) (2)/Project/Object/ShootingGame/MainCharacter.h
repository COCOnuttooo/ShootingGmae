#pragma once
#include "Object/ShootingGame/ShootingBullet.h"

class MainCharacter : public Character
{
    enum State
    {
        IDLE,
        MOVERIGHTMIDDLE,
        MOVELEFTMIDDLE,
        MOVERIGHT,
        MOVELEFT,
    };
public:
    MainCharacter();
    ~MainCharacter();
    void Update();
    virtual void AddAction() override;
    bool isMovingMiddleDone = false;
    Vector2 GetLocation() {return translation;}
    void Render();
    vector<ShootingBullet*> GetBullets() {return bullets;}
    bool GetIsActive() {return isActive;}
    ColliderCircle* GetCollider() {return collider;}
    void GetHit();
    int GetHP() { return hp; }
    int GetMaxHP() { return maxHP; }
    bool IsInvincible() { return invincibilityTimer > 0.0f; }
private:
    void SetMoveMiddleDone();
    void MoveCharacter();
    void FireBullet();
    vector<ShootingBullet*> bullets;
    float FireTimer = 0.0f;
    float FireRate = 0.2f;  // 1945-style rapid fire
    ColliderCircle* collider;
    int hp = 5;
    int maxHP = 5;
    float invincibilityTimer = 0.0f;
    float invincibilityDuration = 1.5f;
    float blinkTimer = 0.0f;
    float blinkRate = 0.1f;
    bool isVisible = true;
    vector<Object*> ShieldImages;
};
