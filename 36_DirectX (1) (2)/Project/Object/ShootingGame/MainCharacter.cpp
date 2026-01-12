#include "Framework.h"
#include "MainCharacter.h"

#include <ios>

MainCharacter::MainCharacter()
{
    // Start in center of game area (not window center)
    translation = GAME_CENTER;
    SetAction(IDLE);
    AddAction();
    curAction = actions[state];
    curAction->Play();
    moveSpeed = 280.0f;  // 1945-style faster movement
    // Scale for ~40px wide ship in 512px playable area (about 8% of play width)
    scale.x = 3.0f;
    scale.y = 3.0f;

    for (int i = 0; i < 100; i++)  // More bullets for rapid fire
        bullets.push_back(new ShootingBullet());
    // Small hitbox like 1945 (center dot style) - about 6px radius
    collider = new ColliderCircle(6.0f);
    collider->SetParent(this);
    wstring ShieldImagePath = L"EShield.png";
    for (int i = 0; i < 5; i++)
    {
        Object* Shield = new Object(ShieldImagePath,Vector2(0.2 * i,0),Vector2(0.2*(i+1),1));
        Shield->SetParent(this);
        Shield->scale = {0.1f,0.5f};
        ShieldImages.push_back(Shield);
    }
    
}

MainCharacter::~MainCharacter()
{
    for (auto bullet : bullets)
        delete bullet;
    // for (auto ShieldImage : ShieldImages)
    // {
    //     delete ShieldImage;
    // }

}

void MainCharacter::Update()
{
    MoveCharacter();
    if (KEY_PRESS(32))
    {
        FireBullet();
    }
    for (auto bullet : bullets)
    {
        if (bullet->GetIsActive())
            bullet->Update();
    }
    if (FireTimer > 0.0f)
        FireTimer -= Time::Delta();
    if (invincibilityTimer > 0.0f)
    {
        invincibilityTimer -= Time::Delta();
        blinkTimer += Time::Delta();
        if (blinkTimer >= blinkRate)
        {
            blinkTimer = 0.0f;
            isVisible = !isVisible;
            
        }
    }
    else
    {
        isVisible = true;
    }
    if (hp >= 1)
        ShieldImages[hp-1]->Update();
    Character::Update();
    collider->Update();
}

void MainCharacter::AddAction()
{
    vector<Frame*> frames;
    Vector2 FrameSize = Vector2(16.f, 24.f);
    //vector2 FrameSize = vector2(size.x, size.y);
    //////////////////////////////////////////////////////////////////////////

    wstring str = L"ship.png";
    for (UINT i = 0; i < 2; i++)
    {

            
            frames.push_back(new Frame(str,FrameSize.x* 2,FrameSize.y* i,FrameSize.x,FrameSize.y));   
        
    }
    // 01 11 00 10
    // 03 13 04 14

    actions.emplace(IDLE, new Animation(frames,0.1));
    frames.clear();
    frames.push_back(new Frame(str,FrameSize.x* 1,FrameSize.y* 0,FrameSize.x,FrameSize.y));
    frames.push_back(new Frame(str,FrameSize.x* 1,FrameSize.y* 1,FrameSize.x,FrameSize.y));
    actions.emplace(MOVERIGHTMIDDLE, new Animation(frames,0.05));
    frames.clear();
    frames.push_back(new Frame(str,FrameSize.x* 0,FrameSize.y* 0,FrameSize.x,FrameSize.y));
    frames.push_back(new Frame(str,FrameSize.x* 0,FrameSize.y* 1,FrameSize.x,FrameSize.y));
    actions.emplace(MOVERIGHT, new Animation(frames,0.1));
    frames.clear();
    // for (UINT i = 0; i < 1; i++)
    // {
    //
    //     for (int j = 1; j >=0 ; j--)
    //             frames.push_back(new Frame(str,FrameSize.x* j,FrameSize.y* i,FrameSize.x,FrameSize.y));
    //     
    //     
    // }
    // for (UINT i = 0; i < 1; i++)
    // {
    //
    //     for (UINT j = 3; j < 5; j++)
    //         frames.push_back(new Frame(str,FrameSize.x* j,FrameSize.y* i,FrameSize.x,FrameSize.y));   
    //     
    // }
    frames.push_back(new Frame(str,FrameSize.x* 3,FrameSize.y* 0,FrameSize.x,FrameSize.y));
    frames.push_back(new Frame(str,FrameSize.x* 3,FrameSize.y* 1,FrameSize.x,FrameSize.y));
    actions.emplace(MOVELEFTMIDDLE, new Animation(frames,0.05));
    frames.clear();
    frames.push_back(new Frame(str,FrameSize.x* 4,FrameSize.y* 0,FrameSize.x,FrameSize.y));
    frames.push_back(new Frame(str,FrameSize.x* 4,FrameSize.y* 1,FrameSize.x,FrameSize.y));
    actions.emplace(MOVELEFT, new Animation(frames,0.1));
    frames.clear();
    actions[MOVELEFT]->SetAll(true);
    actions[MOVERIGHT]->SetAll(true);
    actions[MOVELEFTMIDDLE]->SetAll(false);
    actions[MOVERIGHTMIDDLE]->SetAll(false);
    frames.clear();
    //SkillAnimation1->SetEndEvent([this](){this->SkillEndEvent();});
    actions[MOVELEFTMIDDLE]->SetEndEvent([this](){this->SetMoveMiddleDone();});
    actions[MOVERIGHTMIDDLE]->SetEndEvent([this](){this->SetMoveMiddleDone();});

}

