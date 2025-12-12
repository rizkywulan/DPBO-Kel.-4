// Table.cpp: Implementation of Table class
// Contains table initialization, rendering, and all collision detection physics

#include "Table.h"
#include <cmath>
#include <algorithm>

// ===== CONSTRUCTOR =====
// Initializes table body with green surface, brown outline, and 6 pockets
Table::Table() {
    // Create main table surface: green rectangle with dimensions from Config
    body.setSize({Config::TABLE_WIDTH, Config::TABLE_HEIGHT});
    body.setPosition({Config::TABLE_X, Config::TABLE_Y});
    body.setFillColor(sf::Color(34, 139, 34));      // Dark green table color
    body.setOutlineThickness(0.f);  // No outline, kita buat wood border manual

    // Define 6 pocket positions: 4 corners + 2 midpoints on long sides
    pockets = {
        {Config::TABLE_X, Config::TABLE_Y},                                    // Top-left corner
        {Config::TABLE_X + Config::TABLE_WIDTH, Config::TABLE_Y},              // Top-right corner
        {Config::TABLE_X + Config::TABLE_WIDTH / 2.f, Config::TABLE_Y},        // Top-center
        {Config::TABLE_X, Config::TABLE_Y + Config::TABLE_HEIGHT},             // Bottom-left corner
        {Config::TABLE_X + Config::TABLE_WIDTH, Config::TABLE_Y + Config::TABLE_HEIGHT},  // Bottom-right corner
        {Config::TABLE_X + Config::TABLE_WIDTH / 2.f, Config::TABLE_Y + Config::TABLE_HEIGHT}  // Bottom-center
    };

    // Configure pocket rendering: black circles at each pocket position
    pocketShape.setRadius(Config::POCKET_RADIUS);
    pocketShape.setFillColor(sf::Color::Black);
    pocketShape.setOrigin({Config::POCKET_RADIUS, Config::POCKET_RADIUS});  // Center origin

    // ===== SETUP WOOD BORDERS (KAYU) =====
    // Border thickness untuk kayu
    float woodThickness = 25.f * Config::GAME_SCALE;
    sf::Color woodColor(139, 69, 19);  // Brown wood color
    
    // Top border
    sf::RectangleShape topWood({Config::TABLE_WIDTH, woodThickness});
    topWood.setPosition({Config::TABLE_X, Config::TABLE_Y - woodThickness});
    topWood.setFillColor(woodColor);
    woodBorders.push_back(topWood);
    
    // Bottom border
    sf::RectangleShape bottomWood({Config::TABLE_WIDTH, woodThickness});
    bottomWood.setPosition({Config::TABLE_X, Config::TABLE_Y + Config::TABLE_HEIGHT});
    bottomWood.setFillColor(woodColor);
    woodBorders.push_back(bottomWood);
    
    // Left border
    sf::RectangleShape leftWood({woodThickness, Config::TABLE_HEIGHT});
    leftWood.setPosition({Config::TABLE_X - woodThickness, Config::TABLE_Y});
    leftWood.setFillColor(woodColor);
    woodBorders.push_back(leftWood);
    
    // Right border
    sf::RectangleShape rightWood({woodThickness, Config::TABLE_HEIGHT});
    rightWood.setPosition({Config::TABLE_X + Config::TABLE_WIDTH, Config::TABLE_Y});
    rightWood.setFillColor(woodColor);
    woodBorders.push_back(rightWood);

    // ===== SETUP CORNER ROUNDED (RADIUS DI CORNER POCKET) =====
    // Setiap corner pocket memiliki radius/curve
    float cornerRadius = 8.f * Config::GAME_SCALE;
    sf::Color cornerColor(50, 25, 10);  // Dark brown
    
    // 4 corner circles (di belakang/ujung tiap pocket corner)
    std::vector<sf::Vector2f> cornerPositions = {
        {Config::TABLE_X, Config::TABLE_Y},
        {Config::TABLE_X + Config::TABLE_WIDTH, Config::TABLE_Y},
        {Config::TABLE_X, Config::TABLE_Y + Config::TABLE_HEIGHT},
        {Config::TABLE_X + Config::TABLE_WIDTH, Config::TABLE_Y + Config::TABLE_HEIGHT}
    };
    
    for (const auto& cornerPos : cornerPositions) {
        sf::CircleShape corner(cornerRadius);
        corner.setFillColor(cornerColor);
        corner.setOrigin({cornerRadius, cornerRadius});
        corner.setPosition(cornerPos);
        cornerRounds.push_back(corner);
    }

    // ===== SETUP CUSHIONS (TRAPESIUM) =====
    // Cushion antara pocket holes - DI DALAM AREA HIJAU (game area) untuk menjadi wall baru
    float cushionHeight = 20.f * Config::GAME_SCALE;
    
    // ===== TOP CUSHIONS =====
    // Top-left cushion (dari top-left pocket hingga hampir top-center)
    sf::ConvexShape topLeftCushion(4);
    float topLeftStart = Config::TABLE_X + 55.f * Config::GAME_SCALE;  // Ganti 60.f jadi 80.f
    float topCenterX = Config::TABLE_X + Config::TABLE_WIDTH / 2.f;     // Posisi center pocket
    float topLeftEnd = topCenterX - 30.f * Config::GAME_SCALE;          // Ganti 60.f jadi 80.f
    float topY = Config::TABLE_Y;
    topLeftCushion.setPoint(0, {topLeftStart - 20.f, topY});                       // Outer top-left (di tepi table, tipis)
    topLeftCushion.setPoint(1, {topLeftEnd + 5.f, topY});                         // Outer top-right (di tepi table, tipis)
    topLeftCushion.setPoint(2, {topLeftEnd, topY + cushionHeight});               // Inner bottom-right (lebar, masuk ke dalam)
    topLeftCushion.setPoint(3, {topLeftStart, topY + cushionHeight});             // Inner bottom-left (lebar, masuk ke dalam)
    topLeftCushion.setFillColor(sf::Color(0, 200, 100));  // Hijau terang
    cushions.push_back(topLeftCushion);
    
    // Top-right cushion (dari hampir top-center hingga top-right pocket)
    sf::ConvexShape topRightCushion(4);
    float topRightStart = topCenterX + 30.f * Config::GAME_SCALE;       // Samakan dengan topLeftEnd (30.f)
    float topRightEnd = Config::TABLE_X + Config::TABLE_WIDTH - 55.f * Config::GAME_SCALE;  // Samakan dengan topLeftStart (55.f)
    topRightCushion.setPoint(0, {topRightStart - 5.f, topY});                     // Outer top-left (di tepi table, tipis)
    topRightCushion.setPoint(1, {topRightEnd + 20.f, topY});                      // Outer top-right (di tepi table, tipis)
    topRightCushion.setPoint(2, {topRightEnd, topY + cushionHeight});             // Inner bottom-right (lebar, masuk ke dalam)
    topRightCushion.setPoint(3, {topRightStart, topY + cushionHeight});           // Inner bottom-left (lebar, masuk ke dalam)
    topRightCushion.setFillColor(sf::Color(0, 200, 100));  // Hijau terang
    cushions.push_back(topRightCushion);
    
    // ===== BOTTOM CUSHIONS =====
    float botY = Config::TABLE_Y + Config::TABLE_HEIGHT;
    
    // Bottom-left cushion
    sf::ConvexShape botLeftCushion(4);
    botLeftCushion.setPoint(0, {topLeftStart, botY - cushionHeight});            // Inner top-left (lebar, masuk ke dalam)
    botLeftCushion.setPoint(1, {topLeftEnd, botY - cushionHeight});              // Inner top-right (lebar, masuk ke dalam)
    botLeftCushion.setPoint(2, {topLeftEnd + 5.f, botY});                        // Outer bottom-right (di tepi table, tipis)
    botLeftCushion.setPoint(3, {topLeftStart - 20.f, botY});                     // Outer bottom-left (di tepi table, tipis) - Lancip
    botLeftCushion.setFillColor(sf::Color(0, 200, 100));  // Hijau terang
    cushions.push_back(botLeftCushion);
    
    // Bottom-right cushion
    sf::ConvexShape botRightCushion(4);
    botRightCushion.setPoint(0, {topRightStart, botY - cushionHeight});          // Inner top-left (lebar, masuk ke dalam)
    botRightCushion.setPoint(1, {topRightEnd, botY - cushionHeight});            // Inner top-right (lebar, masuk ke dalam)
    botRightCushion.setPoint(2, {topRightEnd + 20.f, botY});                     // Outer bottom-right (di tepi table, tipis) - Lancip
    botRightCushion.setPoint(3, {topRightStart - 5.f, botY});                    // Outer bottom-left (di tepi table, tipis)
    botRightCushion.setFillColor(sf::Color(0, 200, 100));  // Hijau terang
    cushions.push_back(botRightCushion);
    
    // ===== LEFT CUSHION (TRAPESIUM PANJANG) =====
    float leftX = Config::TABLE_X;
    float topLeftY = Config::TABLE_Y + 25.f * Config::GAME_SCALE;       // Dekat corner top-left
    float bottomLeftY = Config::TABLE_Y + Config::TABLE_HEIGHT - 25.f * Config::GAME_SCALE;  // Dekat corner bottom-left
    
    sf::ConvexShape leftCushion(4);
    leftCushion.setPoint(0, {leftX, topLeftY});                          // Outer top-left (tipis, di tepi)
    leftCushion.setPoint(1, {leftX, bottomLeftY});                       // Outer bottom-left (tipis, di tepi)
    leftCushion.setPoint(2, {leftX + cushionHeight, bottomLeftY - 20.f}); // Inner bottom-right (lebar, masuk) - Lancip
    leftCushion.setPoint(3, {leftX + cushionHeight, topLeftY + 20.f});    // Inner top-right (lebar, masuk) - Lancip
    leftCushion.setFillColor(sf::Color(0, 200, 100));  // Hijau terang
    cushions.push_back(leftCushion);
    
    // ===== RIGHT CUSHION (TRAPESIUM PANJANG) =====
    float rightX = Config::TABLE_X + Config::TABLE_WIDTH;
    
    sf::ConvexShape rightCushion(4);
    rightCushion.setPoint(0, {rightX, topLeftY});                           // Outer top-right (tipis, di tepi)
    rightCushion.setPoint(1, {rightX, bottomLeftY});                        // Outer bottom-right (tipis, di tepi)
    rightCushion.setPoint(2, {rightX - cushionHeight, bottomLeftY - 20.f}); // Inner bottom-left (lebar, masuk) - Lancip
    rightCushion.setPoint(3, {rightX - cushionHeight, topLeftY + 20.f});    // Inner top-left (lebar, masuk) - Lancip
    rightCushion.setFillColor(sf::Color(0, 200, 100));  // Hijau terang
    cushions.push_back(rightCushion);
}

