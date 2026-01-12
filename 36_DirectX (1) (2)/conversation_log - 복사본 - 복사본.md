# Conversation Log

## Session: 2026-01-04

### Entry 1
**User:** Asked to save every dialogue of our conversations.

**Claude:** Explained that automatic persistent saving isn't possible, but offered to create a log file to manually track conversations.

### Entry 2
**User:** Requested creation of a conversation log file.

**Claude:** Created this `conversation_log.md` file.

---

### Entry 3
**User:** Requested implementation of a difficulty system based on survival time that affects:
- Spawn patterns
- Enemy fire patterns

**User Preferences (from Q&A):**
- Combine time-based difficulty with existing wave system (waves for quantity, time for intensity)
- Continuous scaling (no discrete tiers)
- Hidden difficulty (no UI display)

**Claude:** Implemented the time-based difficulty scaling system:

**Files Created:**
- `Project/Utility/DifficultyManager.h` - Singleton class header
- `Project/Utility/DifficultyManager.cpp` - Implementation with asymptotic difficulty curve

**Files Modified:**
- `Project/Framework.h` - Added include and DIFFICULTY macro
- `Project/MainGame.cpp` - Added singleton cleanup
- `Project/Object/ShootingGame/ShootingEnemyBullet.h/.cpp` - Added speed multiplier support
- `Project/Object/ShootingGame/ShootingEnemyBulletManager.h/.cpp` - Pass speed multiplier to bullets
- `Project/Object/ShootingGame/ShootingEnemy.h/.cpp` - Fire rate, bullet speed, bonus bullets, enemy speed
- `Project/Object/ShootingGame/ShootingEnemyManager.cpp` - Spawn timing and pattern scaling

**Difficulty Scaling Features:**
| Feature | Range | Description |
|---------|-------|-------------|
| Fire Rate | 1.0x to 2.0x faster | Enemies shoot more frequently |
| Bullet Speed | 1.0x to 1.5x faster | Bullets travel faster (starts at 60s) |
| Enemy Speed | 1.0x to 1.3x faster | Enemies move faster |
| Spawn Delay | 1.0x to 0.4x | Formations spawn more quickly |
| Spread Bullets | +0 to +2 | Extra bullets on 3-way and 5-way patterns |
| Formation Size | +0 to +3 | More enemies per formation |
| Pattern Complexity | Simple to Complex | Harder spawn patterns appear over time |

**Formula:** `difficulty = 2.0 * (1 - e^(-time/180))`
- At 60s: ~28% of max
- At 180s: ~63% of max
- At 300s: ~81% of max

---

*I will append new entries to this file as our conversation continues.*
