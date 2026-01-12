#pragma once

// Shared Frame cache for enemies to avoid duplicating GPU resources
// This dramatically reduces memory usage: from 760+ Frame objects to just 24
// Each enemy creates its own Animation with shared Frame pointers
class EnemyAnimationCache
{
public:
    static void Initialize();
    static void Delete();

    // Get shared frames for creating enemy animations
    // Caller creates Animation but shares Frame pointers (no ownership transfer)
    static const vector<Frame*>& GetIdleFrames() { return idleFrames; }
    static const vector<Frame*>& GetHitFrames() { return hitFrames; }
    static const vector<Frame*>& GetDeadFrames() { return deadFrames; }

    static bool IsInitialized() { return initialized; }

private:
    static vector<Frame*> idleFrames;   // 8 frames - UFO Tako Idle-Sheet.png
    static vector<Frame*> hitFrames;    // 8 frames - UFO Tako Hit-Sheet.png
    static vector<Frame*> deadFrames;   // 8 frames - UFO Tako Death-Sheet.png
    static bool initialized;
};
