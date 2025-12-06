#pragma once
#include "SoftBody.hpp"
#include "Config.hpp"
#include <vector>

class PhysicsSolver {
public:
    static void addBody(SoftBody* body);
    static void update(sf::Vector2f& moveVector);
private:
    
    static void checkBounds(SoftBody* body);
    static void checkCollision(SoftBody* body);
    static bool checkMove(SoftBody* body);    

};
