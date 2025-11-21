// ===== MAIN ENTRY POINT =====
// Starting point untuk aplikasi game billiard SFML

#include "Game.h"
#include <iostream>

int main() {
    try {
        std::cout << "Starting game..." << std::endl;
        
        // ===== GAME INITIALIZATION =====
        // Buat instance Game: constructor akan setup window, inisialisasi bola, etc
        Game game;
        std::cout << "Game initialized, entering main loop..." << std::endl;
        
        // ===== MAIN GAME LOOP =====
        // Jalankan game loop: process events -> update -> render
        // Berjalan sampai window ditutup
        game.run();
        
        std::cout << "Game loop finished" << std::endl;
    } catch (const std::exception& e) {
        // Error handling: tangkap exception dan print error message
        std::cerr << "Exception: " << e.what() << std::endl;
        return 1;  // Exit code 1 = error
    }
    return 0;  // Exit code 0 = success
}