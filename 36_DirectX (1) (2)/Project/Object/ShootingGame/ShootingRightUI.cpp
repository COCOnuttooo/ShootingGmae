#include "Framework.h"
#include "ShootingRightUI.h"

ShootingRightUI::ShootingRightUI()
{
    // Layout constants for right panel
    float rightPanelCenterX = WIN_WIDTH - UI_SECTION_WIDTH * 0.5f;
    float panelPadding = UI_SECTION_WIDTH * 0.05f;
    float usableWidth = UI_SECTION_WIDTH - 2.0f * panelPadding;

    // Background panel - covers entire right UI area
    BackgroundPanel = new Object(L"BackSky.png");
    Vector2 bgTexSize = BackgroundPanel->GetTextureSize();
    BackgroundPanel->scale.x = UI_SECTION_WIDTH / bgTexSize.x;
    BackgroundPanel->scale.y = WIN_HEIGHT / bgTexSize.y;
    BackgroundPanel->translation.x = rightPanelCenterX;
    BackgroundPanel->translation.y = WIN_HEIGHT * 0.5f;

    // Interior images (Seat.png) - stretched to fill panel
    InteriorImage_Idle = new Object(L"Seat.png");
    InteriorImage_Alert = new Object(L"Seat.png");

    Vector2 interiorTexSize = InteriorImage_Idle->GetTextureSize();

    // Stretch to fill the usable width and center portion of panel
    float interiorTargetWidth = usableWidth;
    float interiorTargetHeight = WIN_HEIGHT * 0.7f;

    float interiorScaleX = interiorTargetWidth / interiorTexSize.x;
    float interiorScaleY = interiorTargetHeight / interiorTexSize.y;

    InteriorImage_Idle->scale.x = interiorScaleX;
    InteriorImage_Idle->scale.y = interiorScaleY;
    InteriorImage_Idle->translation.x = rightPanelCenterX;
    InteriorImage_Idle->translation.y = WIN_HEIGHT * 0.5f;

    InteriorImage_Alert->scale.x = interiorScaleX;
    InteriorImage_Alert->scale.y = interiorScaleY;
    InteriorImage_Alert->translation.x = rightPanelCenterX;
    InteriorImage_Alert->translation.y = WIN_HEIGHT * 0.5f;

    // Monitor screen (kept for potential future use but not rendered)
    MonitorScreen = new Object(L"Spaceship_Interior.png");
    MonitorScreen->scale.x = usableWidth * 0.5f / MonitorScreen->GetTextureSize().x;
    MonitorScreen->scale.y = MonitorScreen->scale.x;
    MonitorScreen->translation.x = rightPanelCenterX;
    MonitorScreen->translation.y = WIN_HEIGHT * 0.12f;

    // Fonts with improved sizes for better readability
    FONT->Add("screen_time", L"Consolas", Vector3(0, 255, 100), 22.0f,
        DWRITE_PARAGRAPH_ALIGNMENT_CENTER,
        DWRITE_TEXT_ALIGNMENT_CENTER);

    FONT->Add("screen_score", L"Consolas", Vector3(255, 200, 50), 18.0f,
        DWRITE_PARAGRAPH_ALIGNMENT_CENTER,
        DWRITE_TEXT_ALIGNMENT_CENTER);

    FONT->Add("screen_combo", L"Consolas", Vector3(255, 100, 100), 20.0f,
        DWRITE_PARAGRAPH_ALIGNMENT_CENTER,
        DWRITE_TEXT_ALIGNMENT_CENTER);

    FONT->Add("spawnCounter", L"D2Coding", Vector3(1.0f, 1.0f, 1.0f), 28.0f,
        DWRITE_PARAGRAPH_ALIGNMENT_CENTER,
        DWRITE_TEXT_ALIGNMENT_CENTER);

    RightCharacterImages1 = new RightCharacterImages;
    RightCharacterImages1->SetEndEvent([this]{this->OnIntroAnimationEnd();});

    // Start with intro animation
    isIntroPlaying = true;
    RightCharacterImages1->SetHitAnimPlay();

    // Gauge setup - positioned at bottom of panel with proper scaling
    float gaugeY = WIN_HEIGHT * 0.1f;
    float gaugeWidth = usableWidth * 0.85f;
    float gaugeHeight = WIN_HEIGHT * 0.08f;

    for (int i = 8; i > 0; i--)
    {
        Object* Gauge = new Object(L"ComboBar.png", Vector2((i-1)*0.125f, 0), Vector2(i*0.125f, 1));
        Vector2 gaugeTexSize = Gauge->GetTextureSize();

        Gauge->scale.x = gaugeWidth / gaugeTexSize.x;
        Gauge->scale.y = gaugeHeight / gaugeTexSize.y;
        Gauge->translation.x = rightPanelCenterX;
        Gauge->translation.y = gaugeY;
        Gauges.push_back(Gauge);
    }

    // Add decorative moons to fill blank spaces
    // Small moon in top-left corner
    Object* moon1 = new Object(L"BackgroundMoonSprite.png", Vector2(0.3f, 0.0f), Vector2(0.4f, 0.1f));
    moon1->scale = Vector2(0.28f, 0.28f);
    moon1->translation = Vector2(rightPanelCenterX - usableWidth * 0.35f, WIN_HEIGHT * 0.93f);
    decorativeMoons.push_back(moon1);

    // Small moon in top-right corner
    Object* moon2 = new Object(L"BackgroundMoonSprite.png", Vector2(0.4f, 0.0f), Vector2(0.5f, 0.1f));
    moon2->scale = Vector2(0.32f, 0.32f);
    moon2->translation = Vector2(rightPanelCenterX + usableWidth * 0.38f, WIN_HEIGHT * 0.96f);
    decorativeMoons.push_back(moon2);

    // Small moon near bottom
    Object* moon3 = new Object(L"BackgroundMoonSprite.png", Vector2(0.5f, 0.0f), Vector2(0.6f, 0.1f));
    moon3->scale = Vector2(0.26f, 0.26f);
    moon3->translation = Vector2(rightPanelCenterX + usableWidth * 0.40f, WIN_HEIGHT * 0.05f);
    decorativeMoons.push_back(moon3);

    // Decorative stars/sparkles using small shields
    Object* star1 = new Object(L"EShield.png");
    star1->scale = Vector2(0.11f, 0.11f);
    star1->translation = Vector2(rightPanelCenterX - usableWidth * 0.42f, WIN_HEIGHT * 0.78f);
    decorativeStars.push_back(star1);

    Object* star2 = new Object(L"EShield.png");
    star2->scale = Vector2(0.09f, 0.09f);
    star2->translation = Vector2(rightPanelCenterX + usableWidth * 0.40f, WIN_HEIGHT * 0.72f);
    decorativeStars.push_back(star2);

    Object* star3 = new Object(L"EShield.png");
    star3->scale = Vector2(0.08f, 0.08f);
    star3->translation = Vector2(rightPanelCenterX - usableWidth * 0.38f, WIN_HEIGHT * 0.38f);
    decorativeStars.push_back(star3);

    Object* star4 = new Object(L"EShield.png");
    star4->scale = Vector2(0.10f, 0.10f);
    star4->translation = Vector2(rightPanelCenterX + usableWidth * 0.42f, WIN_HEIGHT * 0.22f);
    decorativeStars.push_back(star4);

    Object* star5 = new Object(L"EShield.png");
    star5->scale = Vector2(0.07f, 0.07f);
    star5->translation = Vector2(rightPanelCenterX - usableWidth * 0.40f, WIN_HEIGHT * 0.15f);
    decorativeStars.push_back(star5);
}

