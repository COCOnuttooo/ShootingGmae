#include "Framework.h"
#include "ShootingLeftUI.h"

ShootingLeftUI::ShootingLeftUI()
{
    // Layout constants for left panel
    float panelCenterX = UI_SECTION_WIDTH * 0.5f;
    float panelPadding = UI_SECTION_WIDTH * 0.05f;
    float usableWidth = UI_SECTION_WIDTH - 2.0f * panelPadding;

    // Background panel - covers entire left UI area
    BackgroundPanel = new Object(L"BackSky.png");
    Vector2 bgTexSize = BackgroundPanel->GetTextureSize();
    BackgroundPanel->scale.x = UI_SECTION_WIDTH / bgTexSize.x;
    BackgroundPanel->scale.y = WIN_HEIGHT / bgTexSize.y;
    BackgroundPanel->translation.x = panelCenterX;
    BackgroundPanel->translation.y = WIN_HEIGHT * 0.5f;

    // Character face - stretched to fill upper portion of panel
    CharacterFace = new Object(L"GirlStanding.png");
    Vector2 faceTexSize = CharacterFace->GetTextureSize();

    // Stretch to fill the usable width and upper portion of panel
    float faceTargetWidth = usableWidth;
    float faceTargetHeight = WIN_HEIGHT * 0.75f;

    CharacterFace->scale.x = faceTargetWidth / faceTexSize.x;
    CharacterFace->scale.y = faceTargetHeight / faceTexSize.y;
    CharacterFace->translation.x = panelCenterX;
    CharacterFace->translation.y = WIN_HEIGHT * 0.55f;

    // Speech bubble - stretched to fill lower portion of panel
    SpeachBubble = new Object(L"SpeachBubble.png");
    Vector2 bubbleTexSize = SpeachBubble->GetTextureSize();

    // Stretch bubble to fill the usable width and lower portion
    float bubbleTargetWidth = usableWidth;
    float bubbleTargetHeight = WIN_HEIGHT * 0.35f;

    SpeachBubble->scale.x = bubbleTargetWidth / bubbleTexSize.x;
    SpeachBubble->scale.y = bubbleTargetHeight / bubbleTexSize.y;
    SpeachBubble->translation.x = panelCenterX;
    SpeachBubble->translation.y = WIN_HEIGHT * 0.18f;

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
    FONT->Add("dialogue", L"Arial", Vector3(0, 0, 0), 24.0f,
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
    textPos.x = bubblePos.x;a
    textPos.y = WIN_HEIGHT - bubblePos.y - bubbleHeight * 0.1f;

    // Text area with good margins for readability
    Vector2 textSize;
    textSize.x = bubbleWidth * 0.75f;
    textSize.y = bubbleHeight * 0.65f;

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
