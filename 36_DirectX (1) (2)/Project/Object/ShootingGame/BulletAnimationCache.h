#pragma once

// Shared Frame cache for bullets to avoid duplicating GPU resources
// This dramatically reduces memory usage: from 3600+ Frame objects to just 18
// Each bullet creates its own Animation with shared Frame pointers
class BulletAnimationCache
{
public:
    static void Initialize();
    static void Delete();

    // Get shared frames for creating bullet animations
    // Caller creates Animation but shares Frame pointers (no ownership transfer)
    static const vector<Frame*>& GetShootingFrames() { return shootingFrames; }
    static const vector<Frame*>& GetShootingFrames2() { return shootingFrames2; }
    static const vector<Frame*>& GetSplashFrames() { return splashFrames; }

    // Get random shooting frames (either texture 1 or 2)
    static const vector<Frame*>& GetRandomShootingFrames() {
        return (rand() % 2 == 0) ? shootingFrames : shootingFrames2;
    }

    static bool IsInitialized() { return initialized; }

private:
    static vector<Frame*> shootingFrames;   // 6 frames from Water_Moving.png
    static vector<Frame*> shootingFrames2;  // frames from EnemyBullet2.png
    static vector<Frame*> splashFrames;     // 12 frames
    static bool initialized;
};