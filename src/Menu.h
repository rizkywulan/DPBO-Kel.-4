// Menu.h: Menu class untuk tampilan awal game
// Menampilkan pilihan Play atau Exit

#ifndef MENU_H
#define MENU_H

#include <SFML/Graphics.hpp>
#include <optional>
#include "Config.h"

// ===== MENU CLASS =====
// Represents the main menu with Play and Exit buttons
class Menu {
private:
    // ===== RENDERING MEMBERS =====
    sf::Font font;
    // Note: sf::Text members will be properly initialized in constructor
    // using member initializer list with font parameter (SFML 3.0 requirement)
    std::optional<sf::Text> titleText;
    std::optional<sf::Text> playButtonText;
    std::optional<sf::Text> exitButtonText;
    sf::RectangleShape playButton;   // Background untuk PLAY button
    sf::RectangleShape exitButton;   // Background untuk EXIT button
    
    // ===== STATE MEMBERS =====
    int selectedButton;              // 0 = PLAY, 1 = EXIT
    bool fontLoaded;

public:
    // ===== CONSTRUCTOR =====
    // Initializes menu with buttons and text
    Menu();
    
    // ===== RENDERING =====
    // Render: Draws menu to window
    void render(sf::RenderWindow& window);
    
    // ===== INPUT HANDLING =====
    // HandleInput: Process keyboard dan mouse input untuk navigasi menu
    // Parameter window digunakan untuk coordinate mapping
    // Return: 0 = masih di menu, 1 = Play dipilih, -1 = Exit dipilih
    int handleInput(const sf::RenderWindow& window);
    
    // ===== STATE QUERIES =====
    // GetSelectedButton: Returns current selected button (0=PLAY, 1=EXIT)
    int getSelectedButton() const { return selectedButton; }
};

#endif // MENU_H
