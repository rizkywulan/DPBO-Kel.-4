// Ball.h: Ball entity class for billiard game
// Handles sprite rendering, physics with velocity/friction, and collision detection
// Each ball tracks its position, type (white/black/striped), and movement state

#ifndef BALL_H
#define BALL_H

#include <SFML/Graphics.hpp>
#include "Config.h"

// ===== BALL CLASS =====
// Represents a billiard ball with texture-based sprite and physics properties
class Ball {
private:
    sf::Texture texture;  // Texture loaded from assets/textures/
    
public:
    // Member variables for physics and rendering
    sf::Sprite* sprite;      // Pointer to sprite (dynamic allocation to avoid default constructor issues)
    sf::Vector2f velocity;   // Current velocity vector (pixels per frame)
    bool isWhite;            // True if this is the cue ball (white ball)
    bool isBlack;            // True if this is the black 8-ball
    bool isStriped;          // True if this ball has stripes (vs solid color)
    bool isPocketed;         // True if ball has been pocketed (prevent double scoring)
    bool isActive;           // True if ball should be rendered and collide (false=pocketed)

    // ===== CONSTRUCTORS & DESTRUCTORS =====
    // Constructor: Creates ball at position (x,y) with texture from filename
    // Parameters: x,y position; filename from assets/textures/; type flags (white/black/striped)
    Ball(float x, float y, const std::string& filename, bool white = false, bool black = false, bool striped = false);
    
    // Destructor: Cleans up dynamically allocated sprite
    ~Ball();
    // ===== MOVE SEMANTICS =====
    // Move constructor: Transfers ownership of resources without copying
    Ball(Ball&& other) noexcept : texture(std::move(other.texture)), sprite(other.sprite), 
                                   velocity(other.velocity), isWhite(other.isWhite), 
                                   isBlack(other.isBlack), isStriped(other.isStriped),
                                   isPocketed(other.isPocketed), isActive(other.isActive) {
        other.sprite = nullptr;  // Prevent double deletion
    }
    
    // Move assignment operator: Transfers ownership and prevents double deletion
    Ball& operator=(Ball&& other) noexcept {
        if (this != &other) {
            if (sprite) delete sprite;  // Clean up existing sprite
            texture = std::move(other.texture);
            sprite = other.sprite;
            velocity = other.velocity;
            isWhite = other.isWhite;
            isBlack = other.isBlack;
            isStriped = other.isStriped;
            isPocketed = other.isPocketed;
            isActive = other.isActive;
            other.sprite = nullptr;  // Prevent double deletion
        }
        return *this;
    }
    
    // Delete copy operations (prevent resource duplication)
    Ball(const Ball&) = delete;
    Ball& operator=(const Ball&) = delete;

    // ===== PHYSICS & RENDERING METHODS =====
    // Update: Apply friction and update sprite position based on velocity
    void update();
    
    // Render: Draw sprite to window
    void render(sf::RenderWindow& window);
    
    // ===== UTILITY METHODS =====
    // IsMoving: Check if ball is still in motion (velocity magnitude > threshold)
    // Returns true if ball velocity is significant enough to continue moving
    bool isMoving() const;
};

#endif // BALL_H