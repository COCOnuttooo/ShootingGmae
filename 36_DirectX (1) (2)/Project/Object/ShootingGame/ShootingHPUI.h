#pragma once

class MainCharacter;

class ShootingHPUI
{
public:
    ShootingHPUI();
    ~ShootingHPUI();

    void Update();
    void Render();

    void SetMainCharacter(MainCharacter* character) { mainCharacter = character; }

private:
    static const int MAX_HP = 5;

    Object* filledHearts[MAX_HP];
    Object* emptyHearts[MAX_HP];

    MainCharacter* mainCharacter = nullptr;

    float heartSize = 40.0f;  // Will be calculated dynamically in constructor
};
