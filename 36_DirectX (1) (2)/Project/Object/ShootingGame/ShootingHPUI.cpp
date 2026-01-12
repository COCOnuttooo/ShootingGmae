#include "Framework.h"
#include "ShootingHPUI.h"

ShootingHPUI::ShootingHPUI()
{
    // HeartVector.jpg is a 4x2 grid of hearts
    // Top-left (0,0 to 0.25, 0.5): Filled solid heart
    // Top-right (0.75, 0 to 1, 0.5): Thick outlined empty heart
    Vector2 filledUVStart(0.0f, 0.0f);
    Vector2 filledUVEnd(0.25f, 0.5f);

    Vector2 emptyUVStart(0.75f, 0.0f);
    Vector2 emptyUVEnd(1.0f, 0.5f);

    // Layout constants for right panel
    float rightPanelWidth = UI_SECTION_WIDTH;
    float rightPanelStartX = GAME_RIGHT;
    float rightPanelCenterX = WIN_WIDTH - UI_SECTION_WIDTH * 0.5f;

    // Position hearts below the spawn counter text (which is at top)
    float topY = WIN_HEIGHT * 0.88f;

    // Add padding for cleaner layout
    float padding = rightPanelWidth * 0.08f;
    float usableWidth = rightPanelWidth - 2.0f * padding;

    // Calculate heart size to fill the panel evenly
    float slotWidth = usableWidth / MAX_HP;
    heartSize = slotWidth * 0.8f;  // 80% of slot for cleaner gaps

    for (int i = 0; i < MAX_HP; i++)
    {
        // Calculate X position: center of each slot
        float slotCenterX = rightPanelStartX + padding + slotWidth * 0.5f + i * slotWidth;

        // Create filled heart with uniform scale (square aspect for hearts)
        filledHearts[i] = new Object(L"HeartVector.jpg", filledUVStart, filledUVEnd);
        Vector2 filledTexSize = filledHearts[i]->GetTextureSize();
        float filledScale = heartSize / max(filledTexSize.x, filledTexSize.y);
        filledHearts[i]->scale.x = filledScale;
        filledHearts[i]->scale.y = filledScale;
        filledHearts[i]->translation.x = slotCenterX;
        filledHearts[i]->translation.y = topY;

        // Create empty heart with uniform scale
        emptyHearts[i] = new Object(L"HeartVector.jpg", emptyUVStart, emptyUVEnd);
        Vector2 emptyTexSize = emptyHearts[i]->GetTextureSize();
        float emptyScale = heartSize / max(emptyTexSize.x, emptyTexSize.y);
        emptyHearts[i]->scale.x = emptyScale;
        emptyHearts[i]->scale.y = emptyScale;
        emptyHearts[i]->translation.x = slotCenterX;
        emptyHearts[i]->translation.y = topY;
    }
}

ShootingHPUI::~ShootingHPUI()
{
    for (int i = 0; i < MAX_HP; i++)
    {
        delete filledHearts[i];
        delete emptyHearts[i];
    }
}

void ShootingHPUI::Update()
{
    for (int i = 0; i < MAX_HP; i++)
    {
        filledHearts[i]->Update();
        emptyHearts[i]->Update();
    }
}

void ShootingHPUI::Render()
{
    int currentHP = 0;
    if (mainCharacter)
        currentHP = mainCharacter->GetHP();

    for (int i = 0; i < MAX_HP; i++)
    {
        if (i < currentHP)
        {
            filledHearts[i]->Render();
        }
        else
        {
            emptyHearts[i]->Render();
        }
    }
}
