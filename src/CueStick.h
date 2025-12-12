// Cuestick.h: Cue stick class for billiard game
// Handles cue stick positioning, power charging, and shot physics
// Displays visual power bar with color gradient (green -> yellow -> red)

#ifndef CUESTICK_H
#define CUESTICK_H

#include <SFML/Graphics.hpp>
#include "Config.h"

// ===== CUESTICK CLASS =====
// Represents the cue stick used to strike the white ball
// Manages visual representation, power charging mechanics, and shot velocity calculation
class CueStick {
private:
    // ===== RENDERING MEMBERS =====
    sf::RectangleShape shape;           // Main cue stick body (brown stick shape)
    sf::RectangleShape powerBarOutline;  // White outline border for power bar
    sf::RectangleShape powerBarFill;     // Green/yellow/red fill bar showing current power
    
    // ===== STATE MEMBERS =====
    bool isCharging;         // True when player is holding mouse button (charging shot)
    float currentPower;      // Current power value (0.0 to MAX_POWER)
    bool isActive;           // True if ready for next shot; false after shooting
    bool isVisible = true;   // True if cue stick should be rendered on screen
    float shootAngleRad = 0.f;  // Store angle in radians for shooting direction (toward mouse)

public:
    // ===== CONSTRUCTOR =====
    // Initializes cue stick with default properties and power bar styling
    CueStick();
    
    // ===== PUBLIC METHODS =====
    // Update: Repositions cue stick based on mouse position relative to white ball
    // Updates power charging and visual feedback (power bar color gradient)
    void update(const sf::RenderWindow& window, sf::Vector2f whiteBallPos = {0, 0});
    
    // Render: Draws cue stick body and power bar to window
    void render(sf::RenderWindow& window);
    
    // ===== SHOT CONTROL =====
    // StartCharging: Begin accumulating power when player clicks
    void startCharging();
    
    // StopCharging: Stop accumulating power when player releases click
    void stopCharging();
    
    // ReleaseShot: Calculate and return velocity vector based on current power and angle
    // Returns velocity to be applied to white ball
    sf::Vector2f releaseShot();
    
    // ResetForNextShot: Reset state after ball stops moving
    void resetForNextShot();
    
    // ===== STATE QUERIES =====
    // IsReadyToShoot: Returns true if not currently charging (ready for next shot)
    bool isReadyToShoot() const { return !isCharging; }
    
    // SetVisible: Control whether cue stick is rendered (hidden when ball moving)
    void setVisible(bool visible) { isVisible = visible; }
};

#endif // CUESTICK_H