#include "Framework.h"
#include "MainGame.h"

MainGame::MainGame()
{
	SetUpImGui();

	//scene = new TutorialScene();
	//scene = new SRTScene();
	//scene = new SolarScene();

	FONT->Add("D2Coding", L"D2Coding");
	SoundManager::GetInstance()->AddSound("LoopBGM", "_Sound/LoopBGM.wav" , true);
	SoundManager::GetInstance()->AddSound("Fire", "_Sound/BlasterShot.wav");
	SoundManager::GetInstance()->AddSound("Moan", "_Sound/Moan.wav" , true);

	// Initialize shared animation caches (reduces memory significantly)
	BulletAnimationCache::Initialize();
	EnemyAnimationCache::Initialize();  // Reduces 760 Frame objects to just 24

	// Start with the menu scene
	scene = new StartMenuScene();
	//scene = new TextureScene();
	//scene = new CollisionScene();
}

MainGame::~MainGame()
{
	delete scene;

	// Delete animation caches before Texture (frames reference textures)
	BulletAnimationCache::Delete();
	EnemyAnimationCache::Delete();

	     Device::Delete();
	Environment::Delete();

	       Time::Delete();
	   Keyboard::Delete();
	    Texture::Delete();
		 Camera::Delete();
		   Font::Delete();
   SoundManager::Delete();
DifficultyManager::Delete();
  SceneManager::Delete();

	ImGui_ImplDX11_Shutdown();
	ImGui_ImplWin32_Shutdown();
	ImGui::DestroyContext();
}

void MainGame::Update()
{
	    Time::GetInstance()->Update();
	  Camera::GetInstance()->Update();
	Keyboard::GetInstance()->Update();

	scene->Update();

	// Check for scene change requests
	if (SceneManager::GetInstance()->IsSceneChangeRequested())
	{
		ChangeScene(SceneManager::GetInstance()->GetNextScene());
	}

	if (KEY_DOWN(VK_TAB))
		HideUI();
}

void MainGame::ChangeScene(SceneType type)
{
	delete scene;
	scene = nullptr;

	switch (type)
	{
	case SceneType::START_MENU:
		scene = new StartMenuScene();
		break;
	case SceneType::GAME:
		scene = new TextureScene();
		break;
	}
}

void MainGame::Render()
{
	ImGuiNewFrame();

	FONT->GetDC()->BeginDraw();

	Environment::GetInstance()->Set();
	     Camera::GetInstance()->Set();

	scene->Render();
	if (!hiddenInGame)
	{
		Time::GetInstance()->Render();
		ImGui::Render();
		ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
	}

	scene->PostRender();

	FONT->GetDC()->EndDraw();

	ImGui::EndFrame();
}

void MainGame::SetUpImGui()
{
	// Setup Dear ImGui context
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;     // Enable Keyboard Controls
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;      // Enable Gamepad Controls

    // Setup Dear ImGui style
    ImGui::StyleColorsDark();
    //ImGui::StyleColorsLight();

    // Setup Platform/Renderer backends
    ImGui_ImplWin32_Init(hWnd);
    ImGui_ImplDX11_Init(DEVICE, DC);
}

void MainGame::ImGuiNewFrame()
{
	ImGui_ImplDX11_NewFrame();
	ImGui_ImplWin32_NewFrame();
	ImGui::NewFrame();


}

