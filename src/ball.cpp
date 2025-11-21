// Ball.cpp: Implementation of Ball class
// Contains texture loading, sprite initialization, physics updates, and rendering

#include "Ball.h"
#include <SFML/Graphics.hpp>
#include <iostream> 
#include <cmath>
#include <string>

// ===== CONSTRUCTOR =====
// Creates a ball at position (x,y) and loads texture from assets/textures/
Ball::Ball(float x, float y, const std::string& filename, bool white, bool black, bool striped) {
    
    // Load texture from assets/textures/ directory
    std::string fullPath = "../assets/textures/" + filename;
    
    // Attempt to load texture; log success or failure
    if (!texture.loadFromFile(fullPath)) {
        std::cerr << "ERROR: Failed to load texture: " << fullPath << std::endl;
    } else {
        std::cout << "Loaded texture: " << filename << std::endl;
    }
    
    // Allocate sprite with loaded texture
    sprite = new sf::Sprite(texture);
    
    // Scale sprite to match ball radius (2 * radius = diameter)
    // Scale factor = (desired diameter) / (texture width)
    float scaleFactor = (Config::BALL_RADIUS * 2.f) / texture.getSize().x;
    sprite->setScale({scaleFactor, scaleFactor});  // Aggregate initialization for consistency
    
    // Set origin to center of sprite for proper rotation and positioning
    sprite->setOrigin({texture.getSize().x / 2.f, texture.getSize().y / 2.f});
    
    // Set initial position
    sprite->setPosition({x, y});
    
    // Initialize velocity to zero (ball starts at rest)
    velocity = {0.f, 0.f};
    
    // Set ball type flags
    isWhite = white;
    isBlack = black;
    isStriped = striped; 
}

// ===== DESTRUCTOR =====
// Cleans up dynamically allocated sprite
Ball::~Ball() {
    if (sprite) delete sprite;
}

// ===== UPDATE METHOD =====
// Applies friction to velocity and updates sprite position
void Ball::update() {
    // Apply friction: reduce velocity each frame by friction coefficient
    // Config::FRICTION = 0.985 means 1.5% energy loss per frame (realistic ball deceleration)
    velocity = velocity * Config::FRICTION;
    
    // Update sprite position based on velocity
    // velocity is in pixels per frame; adds motion to current position
    if (sprite) {
        sf::Vector2f currentPos = sprite->getPosition();
        currentPos += velocity;
        sprite->setPosition(currentPos);
    }
}

// ===== RENDER METHOD =====
// Draws sprite to window
void Ball::render(sf::RenderWindow& window) {
    if (sprite) window.draw(*sprite);
}

// ===== ISMOVING METHOD =====
// Checks if ball is still moving by examining velocity magnitude
// Returns true if velocity squared > 0.5 (velocity magnitude > ~0.71)
bool Ball::isMoving() const { 
    return (velocity.x * velocity.x + velocity.y * velocity.y) > 0.5f;
}