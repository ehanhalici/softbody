#include <SFML/Graphics.hpp>
#include <optional>
#include <vector>
#include "SoftBody.hpp"
#include "PhysicsSolver.hpp"
#include "Config.hpp"

int main() {
    sf::VideoMode mode = sf::VideoMode::getDesktopMode();
    sf::RenderWindow window(mode, "Soft Body Physics - Interactive");
    window.setFramerateLimit(60);
    std::vector<SoftBody*> softbodies;
    for (int i = 0; i < 10; i++ )
    {
            SoftBody *jelly = new SoftBody;
            jelly->createCircle(100.f + (i * 200), 200.f, 100.f, 30);
            PhysicsSolver::addBody(jelly);
            softbodies.push_back(jelly);
    }


    // Mouse ile tutulan nokta
    PointMass* draggedPoint = nullptr;

    while (window.isOpen()) {
        // --- INPUT ---
        sf::Vector2i mousePixelPos = sf::Mouse::getPosition(window);
        sf::Vector2f mousePos = window.mapPixelToCoords(mousePixelPos);

        sf::Vector2f moveVector = {0.0f, 0.0f};

        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
            
            // Mouse Tıklandığında
            if (const auto* mousePress = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (mousePress->button == sf::Mouse::Button::Left) {
                    // En yakın noktayı bul ve tut
                    for (auto i : softbodies)
                    {
                        draggedPoint = i->getNearestPoint(mousePos);
                        if (draggedPoint != nullptr) break;
                    }
                    //draggedPoint = other.getNearestPoint(mousePos);
                }
            }

            // Mouse Bırakıldığında
            if (const auto* mouseRelease = event->getIf<sf::Event::MouseButtonReleased>()) {
                if (mouseRelease->button == sf::Mouse::Button::Left) {
                    // Noktayı serbest bırak
                    draggedPoint = nullptr;
                }
            }

            // Tuşların basılı olup olmadığını kontrol et
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
                moveVector.x -= Config::MOVE_SPEED;
            }
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
                moveVector.x += Config::MOVE_SPEED;
            }
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)) {
                moveVector.y -= Config::MOVE_SPEED * 100;
            }
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)) {
                moveVector.y += Config::MOVE_SPEED * 2;
            }

        }

        // --- MOUSE FİZİĞİ ---
        // Eğer bir nokta tutuyorsak, onu mouse pozisyonuna sabitle
        if (draggedPoint != nullptr) {
            draggedPoint->position = mousePos;
            // Hızlanmayı engellemek için önceki pozisyonu da yakına çekebiliriz 
            // ama Verlet'te sadece pozisyonu güncellemek "çekme" etkisi yaratır.
            draggedPoint->prevPosition = mousePos; // Hızı sıfırla (daha stabil tutuş için)
        }        

        // --- FİZİK GÜNCELLEMESİ ---
        PhysicsSolver::update(moveVector);

        // --- ÇİZİM ---
        window.clear(sf::Color::White);
        for (auto i : softbodies)
        {
            i->draw(window);
        }
        // jelly.draw(window);
        // other.draw(window);
        window.display();
    }

    return 0;
}
