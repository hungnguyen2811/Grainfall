#include "app/Config.h"
#include "app/Input.h"
#include "app/Renderer.h"
#include "app/Window.h"
#include "sim/StepTimer.h"
#include "sim/World.h"

#include <raylib.h>

#include <random>

int main() {
    // Thứ tự khai báo quan trọng: đối tượng bị hủy theo thứ tự ngược lại,
    // nên texture của renderer được giải phóng trước khi cửa sổ đóng.
    const Window window(config::kGridWidth * config::kCellSize,
                        config::kGridHeight * config::kCellSize, "Grainfall",
                        config::kTargetFps);
    Renderer renderer(config::kGridWidth, config::kGridHeight);
    sim::World world(config::kGridWidth, config::kGridHeight, std::random_device{}());
    sim::StepTimer timer(config::kStepsPerSecond, config::kMaxStepsPerFrame);
    Controls controls;

    while (!WindowShouldClose()) {
        handleInput(controls, world);

        int steps = 0;
        if (!controls.paused) {
            steps = timer.advance(GetFrameTime());
        } else if (controls.stepOnce) {
            steps = 1;
        }
        for (int i = 0; i < steps; ++i) {
            world.step();
        }

        BeginDrawing();
        renderer.drawWorld(world);
        renderer.drawHud(controls);
        EndDrawing();
    }
}
