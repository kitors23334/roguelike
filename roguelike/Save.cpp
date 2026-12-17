#include "Save.h"

void LoadBricks(GameState& state) {
    if (SaveManager::LoadFromFile("bricks.txt", state)) {
        for (int i = 0; i < state.simplecubeCount; ++i) {
            DurableBrick& db = *state.durablebricks[i];
            Brick& b = *state.bricks[i];
            DurableUpdateColor(db);
            UpdateColor(b);
        }
    }
}