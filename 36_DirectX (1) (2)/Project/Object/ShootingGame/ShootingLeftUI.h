#pragma once

class ShootingLeftUI
{
public:
    enum DialogueState
    {
        DIALOGUE_IDLE,
        DIALOGUE_HIT
    };

    ShootingLeftUI();
    ~ShootingLeftUI();

    void Update();
    void Render();
    void PostRender();

    void OnHit();

private:
    void SetRandomIdleDialogue();
    void SetRandomHitDialogue();

    Object* BackgroundPanel;
    Object* SpeachBubble;
    Object* CharacterFace;

    DialogueState currentState = DIALOGUE_IDLE;
    wstring currentDialogue;

    vector<wstring> idleDialogues;
    vector<wstring> hitDialogues;

    float dialogueTimer = 0.0f;
    float idleDialogueInterval = 4.0f;
    float hitDialogueDuration = 2.0f;
};
