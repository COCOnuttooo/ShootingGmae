#include "Framework.h"
#include "TextureScene.h"

TextureScene::TextureScene()
{
    // 1. UI를 가장 먼저 생성 (메인 쓰레드)
    RightUI1 = new ShootingRightUI();
    LeftUI1 = new ShootingLeftUI();
    HPUI = new ShootingHPUI();

    // Set intro animation end callback - game starts after this
    RightUI1->SetIntroEndCallback([this]() { this->OnIntroComplete(); });

    // 2. 비동기 로딩 시작 (배경에서 LoadAssets 실행)
    isLoaded = false;
    isIntroPlaying = true;
    isGameStarted = false;
    isPaused = false;
    loadingThread = new std::thread(&TextureScene::LoadAssets, this);

    // 3. Create pause menu
    CreatePauseMenu();
}

void TextureScene::LoadAssets()
{
    // --- 무거운 리소스 로딩 시작 ---
    wstring bg1Path = L"Space_Background.jpg";

    bg1 = new ShootingBackground(bg1Path);
    bg2 = new ShootingBackground(bg1Path);
    bg2->SetSecondBackround();

    MainCharacter1 = new MainCharacter();
    
    // UI와 캐릭터 연결
    HPUI->SetMainCharacter(MainCharacter1);

    EnemyManager = new ShootingEnemyManager();
    CollisionManager = new ShootingCollisionManager();

    // 매니저 설정
    CollisionManager->SetBullets(MainCharacter1->GetBullets());
    CollisionManager->SetEnemies(EnemyManager->GetEnemies());
    CollisionManager->SetMainCharacter(MainCharacter1);
    CollisionManager->SetEnemyBulletManager(EnemyManager->GetBulletManager());
    CollisionManager->SetLeftUI(LeftUI1);
    CollisionManager->SetBoss(EnemyManager->GetBoss());

    RightUI1->SetEnemyManager(EnemyManager);

    // --- 로딩 완료 ---
    isLoaded = true; 
}

TextureScene::~TextureScene()
{
    // 로딩 쓰레드가 작동 중이면 종료될 때까지 대기
    if (loadingThread && loadingThread->joinable())
    {
        loadingThread->join();
        delete loadingThread;
    }

    delete bg1;
    delete bg2;
    delete EnemyManager;
    delete MainCharacter1;
    delete RightUI1;
    delete LeftUI1;
    delete HPUI;
    delete CollisionManager;

    // Delete pause menu objects
    delete pauseOverlay;
    delete continueButton;
    delete newGameButton;
    delete exitButton;
}

void TextureScene::OnIntroComplete()
{
    isIntroPlaying = false;

    // Game starts when both loading is done AND intro animation is complete
    if (isLoaded)
    {
        isGameStarted = true;
    }
}

void TextureScene::Update()
{
    // [공통] UI는 로딩 중에도 항상 업데이트 (애니메이션 등)

    if (RightUI1) RightUI1->Update();
    if (LeftUI1) LeftUI1->Update();
    if (HPUI) HPUI->Update();

    // 로딩이 아직 안 끝났다면 아래 로직은 수행하지 않음
    if (!isLoaded) return;

    // 로딩 완료 직후 쓰레드 정리 (한 번만 실행됨)
    if (loadingThread != nullptr)
    {
        if (loadingThread->joinable()) loadingThread->join();
        delete loadingThread;
        loadingThread = nullptr;
    }

    // Check if game should start (loading done + intro done)
    if (!isGameStarted && !isIntroPlaying && isLoaded)
    {
        isGameStarted = true;
        // Start music when game begins
        SoundManager::GetInstance()->Play("LoopBGM");
    }

    // Wait for intro animation to complete before gameplay starts
    if (!isGameStarted) return;

    // --- Pause menu handling ---
    if (KEY_DOWN(VK_ESCAPE))
    {
        TogglePause();
    }

    // Update pause menu when paused
    if (isPaused)
    {
        pauseOverlay->Update();
        continueButton->Update();
        newGameButton->Update();
        exitButton->Update();
        return;  // Don't update game logic when paused
    }

    // --- 게임 플레이 업데이트 로직 ---
    if (KEY_DOWN('P'))
    {
        isSkillAnimationRunning = true;
        SoundManager::GetInstance()->Stop("LoopBGM");
        EnemyManager->KillAllEnemies();
    }

    if (KEY_DOWN('K'))
    {
        EnemyManager->SpawnEnemy();
    }

    if (!isSkillAnimationRunning)
    {
        MainCharacter1->Update();
        EnemyManager->SetPlayerPosition(MainCharacter1->GetLocation());
        EnemyManager->Update();
        bg1->Update();
        bg2->Update();
        CollisionManager->Update();

        LandResetTimer += Time::Delta();
    }
}