ShootingRightUI::~ShootingRightUI()
{
    delete BackgroundPanel;
    //delete MainCharacterImage1;
    delete InteriorImage_Idle;
    delete InteriorImage_Alert;
    delete MonitorScreen;
    delete RightCharacterImages1;
    for (auto element : Gauges)
    {
        delete element;
    }

    // Clean up decorative elements
    for (auto moon : decorativeMoons)
        delete moon;
    for (auto star : decorativeStars)
        delete star;
}

void ShootingRightUI::Update()
{
    BackgroundPanel->Update();
    if (KEY_DOWN('J'))
    {
        RightCharacterImages1->SetHitAnimPlay();
        StartHitEffect();
    }
    if (IsGetHit)
    {
        GetHitEffect();
    }
    float Gaugepartition = 100.0f / 7.0f;
    GaugeIndex = int(DIFFICULTY->GetKillCount() / 100.0f * 7.0f);

    Gauges[GaugeIndex]->Update();
    InteriorImage_Idle->Update();
    InteriorImage_Alert->Update();
    MonitorScreen->Update();
    RightCharacterImages1->Update();

    // Update decorative elements
    for (auto moon : decorativeMoons)
        moon->Update();
    for (auto star : decorativeStars)
        star->Update();
}

void ShootingRightUI::Render()
{
    BackgroundPanel->Render();

    // Render decorative moons behind main elements
    for (auto moon : decorativeMoons)
        moon->Render();

    if (IsIdleState)
    {
        InteriorImage_Alert->Render();
        InteriorImage_Idle->Render();
    }
    else
    {
        InteriorImage_Idle->Render();
        InteriorImage_Alert->Render();
    }
    //MonitorScreen->Render();
    //RenderScoreScreen();
    RightCharacterImages1->Render();
    Gauges[GaugeIndex]->Render();

    // Render decorative stars in front for sparkle effect
    for (auto star : decorativeStars)
        star->Render();
}

