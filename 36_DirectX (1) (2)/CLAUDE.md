# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Build Commands

This is a Visual Studio 2022 (v143 toolset) DirectX 11 Windows application.

```bash
# Build from command line using MSBuild
msbuild 36_DirectX.sln /p:Configuration=Debug /p:Platform=x64
msbuild 36_DirectX.sln /p:Configuration=Release /p:Platform=x64

# Or open 36_DirectX.sln in Visual Studio and build with F5/Ctrl+Shift+B
```

**Requirements:**
- Visual Studio 2022 with C++ desktop development workload
- Windows 10 SDK
- DirectX 11 compatible GPU

## Architecture Overview

### Core Game Loop
- `Main.cpp`: Win32 entry point, window creation, message pump
- `MainGame`: Orchestrates update/render cycle, manages singleton lifecycle and ImGui
- `Scene` (abstract): Base class for game scenes with `Update()`, `Render()`, `PostRender()` methods
- `TextureScene`: Main shooting game scene implementation

### Rendering Pipeline
- **Device** (Singleton): DirectX 11 device/context wrapper, swap chain management
- **Environment** (Singleton): Orthographic projection setup
- **Camera** (Singleton): View matrix, supports free mode and target following
- Shaders in `_Shader/`: HLSL Shader Model 5.0
  - `VertexTexture.hlsl`/`PixelTexture.hlsl`: Textured object rendering
  - `VertexLine.hlsl`/`PixelLine.hlsl`: Debug/collider line rendering

### Object Hierarchy
```
Transform (base: position, rotation, scale, parent hierarchy)
  ├── Object (textured quad with vertex/index buffers, shaders)
  │     └── Character (animation clips management)
  │           └── MainCharacter, Knight, etc.
  └── Collider (abstract collision shape)
        ├── ColliderRect
        └── ColliderCircle
```

### Buffer System (`Render/Buffer/`)
- `VertexBuffer`, `IndexBuffer`: GPU buffer wrappers
- `ConstantBuffer`: Base for shader constant data
- `GlobalBuffer.h`: `MatrixBuffer` (world/view/proj), `ColorBuffer`

### Texture System (`Render/Texture/`)
- `Texture`: Static texture cache using `map<wstring, Texture*>`, DirectXTex loading
- `Frame`: Single texture frame with UV coordinates
- `Animation`: Frame collection with timing, supports callbacks on end

### Singleton Pattern
All singletons inherit from `Singleton<T>` template. Access via `T::GetInstance()`, cleanup via `T::Delete()`.

Key singletons: `Device`, `Camera`, `Environment`, `Time`, `Keyboard`, `Font`, `SoundManager`

### Global Macros (Framework.h)
```cpp
DEVICE      // Device::GetInstance()->GetDevice()
DC          // Device::GetInstance()->GetDC()
CAMERA      // Camera::GetInstance()
FONT        // Font::GetInstance()
KEY_UP(p)   // Keyboard check
KEY_DOWN(p)
KEY_PRESS(p)
WIN_WIDTH   // 1536.0f
WIN_HEIGHT  // 1024.0f
```

### External Libraries
- **ImGui**: Debug UI (static lib in `_Library/`)
- **DirectXTex**: Texture loading
- **FMOD**: Audio (headers in `_Include/`, lib in `_Library/`)
- **Direct2D/DirectWrite**: Text rendering via `Font` class

### Shooting Game Components (`Object/ShootingGame/`)
- `MainCharacter`: Player with state machine (IDLE, MOVE states), bullet firing
- `ShootingEnemy`/`ShootingEnemyManager`: Enemy spawning and management
- `ShootingBullet`/`ShootingEnemyBullet`/`ShootingEnemyBulletManager`: Projectile systems
- `ShootingCollisionManager`: Collision detection between bullets and entities
- `ShootingBackground`/`ShootingBackLand`: Scrolling parallax backgrounds
- `ShootingLeftUI`/`ShootingRightUI`: HUD elements

### Precompiled Header
`Framework.h` is the PCH - includes all common headers, DirectX types, and game classes. Include it first in all `.cpp` files.

### Coordinate System
Origin at bottom-left, Y-axis points up (OpenGL-style). Mouse position converted in `WndProc`: `mousePos.y = WIN_HEIGHT - HIWORD(lParam)`
