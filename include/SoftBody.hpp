#pragma once
#include <SFML/System/Vector2.hpp>
#include <vector>
#include <memory>
#include <SFML/Graphics.hpp>
#include "PointMass.hpp"
#include "Spring.hpp"

class SoftBody {
public:
    std::vector<PointMass> points;
    std::vector<Spring> springs;
    sf::Vector2f getOrigin();
    void createBox(float x, float y, int width, int height, float spacing);
    void createCircle(float centerX, float centerY, float radius, int pointsOnRim);
    
    PointMass* getNearestPoint(sf::Vector2f mousePos, float maxDist = 50.f);    
    void draw(sf::RenderWindow& window);

private:
    void addSpring(int i, int j, float stiffness = 1.0f);
};
