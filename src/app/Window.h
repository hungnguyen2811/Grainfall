#pragma once

#include <raylib.h>

// RAII: mở cửa sổ khi tạo đối tượng, tự đóng khi đối tượng hết phạm vi.
class Window {
public:
    Window(int width, int height, const char* title, int targetFps) {
        SetTraceLogLevel(LOG_WARNING);
        InitWindow(width, height, title);
        SetTargetFPS(targetFps);
    }
    ~Window() { CloseWindow(); }

    // Chỉ có một cửa sổ, nên cấm sao chép.
    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;
};
