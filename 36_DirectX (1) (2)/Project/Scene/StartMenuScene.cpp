#include "Framework.h"
#include "StartMenuScene.h"

StartMenuScene::StartMenuScene()
{
	// Full screen background to cover entire window
	background = new Object(L"BackSky.png");
	Vector2 bgTexSize = background->GetTextureSize();
	background->translation = { WIN_WIDTH * 0.5f, WIN_HEIGHT * 0.5f };
	background->scale = { WIN_WIDTH / bgTexSize.x, WIN_HEIGHT / bgTexSize.y };

	backgroundAnim = new ShootingBackgroundAnim();

	// Optional: Use ship image as title decoration
	titleImage = new Object(L"ship.png");
	titleImage->translation = { WIN_WIDTH * 0.5f, WIN_HEIGHT * 0.7f };
	titleImage->scale = { 3.0f, 3.0f };

	// Add font styles for menu
	FONT->Add("MenuTitle", L"D2Coding", Vector3(1.0f, 1.0f, 1.0f), 60.0f,
		DWRITE_PARAGRAPH_ALIGNMENT_CENTER, DWRITE_TEXT_ALIGNMENT_CENTER);
	FONT->Add("MenuButton", L"D2Coding", Vector3(0.1f, 0.1f, 0.1f), 36.0f,
		DWRITE_PARAGRAPH_ALIGNMENT_CENTER, DWRITE_TEXT_ALIGNMENT_CENTER);
	FONT->Add("MenuButtonHover", L"D2Coding", Vector3(0.0f, 0.3f, 0.6f), 36.0f,
		DWRITE_PARAGRAPH_ALIGNMENT_CENTER, DWRITE_TEXT_ALIGNMENT_CENTER);
	FONT->Add("MenuExitHover", L"D2Coding", Vector3(0.6f, 0.0f, 0.0f), 36.0f,
		DWRITE_PARAGRAPH_ALIGNMENT_CENTER, DWRITE_TEXT_ALIGNMENT_CENTER);
	FONT->Add("MenuHint", L"D2Coding", Vector3(0.7f, 0.7f, 0.7f), 20.0f,
		DWRITE_PARAGRAPH_ALIGNMENT_CENTER, DWRITE_TEXT_ALIGNMENT_CENTER);

	// Create Main Start Button with texture
	startButton = new Button(L"New Game.png", L"", "MenuButton");
	startButton->translation = { WIN_WIDTH * 0.5f, WIN_HEIGHT * 0.35f };
	startButton->SetHoverColor(Vector4(0.8f, 0.9f, 1.0f, 1.0f));
	startButton->SetClickColor(Vector4(0.6f, 0.7f, 0.8f, 1.0f));
	startButton->SetOnClick([]() {
		SceneManager::GetInstance()->RequestSceneChange(SceneType::GAME);
	});

	// Create Exit Button with texture
	exitButton = new Button(L"Exit.png", L"", "MenuButton");
	exitButton->translation = { WIN_WIDTH * 0.5f, WIN_HEIGHT * 0.2f };
	exitButton->SetHoverColor(Vector4(1.0f, 0.8f, 0.8f, 1.0f));
	exitButton->SetClickColor(Vector4(0.8f, 0.6f, 0.6f, 1.0f));
	exitButton->SetOnClick([]() {
		PostQuitMessage(0);
	});
}

StartMenuScene::~StartMenuScene()
{
	delete background;
	delete backgroundAnim;
	delete titleImage;
	delete startButton;
	delete exitButton;
}

void StartMenuScene::Update()
{
	background->Update();
	backgroundAnim->Update();
	titleImage->Update();

	// Rotate title image for effect
	titleImage->rotation.z += Time::Delta() * 0.5f;

	// Update buttons
	startButton->Update();
	exitButton->Update();

	// Alternative: Press Enter or Space to start
	if (KEY_DOWN(VK_RETURN) || KEY_DOWN(VK_SPACE))
	{
		SceneManager::GetInstance()->RequestSceneChange(SceneType::GAME);
	}

	// Press Escape to exit
	if (KEY_DOWN(VK_ESCAPE))
	{
		PostQuitMessage(0);
	}
}
	
void StartMenuScene::Render()
{
	background->Render();
	backgroundAnim->Render();
	titleImage->Render();

	// Render buttons
	startButton->Render();
	exitButton->Render();
}

void StartMenuScene::PostRender()
{
	// Draw title text
	FONT->RenderText(L"SHOOTING GAME", "MenuTitle",
		{ WIN_WIDTH * 0.5f - 200.0f, WIN_HEIGHT * 0.85f - 30.0f }, { 400.0f, 60.0f });

	// Render button text
	startButton->PostRender();
	exitButton->PostRender();

	// Draw instruction
	FONT->RenderText(L"Press ENTER or SPACE to start, ESC to exit", "MenuHint",
		{ WIN_WIDTH * 0.5f - 250.0f, WIN_HEIGHT - 50.0f }, { 500.0f, 30.0f });
}
