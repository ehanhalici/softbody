#include "SoftBody.hpp"
#include <SFML/System/Vector2.hpp>
#include <cmath> // Sin, Cos için gerekli

// Yardımcı sabit PI sayısı
const float PI = 3.14159265f;

void SoftBody::addSpring(int i, int j, float stiffness) {
    // Vector resize olursa pointerlar bozulmasın diye springleri en son ekliyoruz
    // veya bu fonksiyon sadece createBox içinde çağrılmalı.

    springs.emplace_back(&points[i], &points[j], stiffness);
}

void SoftBody::createBox(float startX, float startY, int wCount, int hCount, float spacing) {
    points.reserve(wCount * hCount); // Bellek kaymasını önlemek için yer ayır

    // 1. Noktaları Oluştur
    for (int y = 0; y < hCount; y++) {
        for (int x = 0; x < wCount; x++) {
            points.emplace_back(startX + x * spacing, startY + y * spacing);
        }
    }

    // 2. Yayları Bağla (Sağ ve Alt komşulara)
    for (int y = 0; y < hCount; y++) {
        for (int x = 0; x < wCount; x++) {
            int current = y * wCount + x;

            // Sağa bağla
            if (x < wCount - 1) addSpring(current, current + 1);
            
            // Alta bağla
            if (y < hCount - 1) addSpring(current, current + wCount);

            // Çapraz Bağlar (Cross-Bracing) - Şekil bozulmasın diye
            if (x < wCount - 1 && y < hCount - 1) {
                addSpring(current, current + wCount + 1);       // Sağ-Alt
                addSpring(current + 1, current + wCount);       // Sol-Alt
            }
        }
    }
}

void SoftBody::createCircle(float centerX, float centerY, float radius, int pointsOnRim) {
    points.clear();
    springs.clear();
    points.reserve(pointsOnRim + 1);
    // 1. MERKEZ NOKTASI (Index 0)
    // Dairenin çökmemesi için merkeze bir nokta koyuyoruz.
    points.emplace_back(centerX, centerY);

    // 2. ÇEMBER NOKTALARI (Index 1'den başlar)
    float angleStep = (2.0f * PI) / pointsOnRim;

    for (int i = 0; i < pointsOnRim; i++) {
        float angle = i * angleStep;
        float x = centerX + std::cos(angle) * radius;
        float y = centerY + std::sin(angle) * radius;
        points.emplace_back(x, y);
    }

    // 3. YAY BAĞLANTILARI
    for (int i = 0; i < pointsOnRim; i++) {
        int current = i + 1; // Merkez 0 olduğu için +1
        int next = (i + 1) % pointsOnRim + 1; // Modulo işlemi ile son noktayı ilk noktaya bağlarız (Döngü)

        // A. Çevresel Yaylar (Lastik kısmı)
        addSpring(current, next, 1.0f);

        // B. Radyal Yaylar (Jant telleri - Merkezden dışarı)
        // Merkez her zaman 0 indexlidir.
        addSpring(0, current, 0.002f);

        int nextNext;
        for (int j = 0; j<pointsOnRim; j++)
        {
            nextNext = (j) % pointsOnRim + 1;
            addSpring(current, nextNext, 0.001f); // Biraz daha gevşek olabilir

        }

    }
}

PointMass* SoftBody::getNearestPoint(sf::Vector2f mousePos, float maxDist) {
    PointMass* nearest = nullptr;
    float minDistanceSquared = maxDist * maxDist; // Karekök almaktan kaçınmak için (Optimizasyon)

    for (auto& p : points) {
        float dx = mousePos.x - p.position.x;
        float dy = mousePos.y - p.position.y;
        float distSq = dx * dx + dy * dy;

        if (distSq < minDistanceSquared) {
            minDistanceSquared = distSq;
            nearest = &p;
        }
    }
    return nearest;
}

sf::Vector2f SoftBody::getOrigin() {
    int c = 0;
    float dx, dy = 0;
    
    for (auto& p : points) {
        c += 1;
        dx += p.position.x;
        dy += p.position.y;
    }
    return sf::Vector2f(dx/c, dy/c);
}


void SoftBody::draw(sf::RenderWindow& window) {
    std::vector<sf::Vertex> lines;
    lines.reserve(springs.size() * 2); // Performans için yer ayır

    for (const auto& spring : springs) {
        lines.push_back(sf::Vertex{spring.p1->position, sf::Color::Blue});
        lines.push_back(sf::Vertex{spring.p2->position, sf::Color::Blue});
    }

    // Çizgileri çiz
    window.draw(lines.data(), lines.size(), sf::PrimitiveType::Lines);

    sf::CircleShape circle(4.f);
    circle.setOrigin({4.f, 4.f}); 

    for (int i = 0; i < points.size(); ++i) {
        if (i == 0) circle.setFillColor(sf::Color::Black);
        else circle.setFillColor(sf::Color::Red);
        
        circle.setPosition(points[i].position);
        window.draw(circle);
    }
}
