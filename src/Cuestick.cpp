// Cuestick.cpp: Implementation of CueStick class
// Contains initialization, positioning logic, power charging, and shot calculation

#include "Cuestick.h"
#include <cmath>
#include <SFML/System.hpp>

// ===== CONSTRUCTOR =====
// Initializes cue stick shapes and power bar with styling
CueStick::CueStick() {
    // Initialize main cue stick body: long brown rectangle representing the stick
    shape.setSize({300.f, 12.f});           // Length 300 px, width 12 px
    shape.setFillColor(sf::Color(210, 180, 140));  // Tan/wood color
    shape.setOrigin({50.f, 6.f});           // Origin near tip for proper rotation

    // Initialize power bar outline: visual border showing power bar bounds
    powerBarOutline.setSize({200.f, 15.f});
    powerBarOutline.setFillColor(sf::Color::Transparent);
    powerBarOutline.setOutlineThickness(2.f);
    powerBarOutline.setOutlineColor(sf::Color::White);
    powerBarOutline.setPosition({50.f, 20.f});

    // Initialize power bar fill: green/yellow/red bar that increases with charging
    powerBarFill.setSize({0.f, 15.f});
    powerBarFill.setFillColor(sf::Color::Green);
    powerBarFill.setPosition({50.f, 20.f});

    // Initialize state
    isCharging = false;
    currentPower = 0.f;
    isActive = true;
}

// ===== SHOT CONTROL METHODS =====
// StartCharging: Begin accumulating power when player clicks
void CueStick::startCharging() {
    if (isActive) {
        isCharging = true;
        currentPower = 0.f;
    }
}

// StopCharging: Stop accumulating power when player releases click
void CueStick::stopCharging() {
    isCharging = false;
}

// ===== RELEASESHOT METHOD =====
// Calculates velocity vector based on current power and shooting angle
// Velocity is returned and applied to the white ball
sf::Vector2f CueStick::releaseShot() {
    // Scale power to velocity magnitude: more power = faster shot
    float magnitude = currentPower * 2.f;
    
    // Calculate velocity components using shooting angle (toward mouse direction)
    // shootAngleRad stores the angle calculated in update()
    sf::Vector2f velocity(
        std::cos(shootAngleRad) * magnitude,
        std::sin(shootAngleRad) * magnitude
    );
    
    // Reset power and mark stick as inactive until ball stops
    currentPower = 0.f;
    isActive = false;
    return velocity;
}

// ResetForNextShot: Reset state after white ball has stopped moving
void CueStick::resetForNextShot() {
    isActive = true;
    isCharging = false;
    currentPower = 0.f;
}

// ===== UPDATE METHOD =====
// Updates cue stick position, rotation, and power charging based on mouse and ball position
void CueStick::update(const sf::RenderWindow& window, sf::Vector2f whiteBallPos) {
    // Get current mouse position and convert to world coordinates
    sf::Vector2i mousePosInt = sf::Mouse::getPosition(window);
    sf::Vector2f mousePos = window.mapPixelToCoords(mousePosInt);

    // Calculate angle from white ball to mouse (shooting direction)
    float dx = mousePos.x - whiteBallPos.x;
    float dy = mousePos.y - whiteBallPos.y;
    float angleRad = std::atan2(dy, dx);  // Angle in radians
    
    // Store angle for use in releaseShot() - this is the direction ball will travel
    shootAngleRad = angleRad;
    
    // Position stick OPPOSITE to mouse direction (180 degrees) from the ball
    // This creates the visual effect of pulling the stick back before shooting
    float oppositeAngle = angleRad + 3.14159f;
    float distFromBall = 80.f;  // Distance to place stick away from ball
    sf::Vector2f stickBasePos = whiteBallPos + sf::Vector2f(
        std::cos(oppositeAngle) * distFromBall,
        std::sin(oppositeAngle) * distFromBall
    );
    
    // Set stick position and rotation
    shape.setPosition(stickBasePos);
    shape.setRotation(sf::radians(oppositeAngle));
    
    // ===== POWER CHARGING LOGIC =====
    // Increment power while charging, capped at MAX_POWER
    if (isCharging) {
        currentPower += Config::CHARGE_SPEED;
        if (currentPower > Config::MAX_POWER) {
            currentPower = Config::MAX_POWER;
        }
    }
    
    // ===== POWER BAR VISUAL UPDATE =====
    // Update fill width to represent current power as percentage
    float powerPercent = currentPower / Config::MAX_POWER;
    powerBarFill.setSize({200.f * powerPercent, 15.f});
    
    // Apply color gradient: Green (0%) -> Yellow (50%) -> Red (100%)
    // This gives visual feedback of power level intensity
    if (powerPercent < 0.5f) {
        // Transition from Green to Yellow (increase red component)
        float t = powerPercent * 2.f;  // Scale to 0-1 range for this segment
        int r = static_cast<int>(255 * t);
        int g = 255;
        int b = 0;
        powerBarFill.setFillColor(sf::Color(r, g, b));
    } else {
        // Transition from Yellow to Red (decrease green component)
        float t = (powerPercent - 0.5f) * 2.f;  // Scale to 0-1 range for this segment
        int r = 255;
        int g = static_cast<int>(255 * (1.f - t));
        int b = 0;
        powerBarFill.setFillColor(sf::Color(r, g, b));
    }
}

// ===== RENDER METHOD =====
// Draws cue stick and power bar to window
void CueStick::render(sf::RenderWindow& window) {
    // Draw cue stick body only if visible (hidden while ball moving)
    if (isVisible) {
        window.draw(shape);
    }
    
    // Always draw power bar outline (shows boundary)
    window.draw(powerBarOutline);
    
    // Draw filled power bar only while charging (to avoid visual clutter)
    if (isCharging) {
        window.draw(powerBarFill);
    }
}