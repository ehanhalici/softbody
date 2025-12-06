#pragma once
#include "PointMass.hpp"
#include <cmath>

struct Spring {
    PointMass* p1;
    PointMass* p2;
    float restLength;
    float stiffness; // Sertlik (0.0 - 1.0 arası genelde)

    Spring(PointMass* point1, PointMass* point2, float stiff = 1.0f) 
        : p1(point1), p2(point2), stiffness(stiff) 
    {
        // Başlangıçtaki mesafeyi "rahat uzunluk" olarak kabul et
        sf::Vector2f diff = p1->position - p2->position;
        restLength = std::sqrt(diff.x * diff.x + diff.y * diff.y);
    }

    void update() {
        sf::Vector2f diff = p1->position - p2->position;
        float dist = std::sqrt(diff.x * diff.x + diff.y * diff.y);
        
        if (dist == 0) return; // Sıfıra bölme hatasını önle

        // Yay ne kadar gerildi/sıkıştı?
        float difference = (restLength - dist) / dist;
        
        // Her iki noktayı birbirine doğru çek/it (Kütleleri eşit varsayıyoruz: 0.5)
        sf::Vector2f offset = diff * difference * 0.5f * stiffness;

        if (!p1->isPinned) p1->position += offset;
        if (!p2->isPinned) p2->position -= offset;
    }
};