// ===== RENDER METHOD =====
// Draws table body and all pockets to window
void Table::render(sf::RenderWindow& window) {
    // Draw wood borders
    for (auto& wood : woodBorders) {
        window.draw(wood);
    }
    
    // Draw main table surface
    window.draw(body);
    
    // Draw cushions
    for (auto& cushion : cushions) {
        window.draw(cushion);
    }
    
    // Draw corner rounded edges
    for (auto& corner : cornerRounds) {
        window.draw(corner);
    }
    
    // Draw pocket holes
    for (const auto& pos : pockets) {
        pocketShape.setPosition(pos);
        window.draw(pocketShape);
    }
}

bool Table::checkWallCollision(Ball& ball) {
    if (!ball.sprite || !ball.isActive) return false;  // Skip if ball not active
    
    sf::Vector2f pos = ball.sprite->getPosition();
    float radius = Config::BALL_RADIUS;
    
    // Left wall
    if (pos.x - radius < Config::TABLE_X) {
        ball.sprite->setPosition({Config::TABLE_X + radius, pos.y});
        ball.velocity.x = -ball.velocity.x * 0.9f; // Bounce with energy loss
        return true;
    }
    
    // Right wall
    if (pos.x + radius > Config::TABLE_X + Config::TABLE_WIDTH) {
        ball.sprite->setPosition({Config::TABLE_X + Config::TABLE_WIDTH - radius, pos.y});
        ball.velocity.x = -ball.velocity.x * 0.9f;
        return true;
    }
    
    // Top wall
    if (pos.y - radius < Config::TABLE_Y) {
        ball.sprite->setPosition({pos.x, Config::TABLE_Y + radius});
        ball.velocity.y = -ball.velocity.y * 0.9f;
        return true;
    }
    
    // Bottom wall
    if (pos.y + radius > Config::TABLE_Y + Config::TABLE_HEIGHT) {
        ball.sprite->setPosition({pos.x, Config::TABLE_Y + Config::TABLE_HEIGHT - radius});
        ball.velocity.y = -ball.velocity.y * 0.9f;
        return true;
    }
    
    return false;
}

