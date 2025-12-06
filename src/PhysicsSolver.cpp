#include "PhysicsSolver.hpp"
#include "Config.hpp"
#include <SFML/System/Vector2.hpp>
#include <cmath> // std::sqrt için

static std::vector<SoftBody*> bodyList;

void PhysicsSolver::addBody(SoftBody* body){        
    bodyList.push_back(body);
}

void PhysicsSolver::update(sf::Vector2f& moveVector) {
    for (auto*body : bodyList)
    {
                // 1. Kuvvetleri Uygula (Yerçekimi)
        for (auto& p : body->points) {
            if (!p.isPinned) {
                if (checkMove(body)){
                    p.acceleration += moveVector;
                }
                p.acceleration += sf::Vector2f(0.f, Config::GRAVITY);
            }
        }

        // 2. Verlet Entegrasyonu (Hareket)
        for (auto& p : body->points) {
            p.update(Config::TIME_STEP, Config::FRICTION);
        }

        // 3. Kısıtlamaları Çöz (Yaylar) - 5 Kere tekrarla (Daha sert jöle)
        for (int i = 0; i < 5; i++) {
            for (auto& s : body->springs) {
                s.update();
            }
            // 4. Sınır Kontrolü (Bounds) - Her iterasyonda kontrol etmek daha stabildir
            checkBounds(body);
            checkCollision(body);
        }

    }
}


void PhysicsSolver::checkBounds(SoftBody* body) {
    for (auto& p : body->points) {
        // Zemin Kontrolü
        if (p.position.y > Config::WINDOW_HEIGHT) {
            p.position.y = Config::WINDOW_HEIGHT;
            // Basit sürtünme/sekme efekti için eski pozisyonu güncellemiyoruz, 
            // böylece enerji kaybı simüle ediliyor.
            float valX = p.position.x - p.prevPosition.x;
            p.prevPosition.y = p.position.y + (p.position.y - p.prevPosition.y) * Config::BOUNCE_DAMPING; 
            p.prevPosition.x = p.position.x - valX * Config::FRICTION; // Zemin sürtünmesi
        }

        // Duvarlar (İsteğe bağlı)
        if (p.position.x < 0) {
            p.position.x = 0;
            p.prevPosition.x = p.position.x + (p.position.x - p.prevPosition.x) * Config::BOUNCE_DAMPING;
        }
        if (p.position.x > Config::WINDOW_WIDTH){
            p.position.x = Config::WINDOW_WIDTH;
            p.prevPosition.x = p.position.x + (p.position.x - p.prevPosition.x) * Config::BOUNCE_DAMPING;
        }
    }
}


// void PhysicsSolver::checkCollision(SoftBody* body){
//     sf::Vector2f origin = body->getOrigin();
    
//     for (auto &otherBody : bodyList)
//     {
//         if (otherBody == body)continue;

//         for (auto& p1: body->points){
//             sf::Vector2f internal = origin - p1.position;
//             int internal_len = (internal.x * internal.x) + (internal.y * internal.y);
//             for (auto& p2: otherBody->points){
//                 sf::Vector2f external = origin - p2.position;
//                 int external_len = (external.x * external.x) + (external.y * external.y);
//                 int diff = internal_len - external_len;
                
//                 if ( diff > 0)
//                 {
//                     float dist = std::sqrt(diff);
//                     float normal = diff / dist;
//                     sf::Vector2f penetration = p1.position - sf::Vector2f(dist, dist);

                    
//                     // sf::Vector2f tmp = p1.position - p1.prevPosition;
//                     // p1.position = p1.prevPosition;
//                     // p1.prevPosition += tmp/normal;

//                     sf::Vector2f tmp = p1.position;
//                     p1.position = p2.position;
//                     p2.position = tmp;

//                     tmp = p1.position - p1.prevPosition;
//                     p1.prevPosition += tmp;

