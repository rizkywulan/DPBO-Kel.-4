// Menu.cpp: Implementation of Menu class
// Menampilkan dan mengelola menu awal game

#include "Menu.h"
#include <iostream>

// ===== CONSTRUCTOR =====
Menu::Menu() : selectedButton(0), fontLoaded(false) {
    // Load font
    fontLoaded = font.openFromFile("../assets/fonts/arial.ttf");
    if (!fontLoaded) {
        fontLoaded = font.openFromFile("./assets/fonts/arial.ttf");
    }
    if (!fontLoaded) {
        std::cerr << "WARNING: Font not found for menu!" << std::endl;
    }
    
    // ===== SETUP TITLE =====
    titleText.emplace(font, "BILLIARD GAME", 80);
    titleText->setFillColor(sf::Color::White);
    titleText->setPosition({
        Config::WINDOW_WIDTH / 2.f - 300.f,
        Config::WINDOW_HEIGHT / 4.f
    });
    
    // ===== SETUP PLAY BUTTON =====
    playButton.setSize({300.f, 80.f});
    playButton.setFillColor(sf::Color(34, 139, 34));  // Hijau
    playButton.setPosition({
        Config::WINDOW_WIDTH / 2.f - 150.f,
        Config::WINDOW_HEIGHT / 2.f - 50.f
    });
    
    playButtonText.emplace(font, "PLAY", 50);
    playButtonText->setFillColor(sf::Color::White);
    playButtonText->setPosition({
        Config::WINDOW_WIDTH / 2.f - 60.f,
        Config::WINDOW_HEIGHT / 2.f - 35.f
    });
    
    // ===== SETUP EXIT BUTTON =====
    exitButton.setSize({300.f, 80.f});
    exitButton.setFillColor(sf::Color(139, 69, 19));  // Coklat
    exitButton.setPosition({
        Config::WINDOW_WIDTH / 2.f - 150.f,
        Config::WINDOW_HEIGHT / 2.f + 100.f
    });
    
    exitButtonText.emplace(font, "EXIT", 50);
    exitButtonText->setFillColor(sf::Color::White);
    exitButtonText->setPosition({
        Config::WINDOW_WIDTH / 2.f - 50.f,
        Config::WINDOW_HEIGHT / 2.f + 115.f
    });
}

void Menu::render(sf::RenderWindow& window) {
    // Draw title
    if (titleText.has_value()) {
        window.draw(titleText.value());
    }
    
    // ===== UPDATE BUTTON COLORS BASED ON SELECTION =====
    // Highlight selected button dengan warna terang
    if (selectedButton == 0) {
        playButton.setFillColor(sf::Color(50, 200, 100));   // Terang hijau
        exitButton.setFillColor(sf::Color(139, 69, 19));    // Coklat normal
    } else {
        playButton.setFillColor(sf::Color(34, 139, 34));    // Hijau normal
        exitButton.setFillColor(sf::Color(200, 100, 50));   // Terang coklat
    }
    
    // Draw buttons
    window.draw(playButton);
    if (playButtonText.has_value()) {
        window.draw(playButtonText.value());
    }
    window.draw(exitButton);
    if (exitButtonText.has_value()) {
        window.draw(exitButtonText.value());
    }
}

int Menu::handleInput(const sf::RenderWindow& window) {
    // Get mouse position relative to window
    sf::Vector2i mousePixel = sf::Mouse::getPosition(window);
    sf::Vector2f mousePos = window.mapPixelToCoords(mousePixel);
    
    // Check if mouse is hovering over PLAY button
    if (playButton.getGlobalBounds().contains(mousePos)) {
        selectedButton = 0;
        
        // Check if clicked
        if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) {
            return 1;   // Play dipilih
        }
    }
    
    // Check if mouse is hovering over EXIT button
    if (exitButton.getGlobalBounds().contains(mousePos)) {
        selectedButton = 1;
        
        // Check if clicked
        if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) {
            return -1;  // Exit dipilih
        }
    }
    
    // Also support keyboard input (UP/DOWN and ENTER)
    static bool keyPressed = false;
    
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up) || 
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) {
        if (!keyPressed) {
            selectedButton = 0;
            keyPressed = true;
        }
    } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down) || 
               sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) {
        if (!keyPressed) {
            selectedButton = 1;
            keyPressed = true;
        }
    } else {
        keyPressed = false;
    }
    
    // Check Enter key
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Enter)) {
        if (selectedButton == 0) {
            return 1;   // Play dipilih
        } else {
            return -1;  // Exit dipilih
        }
    }
    
    return 0;  // Masih di menu
}