void TextureScene::Render()
{
    // [공통] UI는 항상 렌더링
    if (RightUI1) RightUI1->Render();
    if (LeftUI1) LeftUI1->Render();
    if (HPUI) HPUI->Render();

    // Wait for both loading AND intro to complete before rendering game
    if (!isLoaded || !isGameStarted) return;

    // --- 게임 오브젝트 렌더링 ---
    if (!isSkillAnimationRunning)
    {
        bg1->Render();
        bg2->Render();
        EnemyManager->Render();
        MainCharacter1->Render();
    }

    // Render pause menu on top if paused
    if (isPaused)
    {
        pauseOverlay->Render();
        continueButton->Render();
        newGameButton->Render();
        exitButton->Render();
    }
}

void TextureScene::PostRender()
{
    Scene::PostRender();

    // Render UI text
    if (LeftUI1) LeftUI1->PostRender();
    if (RightUI1) RightUI1->PostRender();

    // Render pause menu text if paused
    if (isPaused && isGameStarted)
    {
        // Draw "PAUSED" title
        FONT->RenderText(L"PAUSED", "PauseTitle",
            { WIN_WIDTH * 0.5f - 150.0f, WIN_HEIGHT * 0.35f }, { 300.0f, 60.0f });

        // Render button text (for texture buttons this may be empty but still needs call)
        continueButton->PostRender();
        newGameButton->PostRender();
        exitButton->PostRender();
    }
}

void TextureScene::SkillEndEvent()
{
    SoundManager::GetInstance()->Play("LoopBGM");
    isSkillAnimationRunning = false;
}

void TextureScene::CreatePauseMenu()
{
    // Create semi-transparent dark overlay using a texture
    pauseOverlay = new Object(Vector2(WIN_WIDTH, WIN_HEIGHT));
    pauseOverlay->translation = { WIN_WIDTH * 0.5f, WIN_HEIGHT * 0.5f };
    pauseOverlay->SetTexture(L"BackSky.png");  // Use a texture to avoid ghost rendering
    pauseOverlay->SetColor(Vector4(0.0f, 0.0f, 0.0f, 0.7f));

    // Add font for pause title
    FONT->Add("PauseTitle", L"D2Coding", Vector3(1.0f, 1.0f, 1.0f), 48.0f,
        DWRITE_PARAGRAPH_ALIGNMENT_CENTER, DWRITE_TEXT_ALIGNMENT_CENTER);

    // Create Continue button
    continueButton = new Button(L"Continue.png", L"", "MenuButton");
    continueButton->translation = { WIN_WIDTH * 0.5f, WIN_HEIGHT * 0.5f };
    continueButton->SetHoverColor(Vector4(0.8f, 0.9f, 1.0f, 1.0f));
    continueButton->SetClickColor(Vector4(0.6f, 0.7f, 0.8f, 1.0f));
    continueButton->SetOnClick([this]() { this->ResumeGame(); });

    // Create New Game button
    newGameButton = new Button(L"New Game.png", L"", "MenuButton");
    newGameButton->translation = { WIN_WIDTH * 0.5f, WIN_HEIGHT * 0.35f };
    newGameButton->SetHoverColor(Vector4(0.8f, 0.9f, 1.0f, 1.0f));
    newGameButton->SetClickColor(Vector4(0.6f, 0.7f, 0.8f, 1.0f));
    newGameButton->SetOnClick([this]() { this->StartNewGame(); });

    // Create Exit button
    exitButton = new Button(L"Exit.png", L"", "MenuButton");
    exitButton->translation = { WIN_WIDTH * 0.5f, WIN_HEIGHT * 0.2f };
    exitButton->SetHoverColor(Vector4(1.0f, 0.8f, 0.8f, 1.0f));
    exitButton->SetClickColor(Vector4(0.8f, 0.6f, 0.6f, 1.0f));
    exitButton->SetOnClick([this]() { this->ExitToMenu(); });
}

void TextureScene::TogglePause()
{
    isPaused = !isPaused;

    if (isPaused)
    {
        // Pause the background music
        SoundManager::GetInstance()->Pause("LoopBGM");
    }
    else
    {
        // Resume the background music
        SoundManager::GetInstance()->Resume("LoopBGM");
    }
}

void TextureScene::ResumeGame()
{
    isPaused = false;
    SoundManager::GetInstance()->Resume("LoopBGM");
}

void TextureScene::StartNewGame()
{
    // Stop current music and request scene change to restart game
    SoundManager::GetInstance()->Stop("LoopBGM");
    SceneManager::GetInstance()->RequestSceneChange(SceneType::GAME);
}

void TextureScene::ExitToMenu()
{
    // Stop current music and return to start menu
    SoundManager::GetInstance()->Stop("LoopBGM");
    SceneManager::GetInstance()->RequestSceneChange(SceneType::START_MENU);
}