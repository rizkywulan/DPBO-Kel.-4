// Table.h: Billiard table class
// Manages table rendering, wall/pocket collision detection, and ball-to-ball physics

#ifndef TABLE_H
#define TABLE_H

#include <SFML/Graphics.hpp>
#include <vector>
#include "Ball.h"

// ===== TABLE CLASS =====
// Represents the billiard table with walls, pockets, and collision detection
// Handles physics for wall bounces, pocket detection, and ball collisions
class Table {
private:
    // ===== RENDERING MEMBERS =====
    sf::RectangleShape body;        // Green table surface
    std::vector<sf::Vector2f> pockets;  // Positions of 6 pockets (corners and sides)
    sf::CircleShape pocketShape;    // Black circle shape for rendering pockets
    
    // Wood border members - untuk tepi meja
    std::vector<sf::RectangleShape> woodBorders;     // Kayu di sekeliling tepi meja
    std::vector<sf::CircleShape> cornerRounds;       // Radius di corner pocket
    std::vector<sf::ConvexShape> cushions;           // Trapesium cushion antara pockets

public:
    // ===== CONSTRUCTOR =====
    // Initializes table body, pockets, and dimensions based on Config values
    Table();
    
    // ===== RENDERING =====
    // Render: Draws table body and pockets to window
    void render(sf::RenderWindow& window);
    
    // ===== COLLISION DETECTION =====
    // CheckWallCollision: Detects if ball hits table walls and bounces
    // Handles elastic collision with energy loss coefficient (0.9)
    // Returns true if collision occurred
    bool checkWallCollision(Ball& ball);
    
    // CheckPocketCollision: Detects if ball has fallen into a pocket
    // Returns true if ball is within pocket radius of any pocket position
    bool checkPocketCollision(Ball& ball);
    
    // CheckCushionCollision: Detects if ball hits cushion and bounces
    // Handles elastic collision with cushion surfaces
    // Returns true if collision occurred
    bool checkCushionCollision(Ball& ball);
    
    // CheckBallCollisions: Detects and resolves collisions between all ball pairs
    // Uses elastic collision physics for equal-mass spheres
    // Separates overlapping balls and exchanges velocity components along collision axis
    void checkBallCollisions(std::vector<Ball>& balls);
};

#endif // TABLE_H