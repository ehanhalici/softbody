#pragma once

namespace Config {
    const int WINDOW_WIDTH = 3840;
    const int WINDOW_HEIGHT = 2100;
    const float GRAVITY = 918.0f;     // Piksel/saniye^2
    const float BOUNCE_DAMPING = 0.9f; // Yerden sekme katsayısı
    const float FRICTION = 0.99f;      // Hava sürtünmesi
    const float TIME_STEP = 0.016f;    // 60 FPS (yaklaşık)
    const int   MOVE_SPEED = 1000;
}