bool Table::checkPocketCollision(Ball& ball) {
    if (!ball.sprite) return false;
    
    sf::Vector2f ballPos = ball.sprite->getPosition();
    float pocketCheckRadius = Config::POCKET_RADIUS + Config::BALL_RADIUS;
    
    for (const auto& pocketPos : pockets) {
        float dx = ballPos.x - pocketPos.x;
        float dy = ballPos.y - pocketPos.y;
        float distSq = dx * dx + dy * dy;
        
        if (distSq < pocketCheckRadius * pocketCheckRadius) {
            return true; // Ball fell into pocket
        }
    }
    return false;
}

bool Table::checkCushionCollision(Ball& ball) {
    if (!ball.sprite) return false;
    
    sf::Vector2f ballPos = ball.sprite->getPosition();
    float radius = Config::BALL_RADIUS;
    bool collision = false;
    
    // Check collision dengan setiap cushion trapesium
    for (auto& cushion : cushions) {
        // Dapatkan 4 titik dari cushion
        sf::Vector2f p0 = cushion.getTransform().transformPoint(cushion.getPoint(0));
        sf::Vector2f p1 = cushion.getTransform().transformPoint(cushion.getPoint(1));
        sf::Vector2f p2 = cushion.getTransform().transformPoint(cushion.getPoint(2));
        sf::Vector2f p3 = cushion.getTransform().transformPoint(cushion.getPoint(3));
        
        // Check collision dengan setiap edge dari cushion (4 garis)
        std::vector<std::pair<sf::Vector2f, sf::Vector2f>> edges = {
            {p0, p1}, {p1, p2}, {p2, p3}, {p3, p0}
        };
        
        for (const auto& edge : edges) {
            sf::Vector2f edgeStart = edge.first;
            sf::Vector2f edgeEnd = edge.second;
            
            // Hitung titik terdekat di garis edge ke ball center
            sf::Vector2f edgeVec = edgeEnd - edgeStart;
            sf::Vector2f ballVec = ballPos - edgeStart;
            float edgeLenSq = edgeVec.x * edgeVec.x + edgeVec.y * edgeVec.y;
            
            if (edgeLenSq > 0.001f) {
                float t = (ballVec.x * edgeVec.x + ballVec.y * edgeVec.y) / edgeLenSq;
                t = std::max(0.f, std::min(1.f, t));
                
                sf::Vector2f closestPoint = edgeStart + sf::Vector2f(edgeVec.x * t, edgeVec.y * t);
                sf::Vector2f diff = ballPos - closestPoint;
                float distSq = diff.x * diff.x + diff.y * diff.y;
                
                // Jika ball menyentuh edge
                if (distSq < radius * radius && distSq > 0.001f) {
                    float dist = std::sqrt(distSq);
                    
                    // Normal vector (arah bounce)
                    sf::Vector2f normal = diff / dist;
                    
                    // Push ball out of collision
                    float overlap = radius - dist;
                    ball.sprite->setPosition(ballPos + normal * overlap);
                    
                    // Bounce: reflect velocity along normal
                    float dotProduct = ball.velocity.x * normal.x + ball.velocity.y * normal.y;
                    if (dotProduct < 0.f) {  // Ball moving towards cushion
                        ball.velocity.x = (ball.velocity.x - 2.f * dotProduct * normal.x) * 0.9f;
                        ball.velocity.y = (ball.velocity.y - 2.f * dotProduct * normal.y) * 0.9f;
                        collision = true;
                    }
                }
            }
        }
    }
    
    return collision;
}

