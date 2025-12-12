#ifndef GAME_H
#define GAME_H

#include <SFML/Graphics.hpp>
#include "Table.h"
#include "CueStick.h"
#include <vector>

// ===== GAME CLASS =====
// Main game manager: handles window, game loop, event processing, physics updates, rendering
// Koordinator antara Table (meja), CueStick (pemain), dan Balls (entitas fisik)
class Game {
private:
    // ===== RENDERING =====
    sf::RenderWindow* window;     // Pointer ke window yang dibuat di main
    sf::Font font;
    sf::Text* infoText;           // Pointer untuk teks info/status (score display)
    
    // ===== GAME ENTITIES =====
    Table table;                  // Meja billiard dengan pockets dan collision
    CueStick stick;               // Cue stick player kontrol
    std::vector<Ball> balls;      // Semua bola di table (white + 15 yang lain)
    
    // ===== SCORING & GAME STATE =====
    int score;                    // Total kemenangan (WIN counter) - hanya +1 saat WIN
    int roundScore;               // Poin dalam round saat ini (jumlah bola masuk)
    bool gameOver;                // Apakah permainan selesai?
    bool playerWon;               // true = menang, false = kalah
    bool blackBallPocketed;       // Apakah bola 8-ball sudah masuk?
    
    // ===== INITIALIZATION & MANAGEMENT =====
    // InitBalls: Setup 16 bola di formasi triangle (1 white, 7 solid, 8 striped, 1 black)
    void initBalls();
    
    // ResetRound: Reset round-specific variables untuk permainan baru
    void resetRound();
    
    // UpdateText: Update on-screen text information (untuk future UI)
    void updateText();
    
    // HandleCollisions: Placeholder untuk advanced collision handling
    void handleCollisions();

public:
    // Constructor: Initialize window dan entitas game
    Game(sf::RenderWindow* win = nullptr); 
    
    // Destructor: Cleanup pointers (infoText, winText)
    ~Game(); 
    
    // Run: Main game loop - process events -> update -> render berulang
    void run();
    
    // SetWindow: Set window pointer (untuk single window mode)
    void setWindow(sf::RenderWindow* win) { window = win; }
    
    // ProcessEvents: Handle keyboard, mouse, window events
    void processEvents();
    
    // Update: Update physics, collisions, state setiap frame
    void update();
    
    // Render: Draw semua entities ke window
    void render();
};

#endif // GAME_H