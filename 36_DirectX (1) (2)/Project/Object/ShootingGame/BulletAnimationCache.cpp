#include "Framework.h"
#include "BulletAnimationCache.h"

vector<Frame*> BulletAnimationCache::shootingFrames;
vector<Frame*> BulletAnimationCache::shootingFrames2;
vector<Frame*> BulletAnimationCache::splashFrames;
bool BulletAnimationCache::initialized = false;

void BulletAnimationCache::Initialize()
{
    if (initialized)
        return;

    // Create splash frames (12 frames from Water_Splash.png)
    Vector2 splashFrameSize = Vector2(768.f, 512.f);
    wstring splashFile = L"Water_Splash.png";
    for (int i = 0; i < 3; i++)
    {
        for (int j = 3; j >= 0; j--)
        {
            splashFrames.push_back(new Frame(splashFile,
                (UINT)(splashFrameSize.x * i),
                (UINT)(splashFrameSize.y * j),
                (UINT)splashFrameSize.x,
                (UINT)splashFrameSize.y));
        }
    }

    // Create shooting frames (6 frames from Water_Moving.png)
    wstring shootFile = L"Water_Moving.png";
    Vector2 shootFrameSize = Vector2(512.f, 768.f);
    for (int i = 0; i < 2; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            shootingFrames.push_back(new Frame(shootFile,
                (UINT)(shootFrameSize.x * j),
                (UINT)(shootFrameSize.y * i),
                (UINT)shootFrameSize.x,
                (UINT)shootFrameSize.y));
        }
    }

    // Create shooting frames 2 (4 frames from EnemyBullet2.png, arranged vertically)
    wstring shootFile2 = L"EnemyBullet2.png";
    for (int i = 0; i < 4; i++)
    {
        float uvTop = i * 0.25f;
        float uvBottom = (i + 1) * 0.25f;
        shootingFrames2.push_back(new Frame(shootFile2, Vector2(0, uvTop), Vector2(1, uvBottom)));
        
    }

    initialized = true;
}

void BulletAnimationCache::Delete()
{
    if (!initialized)
        return;

    for (Frame* frame : shootingFrames)
        delete frame;
    shootingFrames.clear();

    for (Frame* frame : shootingFrames2)
        delete frame;
    shootingFrames2.clear();

    for (Frame* frame : splashFrames)
        delete frame;
    splashFrames.clear();

    initialized = false;
}
