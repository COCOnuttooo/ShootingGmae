#include "Framework.h"
#include "EnemyAnimationCache.h"

vector<Frame*> EnemyAnimationCache::idleFrames;
vector<Frame*> EnemyAnimationCache::hitFrames;
vector<Frame*> EnemyAnimationCache::deadFrames;
bool EnemyAnimationCache::initialized = false;

void EnemyAnimationCache::Initialize()
{
    if (initialized)
        return;

    Vector2 FrameSize = Vector2(48.f, 48.f);

    // Create IDLE frames (8 frames from UFO Tako Idle-Sheet.png)
    wstring idleFile = L"UFO Tako Idle-Sheet.png";
    for (UINT i = 0; i < 8; i++)
    {
        idleFrames.push_back(new Frame(idleFile,
            (UINT)(FrameSize.x * i), 0,
            (UINT)FrameSize.x, (UINT)FrameSize.y));
    }

    // Create HIT frames (8 frames from UFO Tako Hit-Sheet.png)
    wstring hitFile = L"UFO Tako Hit-Sheet.png";
    for (UINT i = 0; i < 8; i++)
    {
        hitFrames.push_back(new Frame(hitFile,
            (UINT)(FrameSize.x * i), 0,
            (UINT)FrameSize.x, (UINT)FrameSize.y));
    }

    // Create DEAD frames (8 frames from UFO Tako Death-Sheet.png)
    wstring deadFile = L"UFO Tako Death-Sheet.png";
    for (UINT i = 0; i < 8; i++)
    {
        deadFrames.push_back(new Frame(deadFile,
            (UINT)(FrameSize.x * i), 0,
            (UINT)FrameSize.x, (UINT)FrameSize.y));
    }

    initialized = true;
}

void EnemyAnimationCache::Delete()
{
    if (!initialized)
        return;

    for (Frame* frame : idleFrames)
        delete frame;
    idleFrames.clear();

    for (Frame* frame : hitFrames)
        delete frame;
    hitFrames.clear();

    for (Frame* frame : deadFrames)
        delete frame;
    deadFrames.clear();

    initialized = false;
}