//                     tmp = p2.position - p2.prevPosition;
//                     p2.prevPosition += tmp;

                    
//                     //p1.prevPosition.x = p1.position.x + (p1.position.x - p1.prevPosition.x) * Config::BOUNCE_DAMPING;
//                     //p2.prevPosition.y = p2.position.y + (p2.position.y - p2.prevPosition.y) * Config::BOUNCE_DAMPING;
//                     //p2.position.x = p2.prevPosition.x;
//                     //p2.position.y = p2.prevPosition.y;
                       
                    
//                 }
//             }
//         }
        
//     }
// }

void PhysicsSolver::checkCollision(SoftBody* body) {
    sf::Vector2f origin = body->getOrigin();

    for (auto& otherBody : bodyList) {
        if (otherBody == body) continue;

        // Simetri için iki yönlü kontrol:
        // 1. Body -> OtherBody'nin içine girmiş mi?
        // 2. OtherBody -> Body'nin içine girmiş mi?
        // Bu yüzden bu mantığı bir lambda veya fonksiyon olarak düşün, iki kez çağıracağız.
        
        // --- BLOK 1: OtherBody noktaları, Body'nin (Origin) içine girmiş mi? ---
        for (auto& p2 : otherBody->points) { // p2: Misafir (Diğer cisim)
            
            // 1. Body üzerinde p2'ye EN YAKIN olan noktayı (p1) bul.
            // Bu, p2'nin temas ettiği yüzeyi temsil eder.
            PointMass* nearestP1 = nullptr;
            float minDistanceSq = 10000000.0f;

            for (auto& p : body->points) {
                float dx = p2.position.x - p.position.x;
                float dy = p2.position.y - p.position.y;
                float dSq = dx*dx + dy*dy;
                if (dSq < minDistanceSq) {
                    minDistanceSq = dSq;
                    nearestP1 = &p;
                }
            }

            if (nearestP1 != nullptr) {
                // 2. Mesafeleri Karşılaştır (Orijine göre)
                // distHost: Body'nin yüzeyinin merkeze uzaklığı (Sınır çizgisi)
                sf::Vector2f vecHost = nearestP1->position - origin;
                float distHostSq = vecHost.x*vecHost.x + vecHost.y*vecHost.y;

                // distIntruder: Diğer cismin noktasının merkeze uzaklığı
                sf::Vector2f vecIntruder = p2.position - origin;
                float distIntruderSq = vecIntruder.x*vecIntruder.x + vecIntruder.y*vecIntruder.y;

                // EĞER misafir nokta (p2), ev sahibi noktadan (p1) daha merkeze yakınsa,
                // VE aralarındaki mesafe makul bir seviyedeyse (yanlış eşleşmeyi önlemek için)
                // ÇARPIŞMA VAR DEMEKTİR.
                
                // (Buradaki minDistanceSq kontrolü, cismin arka tarafındaki noktalarla
                // etkileşime girmemesi içindir. Sabit bir radius değil, dinamik bir filtredir)
                if (distIntruderSq < distHostSq && minDistanceSq < 2500.0f) { // 50x50 gibi bir alan
                    
                    float distHost = std::sqrt(distHostSq);
                    float distIntruder = std::sqrt(distIntruderSq);
                    
                    // Penetration: Ne kadar içeri girmiş?
                    float penetration = distHost - distIntruder;
                    
                    // İtme Yönü: Merkezden dışarı doğru
                    sf::Vector2f normal = vecIntruder / distIntruder;

                    // Tepki (Response)
                    sf::Vector2f correction = normal * (penetration * 0.5f);
                    
                    // Misafiri dışarı it
                    p2.position += correction;
                    p2.prevPosition += correction; // Hız patlamasını engellemek için

                    // Ev sahibini içeri it (Etki-Tepki)
                    nearestP1->position -= correction;
                    nearestP1->prevPosition -= correction;
                }
            }
        }
    }
}



bool PhysicsSolver::checkMove(SoftBody* body) {
    for (auto& p : body->points){
        //p.positio.yn.y <= 0 || p.position.x >= Config::WINDOW_WIDTH || 
        if (p.position.y >= Config::WINDOW_HEIGHT - 1.0f || p.position.y <= 0) {
            return true;
        }
    }
    return false;
}
    