void Table::checkBallCollisions(std::vector<Ball>& balls) {
    // ===== BALL-TO-BALL COLLISION DETECTION & PHYSICS =====
    // Cek tabrakan antar bola dan hitung elastic collision
    // Semua bola punya mass sama, jadi velocity ditukar sepanjang sumbu collision
    
    for (size_t i = 0; i < balls.size(); i++) {
        for (size_t j = i + 1; j < balls.size(); j++) {
            if (!balls[i].sprite || !balls[j].sprite || !balls[i].isActive || !balls[j].isActive) continue;  // Skip if not active
            
            // ===== DETEKSI COLLISION =====
            sf::Vector2f pos1 = balls[i].sprite->getPosition();
            sf::Vector2f pos2 = balls[j].sprite->getPosition();
            
            float dx = pos2.x - pos1.x;
            float dy = pos2.y - pos1.y;
            float distSq = dx * dx + dy * dy;
            
            float minDist = Config::BALL_RADIUS * 2.f;  // Jarak minimum (diameter bola)
            
            // Check if balls collide (jarak < diameter)
            if (distSq < minDist * minDist && distSq > 0.001f) {
                float dist = std::sqrt(distSq);
                
                // ===== COLLISION NORMAL & SEPARATION =====
                // Normalize collision vector (arah dari ball i ke ball j)
                float nx = dx / dist;
                float ny = dy / dist;
                
                // Pisahkan bola agar tidak overlap di frame berikutnya
                float overlap = minDist - dist;
                float separationX = nx * overlap * 0.5f;
                float separationY = ny * overlap * 0.5f;
                
                balls[i].sprite->setPosition({pos1.x - separationX, pos1.y - separationY});
                balls[j].sprite->setPosition({pos2.x + separationX, pos2.y + separationY});
                
                // ===== VELOCITY CALCULATION =====
                // Ambil velocity saat ini
                float v1x = balls[i].velocity.x;
                float v1y = balls[i].velocity.y;
                float v2x = balls[j].velocity.x;
                float v2y = balls[j].velocity.y;
                
                // Project velocity ke collision normal (dot product)
                float v1_normal = v1x * nx + v1y * ny;
                float v2_normal = v2x * nx + v2y * ny;
                
                // Cek apakah bola bergerak saling mendekat (jika tidak, skip collision)
                if (v1_normal - v2_normal <= 0) continue;  // Sudah terpisah atau parallel
                
                // ===== ELASTIC COLLISION (EQUAL MASS) =====
                // Untuk equal mass spheres, tukar velocity components sepanjang normal axis
                // Tangent components tetap sama
                
                // Tangent axis (perpendicular ke normal)
                float tx = -ny;
                float ty = nx;
                
                // Project velocity ke tangent
                float v1_tangent = v1x * tx + v1y * ty;
                float v2_tangent = v2x * tx + v2y * ty;
                
                // SWAP normal components (collision)
                float v1_new_normal = v2_normal;
                float v2_new_normal = v1_normal;
                
                // Reconstruct velocities dengan normal dan tangent baru
                balls[i].velocity.x = v1_new_normal * nx + v1_tangent * tx;
                balls[i].velocity.y = v1_new_normal * ny + v1_tangent * ty;
                balls[j].velocity.x = v2_new_normal * nx + v2_tangent * tx;
                balls[j].velocity.y = v2_new_normal * ny + v2_tangent * ty;
            }
        }
    }
}