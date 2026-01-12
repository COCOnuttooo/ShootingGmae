#pragma once

#include "__Others/Targetver.h"
#define WIN32_LEAN_AND_MEAN             // 거의 사용되지 않는 내용을 Windows 헤더에서 제외합니다.
// Windows 헤더 파일
#include <windows.h>

#include <string>
#include <vector>
#include <map>
#include <functional>

using namespace std;

#include <d3d11.h>
#include <DirectXMath.h>
#include <d3dcompiler.h>

#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "d3dcompiler.lib")
#pragma comment(lib, "dxguid.lib")

using namespace DirectX;

#include "imgui.h"
#include "imgui_impl_win32.h"
#include "imgui_impl_dx11.h"

#pragma comment(lib, "ImGui.lib")

#include "DirectXTex.h"
#include "DirectXTex.inl"

#pragma comment(lib, "DirectXTex.lib")

#include <shlwapi.h>

#pragma comment(lib, "shlwapi.lib")

#include <d2d1_2.h>
#include <dwrite.h>

#pragma comment(lib, "d2d1.lib")
#pragma comment(lib, "dwrite.lib")

#include <fmod.hpp>

#pragma comment(lib, "fmod_vc.lib")

using namespace FMOD;

#define PIE 3.141592

#define PARTITION 4.f
#define WIN_WIDTH  2048.0f
#define WIN_HEIGHT 1024.0f

#define WIN_CENTER Vector2(WIN_WIDTH, WIN_HEIGHT) * 0.5f

// Game area boundaries (1:2:1 ratio - Left UI : Game : Right UI)
#define UI_SECTION_WIDTH  (WIN_WIDTH / 4.0f)           // 512.0f - each UI section
#define GAME_AREA_WIDTH   (WIN_WIDTH / 2.0f)           // 1024.0f - game area width

#define GAME_LEFT         UI_SECTION_WIDTH             // 512.0f - game area left boundary
#define GAME_RIGHT        (WIN_WIDTH - UI_SECTION_WIDTH) // 1536.0f - game area right boundary
#define GAME_BOTTOM       0.0f                         // game area bottom
#define GAME_TOP          WIN_HEIGHT                   // game area top (1024.0f)

#define GAME_CENTER_X     (WIN_WIDTH / 2.0f)           // 1024.0f - center of game area
#define GAME_CENTER       Vector2(GAME_CENTER_X, WIN_HEIGHT / 2.0f)

#define DEVICE Device::GetInstance()->GetDevice()
#define DC     Device::GetInstance()->GetDC()
#define CAMERA Camera::GetInstance()
#define FONT     Font::GetInstance()

#define KEY_UP(p)    Keyboard::GetInstance()->Up(p)
#define KEY_DOWN(p)  Keyboard::GetInstance()->Down(p)
#define KEY_PRESS(p) Keyboard::GetInstance()->Press(p)
#define DIFFICULTY   DifficultyManager::GetInstance()

typedef XMFLOAT3 Vector3;
typedef XMFLOAT4 Vector4;
typedef XMMATRIX Matrix;

#include <thread>
#include <atomic>

#include "Utility/Singleton.h"
#include "Utility/Time.h"
#include "Utility/Keyboard.h"
#include "Utility/Vector2.h"
#include "Utility/SoundManager.h"
#include "Utility/DifficultyManager.h"
#include "Utility/SceneManager.h"

#include "Object/Transform.h"

#include "Utility/BinaryReader.h"
#include "Utility/BinaryWriter.h"


#include "System/Device.h"

#include "Utility/Font.h"

#include "Render/Buffer/VertexLayout.h"
#include "Render/Buffer/VertexBuffer.h"
#include "Render/Buffer/IndexBuffer.h"

#include "Render/Buffer/ConstantBuffer.h"
#include "Render/Buffer/GlobalBuffer.h"

#include "Render/Shader/VertexShader.h"
#include "Render/Shader/PixelShader.h"


#include "Render/Texture/Texture.h"
#include "Render/Texture/Frame.h"
#include "Render/Texture/Animation.h"

#include "System/Environment.h"
#include "System/Camera.h"

#include "Object/Basic/Object.h"
#include "Object/Basic/Polygons.h"
#include "Object/SolarSystem/Planet.h"
#include "Object/UI/Button.h"

#include "Object/Collision/Collider.h"
#include "Object/Collision/ColliderRect.h"
#include "Object/Collision/ColliderCircle.h"

#include "Object/Game/Character.h"
#include "Object/Game/Knight.h"

#include "Object/ShootingGame/ShootingBackground.h"
#include "Object/ShootingGame/ShootingBackLand.h"
#include "Object/ShootingGame/ShootingSkillAnimation.h"
#include "Object/ShootingGame/BulletAnimationCache.h"
#include "Object/ShootingGame/EnemyAnimationCache.h"
#include "Object/ShootingGame/MainCharacter.h"
#include "Object/ShootingGame/ShootingBullet.h"
#include "Object/ShootingGame/TestSkillEffect.h"
#include "Object/ShootingGame/ShootingBackgroundAnim.h"
#include "Object/ShootingGame/ShootingEnemy.h"
#include "Object/ShootingGame/ShootingBoss.h"
#include "Object/ShootingGame/ShootingEnemyBullet.h"
#include "Object/ShootingGame/ShootingEnemyManager.h"
#include "Object/ShootingGame/ShootingCollisionManager.h"

#include "Object/ShootingGame/RightCharacterImages.h"
#include "Object/ShootingGame/ShootingRightUI.h"
#include "Object/ShootingGame/ShootingLeftUI.h"
#include "Object/ShootingGame/ShootingEnemyBulletManager.h"
#include "Object/ShootingGame/ShootingHPUI.h"


#include "Scene/Scene.h"
#include "Scene/TutorialScene.h"
#include "Scene/SRTScene.h"
#include "Scene/SolarScene.h"
#include "Scene/TextureScene.h"
#include "Scene/CollisionScene.h"
#include "Scene/StartMenuScene.h"

#include "MainGame.h"

extern HWND    hWnd;
extern Vector2 mousePos;
extern bool    hiddenInGame;
extern void    HideUI();