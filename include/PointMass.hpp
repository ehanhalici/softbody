#pragma once
#include <SFML/System/Vector2.hpp>

struct PointMass {
    sf::Vector2f position;
    sf::Vector2f prevPosition;
    sf::Vector2f acceleration;
    sf::Vector2f velocity;
    bool isPinned = false; // Nokta sabit mi? (Mouse ile tutmak için)

    PointMass(float x, float y) 
        : position(x, y), prevPosition(x, y), acceleration(0.f, 0.f) {}

    // Verlet pozisyon güncellemesi
    void update(float dt, float friction) {
        if (isPinned) {
            acceleration = {0.f, 0.f};
            velocity = {0.f, 0.f};
            return;
        }

        velocity = position - prevPosition;
        prevPosition = position;
        
        position = position + (velocity * friction) + (acceleration * dt * dt);
        
        // İvmeyi sıfırla
        acceleration = {0.f, 0.f};
    }
};
