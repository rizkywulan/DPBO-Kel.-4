// ===== MAIN ENTRY POINT =====
// Starting point untuk aplikasi game billiard SFML

#include "Game.h"
#include "Menu.h"
#include <iostream>

int main() {
    try {
        std::cout << "Starting game..." << std::endl;
        
        // ===== SETUP WINDOW =====
        sf::ContextSettings settings;
        settings.antiAliasingLevel = 16;
        sf::RenderWindow window(
            sf::VideoMode({Config::WINDOW_WIDTH, Config::WINDOW_HEIGHT}),
            "SFML Billiard - KELOMPOK 4",
            sf::Style::Default,
            sf::State::Windowed,
            settings
        );
        window.setFramerateLimit(60);
        
        // ===== MENU LOOP =====
        Menu menu;
        bool inMenu = true;
        bool startGame = false;
        
        while (window.isOpen() && inMenu) {
            // Clear window
            window.clear(sf::Color(50, 50, 50));
            
            // Handle input
            while (const std::optional event = window.pollEvent()) {
                if (event->is<sf::Event::Closed>()) {
                    window.close();
                    return 0;
                }
            }
            
            // Handle menu input
            int menuResult = menu.handleInput(window);
            if (menuResult == 1) {
                // Play selected
                inMenu = false;
                startGame = true;
            } else if (menuResult == -1) {
                // Exit selected
                window.close();
                return 0;
            }
            
            // Render menu
            menu.render(window);
            window.display();
        }
        
        // ===== GAME LOOP =====
        if (startGame && window.isOpen()) {
            std::cout << "Game initialized, entering main loop..." << std::endl;
            
            Game game(&window);  // Pass pointer ke window yang sudah ada
            game.run();
            
            std::cout << "Game loop finished" << std::endl;
        }
        
    } catch (const std::exception& e) {
        // Error handling: tangkap exception dan print error message
        std::cerr << "Exception: " << e.what() << std::endl;
        return 1;  // Exit code 1 = error
    }
    return 0;  // Exit code 0 = success
}