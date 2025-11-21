#ifndef GAME_H
#define GAME_H

#include <SFML/Graphics.hpp>
#include "Table.h"
#include "Cuestick.h"
#include <vector>

// ===== GAME CLASS =====
// Main game manager: handles window, game loop, event processing, physics updates, rendering
// Koordinator antara Table (meja), CueStick (pemain), dan Balls (entitas fisik)
class Game {
private:
    // ===== RENDERING =====
    sf::RenderWindow window;      // Main game window (1280x720)
    sf::Font font;
    sf::Text* infoText;           // Pointer untuk teks info/status
    sf::Text* winText;            // Pointer untuk teks pemenang
    
    // ===== GAME ENTITIES =====
    Table table;                  // Meja billiard dengan pockets dan collision
    CueStick stick;               // Cue stick player kontrol
    std::vector<Ball> balls;      // Semua bola di table (white + 15 yang lain)
    
    // ===== INITIALIZATION & MANAGEMENT =====
    // InitBalls: Setup 16 bola di formasi triangle (1 white, 7 solid, 8 striped, 1 black)
    void initBalls();
    
    // UpdateText: Update on-screen text information (untuk future UI)
    void updateText();
    
    // HandleCollisions: Placeholder untuk advanced collision handling
    void handleCollisions();

public:
    // Constructor: Initialize window dan entitas game
    Game(); 
    
    // Destructor: Cleanup pointers (infoText, winText)
    ~Game(); 
    
    // Run: Main game loop - process events -> update -> render berulang
    void run();
    
    // ProcessEvents: Handle keyboard, mouse, window events
    void processEvents();
    
    // Update: Update physics, collisions, state setiap frame
    void update();
    
    // Render: Draw semua entities ke window
    void render();
};

#endif // GAME_H