void ShootingRightUI::StartHitEffect()
{
    IsGetHit= true;
}

void ShootingRightUI::EndHitEffect()
{
    IsIdleState = true;
    IsGetHit = false;
}

void ShootingRightUI::GetHitEffect()
{
    if (!IsGetHit)
        return;
    AlarmTime += Time::Delta();
    if (AlarmTime >= AlarmRate)
    {
        AlarmTime = 0.0f;
        IsIdleState = !IsIdleState;
    }
}

void ShootingRightUI::PlayIntroAnimation()
{
    isIntroPlaying = true;
    RightCharacterImages1->SetHitAnimPlay();
}

void ShootingRightUI::OnIntroAnimationEnd()
{
    if (isIntroPlaying)
    {
        isIntroPlaying = false;
        if (introEndCallback)
        {
            introEndCallback();
        }
    }
    else
    {
        // Normal hit effect end (not intro)
        EndHitEffect();
    }
}

void ShootingRightUI::RenderScoreScreen()
{
    int kills = DIFFICULTY->GetKillCount();
    int score = DIFFICULTY->GetScore();
    int combo = DIFFICULTY->GetComboCount();
    int maxCombo = DIFFICULTY->GetMaxCombo();

    // Position text on the monitor screen (convert to Direct2D coords)
    Vector2 monitorPos = MonitorScreen->translation;
    Vector2 monitorSize = MonitorScreen->GetTextureSize() * MonitorScreen->scale.x;

    // Stage and Progress display - upper part of monitor
    wstring stageStr = L"STAGE 1";
    if (enemyManager)
    {
        int stage = enemyManager->GetCurrentStage();
        int spawned = enemyManager->GetTotalEnemiesSpawned();
        int total = enemyManager->GetTotalEnemiesForBoss();

        if (enemyManager->IsStageComplete())
        {
            stageStr = L"STAGE " + to_wstring(stage) + L" CLEAR!";
        }
        else if (enemyManager->IsBossFight())
        {
            stageStr = L"STAGE " + to_wstring(stage) + L" BOSS";
        }
        else
        {
            stageStr = L"STAGE " + to_wstring(stage) + L" - " + to_wstring(spawned) + L"/" + to_wstring(total);
        }
    }

    Vector2 stagePos;
    stagePos.x = monitorPos.x;
    stagePos.y = WIN_HEIGHT - monitorPos.y - 18.0f;
    Vector2 stageSize(monitorSize.x * 0.95f, 20.0f);
    FONT->RenderText(stageStr, "screen_time", stagePos, stageSize);

    // Combo display - middle of monitor
    if (combo > 0)
    {
        wstring comboStr = to_wstring(combo) + L" COMBO!";
        Vector2 comboPos;
        comboPos.x = monitorPos.x;
        comboPos.y = WIN_HEIGHT - monitorPos.y;
        Vector2 comboSize(monitorSize.x * 0.95f, 18.0f);
        FONT->RenderText(comboStr, "screen_combo", comboPos, comboSize);
    }

    // Score display with kill count - lower part of monitor
    wstring scoreStr = to_wstring(score) + L" (" + to_wstring(kills) + L" kills)";
    Vector2 scorePos;
    scorePos.x = monitorPos.x;
    scorePos.y = WIN_HEIGHT - monitorPos.y + 16.0f;
    Vector2 scoreSize(monitorSize.x * 0.95f, 18.0f);
    FONT->RenderText(scoreStr, "screen_score", scorePos, scoreSize);
}

void ShootingRightUI::PostRender()
{
    // Render spawn counter at the top of the right UI panel
    if (enemyManager)
    {
        int spawned = enemyManager->GetTotalEnemiesSpawned();
        int total = enemyManager->GetTotalEnemiesForBoss();

        wstring spawnText;
        if (enemyManager->IsBossFight())
        {
            spawnText = L"BOSS FIGHT!";
        }
        else
        {
            spawnText = L"Enemies: " + to_wstring(spawned) + L" / " + to_wstring(total);
        }

        // Position at top of right panel, centered horizontally
        float rightPanelCenterX = WIN_WIDTH - UI_SECTION_WIDTH * 0.5f;
        float panelPadding = UI_SECTION_WIDTH * 0.05f;
        float usableWidth = UI_SECTION_WIDTH - 2.0f * panelPadding;

        // Direct2D uses top-left origin, so small Y = top of screen
        Vector2 counterPos = { rightPanelCenterX - usableWidth * 0.5f, 30.0f };
        Vector2 counterSize = { usableWidth, 50.0f };
        FONT->RenderText(spawnText, "spawnCounter", counterPos, counterSize);
    }
}
