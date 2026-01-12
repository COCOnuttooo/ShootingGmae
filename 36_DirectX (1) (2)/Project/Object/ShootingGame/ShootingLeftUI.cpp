#include "Framework.h"
#include "ShootingLeftUI.h"

ShootingLeftUI::ShootingLeftUI()
{
    // Background panel - covers entire left UI area
    BackgroundPanel = new Object(L"BackSky.png");
    Vector2 bgTexSize = BackgroundPanel->GetTextureSize();
    BackgroundPanel->scale.x = UI_SECTION_WIDTH / bgTexSize.x;
    BackgroundPanel->scale.y = WIN_HEIGHT / bgTexSize.y;
    BackgroundPanel->translation.x = UI_LEFT_CENTER_X;
    BackgroundPanel->translation.y = UI_POS_50_PERCENT;

    // Character face - stretched to fill upper portion of panel
    CharacterFace = new Object(L"GirlStanding.png");
    Vector2 faceTexSize = CharacterFace->GetTextureSize();
    CharacterFace->scale.x = UI_PANEL_USABLE_WIDTH / faceTexSize.x;
    CharacterFace->scale.y = UI_POS_75_PERCENT / faceTexSize.y;
    CharacterFace->translation.x = UI_LEFT_CENTER_X;
    CharacterFace->translation.y = UI_POS_55_PERCENT;

    // Speech bubble - stretched to fill lower portion of panel
    SpeachBubble = new Object(L"SpeachBubble.png");
    Vector2 bubbleTexSize = SpeachBubble->GetTextureSize();
    SpeachBubble->scale.x = UI_PANEL_USABLE_WIDTH / bubbleTexSize.x;
    SpeachBubble->scale.y = (WIN_HEIGHT * UI_SCALE_35_PERCENT) / bubbleTexSize.y;
    SpeachBubble->translation.x = UI_LEFT_CENTER_X;
    SpeachBubble->translation.y = UI_POS_18_PERCENT;

    idleDialogues.push_back(L"It's quiet...");
    idleDialogues.push_back(L"Stay focused!");
    idleDialogues.push_back(L"Where are\nthe enemies?");
    idleDialogues.push_back(L"I'm ready\nfor anything!");
    idleDialogues.push_back(L"Let's go!");
    idleDialogues.push_back(L"...");

    hitDialogues.push_back(L"Ouch!");
    hitDialogues.push_back(L"That hurt!");
    hitDialogues.push_back(L"Ugh...!");
    hitDialogues.push_back(L"No...!");
    hitDialogues.push_back(L"Argh!");

    // Larger font for better readability
    FONT->Add("dialogue", L"Arial", Vector3(0, 0, 0), FONT_SIZE_DIALOGUE,
        DWRITE_PARAGRAPH_ALIGNMENT_CENTER,
        DWRITE_TEXT_ALIGNMENT_CENTER);

    SetRandomIdleDialogue();
}

ShootingLeftUI::~ShootingLeftUI()
{
    delete BackgroundPanel;
    delete SpeachBubble;
    delete CharacterFace;
}

void ShootingLeftUI::Update()
{
    BackgroundPanel->Update();
    CharacterFace->Update();
    SpeachBubble->Update();

    dialogueTimer += Time::Delta();

    if (currentState == DIALOGUE_HIT)
    {
        if (dialogueTimer >= hitDialogueDuration)
        {
            currentState = DIALOGUE_IDLE;
            dialogueTimer = 0.0f;
            SetRandomIdleDialogue();
        }
    }
    else
    {
        if (dialogueTimer >= idleDialogueInterval)
        {
            dialogueTimer = 0.0f;
            SetRandomIdleDialogue();
        }
    }
}

void ShootingLeftUI::Render()
{
    BackgroundPanel->Render();
    CharacterFace->Render();
    SpeachBubble->Render();
}

void ShootingLeftUI::PostRender()
{
    Vector2 bubblePos = SpeachBubble->translation;
    Vector2 bubbleTexSize = SpeachBubble->GetTextureSize();
    float bubbleWidth = bubbleTexSize.x * SpeachBubble->scale.x;
    float bubbleHeight = bubbleTexSize.y * SpeachBubble->scale.y;

    // Convert from game coords (bottom-left origin) to Direct2D coords (top-left origin)
    Vector2 textPos;
    textPos.x = bubblePos.x;
    textPos.y = WIN_HEIGHT - bubblePos.y - bubbleHeight * 0.1f;

    // Text area with good margins for readability
    Vector2 textSize;
    textSize.x = bubbleWidth * UI_SCALE_75_PERCENT;
    textSize.y = bubbleHeight * UI_SCALE_65_PERCENT;

    FONT->RenderText(currentDialogue, "dialogue", textPos, textSize);
}

void ShootingLeftUI::OnHit()
{
    currentState = DIALOGUE_HIT;
    dialogueTimer = 0.0f;
    SetRandomHitDialogue();
}

void ShootingLeftUI::SetRandomIdleDialogue()
{
    int index = rand() % idleDialogues.size();
    currentDialogue = idleDialogues[index];
}

void ShootingLeftUI::SetRandomHitDialogue()
{
    int index = rand() % hitDialogues.size();
    currentDialogue = hitDialogues[index];
}