void MainCharacter::Render()
{
    for (auto bullet : bullets)
    {
        if (bullet->GetIsActive())
            bullet->Render();
    }
    if (isVisible)
    {
        Character::Render();
        if (hp >= 1)
            ShieldImages[hp-1]->Render();
    }
    
}

void MainCharacter::GetHit()
{
    if (invincibilityTimer > 0.0f)
        return;

    hp -= 1;
    invincibilityTimer = invincibilityDuration;

    if (hp <= 0)
    {
        hp = 0;
        isActive = false;
    }
}

void MainCharacter::SetMoveMiddleDone()
{
    isMovingMiddleDone = true;
}

void MainCharacter::MoveCharacter()
{
    Vector2 MoveDir;
    if (KEY_PRESS('D'))
    {
        if (!isMovingMiddleDone)
        {
            SetAction(MOVELEFTMIDDLE);

        }
        else
        {
            SetAction(MOVELEFT);
        }
        if (rotation.z < -PIE / 18.0f)
        {
            rotation.z = -PIE / 18.0f;
        }
        else
        {
            rotation.z -=  10* Time::Delta();       
            
        }
        //translation.x += moveSpeed * Time::Delta();
        MoveDir.x = 1;
    }
    if (KEY_PRESS('A'))
    {
        if (!isMovingMiddleDone)
        {
            SetAction(MOVERIGHTMIDDLE);
            
        }
        else
        {
            SetAction(MOVERIGHT);
        }
        if (rotation.z > PIE / 18.0f)
        {
            rotation.z = PIE / 18.0f;
        }
        else
        {
            rotation.z +=  10* Time::Delta();       
            
        }
        //translation.x -= moveSpeed * Time::Delta();
        MoveDir.x = -1;

    }
    if (KEY_PRESS('W'))
    {
        MoveDir.y = 1;
        //translation.y += moveSpeed * Time::Delta();
    }
    if (KEY_PRESS('S'))
    {
        //translation.y -= moveSpeed * Time::Delta();
        MoveDir.y = -1;

    }
    if (!KEY_PRESS('D') && !KEY_PRESS('A') && !KEY_PRESS('W') && !KEY_PRESS('S'))
    {
        isMovingMiddleDone = false;
        SetAction(IDLE);
        rotation.z = 0.0f;
    }
    translation += MoveDir.GetNormal() * moveSpeed * Time::Delta();

    // Clamp to game area boundaries (1:2:1 ratio middle section)
    float halfWidth = curAction->Size().x * scale.x * 0.5f;
    float halfHeight = curAction->Size().y * scale.y * 0.5f;

    if (translation.x > GAME_RIGHT - halfWidth)
    {
        translation.x = GAME_RIGHT - halfWidth;
    }
    if (translation.x < GAME_LEFT + halfWidth)
    {
        translation.x = GAME_LEFT + halfWidth;
    }
    if (translation.y > GAME_TOP - halfHeight)
    {
        translation.y = GAME_TOP - halfHeight;
    }
    if (translation.y < GAME_BOTTOM + halfHeight)
    {
        translation.y = GAME_BOTTOM + halfHeight;
    }
        

}

void MainCharacter::FireBullet()
{
    if (FireTimer > 0 )
    {
        return;
    }
    for (auto bullet : bullets)
    {
        if (!bullet->GetIsActive())
        {
            bullet->Fire(translation);
            FireTimer = FireRate;
            SoundManager::GetInstance()->Play("Fire");
            break;
        }
    }

}
