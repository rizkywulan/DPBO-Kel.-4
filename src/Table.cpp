// Table.cpp: Implementation of Table class
// Contains table initialization, rendering, and all collision detection physics

#include "Table.h"
#include <cmath>

// ===== CONSTRUCTOR =====
// Initializes table body with green surface, brown outline, and 6 pockets
Table::Table() {
    // Create main table surface: green rectangle with dimensions from Config
    body.setSize({Config::TABLE_WIDTH, Config::TABLE_HEIGHT});
    body.setPosition({Config::TABLE_X, Config::TABLE_Y});
    body.setFillColor(sf::Color(34, 139, 34));      // Dark green table color
    body.setOutlineThickness(10.f);
    body.setOutlineColor(sf::Color(139, 69, 19));   // Brown outline/cushion color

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
    pocketShape.setOrigin({Config::POCKET_RADIUS, Config::POCKET_RADIUS});  // Center origin for proper positioning
}

// ===== RENDER METHOD =====
// Draws table body and all pockets to window
void Table::render(sf::RenderWindow& window) {
    window.draw(body);  // Draw green table surface
    
    // Draw each pocket at its position
    for (const auto& pos : pockets) {
        pocketShape.setPosition(pos);
        window.draw(pocketShape);
    }
}

bool Table::checkWallCollision(Ball& ball) {
    if (!ball.sprite) return false;
    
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

void Table::checkBallCollisions(std::vector<Ball>& balls) {
    // ===== BALL-TO-BALL COLLISION DETECTION & PHYSICS =====
    // Cek tabrakan antar bola dan hitung elastic collision
    // Semua bola punya mass sama, jadi velocity ditukar sepanjang sumbu collision
    
    for (size_t i = 0; i < balls.size(); i++) {
        for (size_t j = i + 1; j < balls.size(); j++) {
            if (!balls[i].sprite || !balls[j].sprite) continue;
            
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