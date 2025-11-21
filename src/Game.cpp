#include "Game.h"
#include <iostream>
#include <optional>
#include <cmath>
#include <vector>
#include <algorithm>
#include <sstream>

// Definisi Struktur Data untuk Inisialisasi
struct BallSetupData {
    std::string filename; 
    bool isStriped;
    bool isBlack;
};

// WAJIB: Implementasi Destructor
Game::~Game() {
    if (infoText) delete infoText;
    if (winText) delete winText;
}

// FIX KONSTRUKTOR FINAL
Game::Game() 
{
    // INISIALISASI POINTER ke NULL
    infoText = nullptr;
    winText = nullptr;
    
    sf::ContextSettings settings;
    settings.antiAliasingLevel = 8;
    
    // PERBAIKAN ERROR 304: Panggilan create 5-argumen yang paling eksplisit
    window.create(
        sf::VideoMode({Config::WINDOW_WIDTH, Config::WINDOW_HEIGHT}), 
        "SFML Billiard - KELOMPOK 4", 
        sf::Style::Default, 
        sf::State::Windowed, // Argumen SFML 3.0 yang seringkali diperlukan
        settings
    );
    window.setFramerateLimit(60);

    // Load Font (optional - continue even if it fails)
    bool fontLoaded = font.openFromFile("../assets/fonts/arial.ttf");
    if (!fontLoaded) {
        fontLoaded = font.openFromFile("./assets/fonts/arial.ttf");
    }
    if (!fontLoaded) {
        std::cerr << "WARNING: Font not found! Text may not display." << std::endl;
    } else {
        std::cout << "SUCCESS: Font loaded!" << std::endl;
    }
    
    // Debug output
    std::cout << "Window created: " << Config::WINDOW_WIDTH << "x" << Config::WINDOW_HEIGHT << std::endl;
    

    initBalls();
}

void Game::initBalls() {
    // Clear any existing balls and reserve memory untuk 20 bola (1 white + 15 striped/solid/black)
    balls.clear();
    balls.reserve(20);
    
    // ===== 1. BOLA PUTIH (CUE BALL) =====
    // Posisi di kiri meja (x=200), tengah vertikal
    // File texture: assets/textures/cue_ball_outline.png
    balls.emplace_back(200.f, Config::WINDOW_HEIGHT / 2.f, "cue_ball_outline.png", true, false, false);
    std::cout << "Created cue ball at (200, " << Config::WINDOW_HEIGHT / 2.f << ")" << std::endl;

    // ===== 2. RACK SEGITIGA (15 BOLA LAINNYA) =====
    // Setup formasi segitiga klasik billiard: 5 rows
    float startX = 800.f;  // Posisi X dimulai (kanan meja)
    float startY = Config::WINDOW_HEIGHT / 2.f;  // Posisi Y tengah
    
    // Data setiap bola: nama file texture, apakah striped, apakah black 8-ball
    // Bola nomor 1-7 = solid (isStriped=false), nomor 9-15 = striped (isStriped=true), nomor 8 = black
    std::vector<BallSetupData> ballData = {
        {"pool_ball_outline_1.png", false, false}, 
        {"pool_ball_outline_9.png", true, false}, 
        {"pool_ball_outline_2.png", false, false}, 
        {"pool_ball_outline_10.png", true, false}, 
        {"pool_ball_outline_8.png", false, true},    // Black 8-ball
        {"pool_ball_outline_3.png", false, false},
        {"pool_ball_outline_11.png", true, false}, 
        {"pool_ball_outline_12.png", true, false}, 
        {"pool_ball_outline_4.png", false, false}, 
        {"pool_ball_outline_5.png", false, false},
        {"pool_ball_outline_13.png", true, false}, 
        {"pool_ball_outline_14.png", true, false}, 
        {"pool_ball_outline_15.png", true, false}, 
        {"pool_ball_outline_6.png", false, false}, 
        {"pool_ball_outline_7.png", false, false}
    };
    
    // Iterasi buat rack triangle: 5 columns, dengan rows = 1, 2, 3, 4, 5
    int dataIndex = 0;
    for (int col = 0; col < 5; ++col) {
        for (int row = 0; row <= col; ++row) {
            try {
                // Posisi: bergeser ke kanan per column, offset vertikal per row
                float x = startX + (col * (Config::BALL_RADIUS * 2 + 5)); 
                float y = startY - (col * Config::BALL_RADIUS) + (row * (Config::BALL_RADIUS * 2 + 5)); 
                
                const auto& data = ballData[dataIndex];
                
                // Buat bola dengan emplace_back (in-place construction)
                // Parameter: x, y, filename (asset path), isWhite, isBlack, isStriped
                balls.emplace_back(
                    x, y, 
                    data.filename,  // Texture dari assets/textures/{filename}
                    false, 
                    data.isBlack, 
                    data.isStriped
                );
                dataIndex++;
            } catch (const std::exception& e) {
                std::cerr << "Exception creating ball " << dataIndex << ": " << e.what() << std::endl;
                throw;
            }
        }
    }
    std::cout << "Total balls created: " << balls.size() << std::endl;
}

void Game::updateText() { 
    // Minimal
} 

void Game::handleCollisions() { 
    // Kosong untuk Week 3
}

void Game::run() {
    // ===== MAIN GAME LOOP =====
    // Berjalan selama window terbuka: process input -> update physics -> render frame
    // Target 60 FPS (set oleh window.setFramerateLimit(60))
    while (window.isOpen()) { 
        processEvents();  // Handle mouse, keyboard, window events
        update();         // Update physics, collisions, state
        render();         // Draw all entities to screen
    }
}

void Game::processEvents() { 
    // ===== EVENT POLLING =====
    // Poll window events: close, mouse click, keyboard, dll
    while (const std::optional event = window.pollEvent()) {
        // Event 1: Window close button clicked
        if (event->is<sf::Event::Closed>()) { 
            window.close(); 
        }
        // Event 2: Mouse left button PRESSED
        else if (event->is<sf::Event::MouseButtonPressed>()) {
            auto mouseEvent = event->getIf<sf::Event::MouseButtonPressed>();
            // Check: left click, ball tidak gerak (ready to shoot)
            if (mouseEvent && mouseEvent->button == sf::Mouse::Button::Left) {
                if (!balls.empty() && !balls[0].isMoving()) {
                    // Start power charging untuk tembakan
                    stick.startCharging();
                }
            }
        }
        // Event 3: Mouse left button RELEASED
        else if (event->is<sf::Event::MouseButtonReleased>()) {
            auto mouseEvent = event->getIf<sf::Event::MouseButtonReleased>();
            if (mouseEvent && mouseEvent->button == sf::Mouse::Button::Left) {
                // Check: bola ada dan sedang charging (isReadyToShoot = false berarti isCharging = true)
                if (!balls.empty() && !stick.isReadyToShoot()) {
                    // Stop charging dan hitung velocity berdasarkan power
                    stick.stopCharging();
                    sf::Vector2f shootVelocity = stick.releaseShot();
                    // Apply velocity to white ball - ini yang buat bola bergerak!
                    balls[0].velocity = shootVelocity;
                }
            }
        }
    }
}

void Game::update() {
    // Safety check: kalau tidak ada bola, skip update
    if (balls.empty()) return;
    
    // ===== CUE STICK MANAGEMENT =====
    // Sembunyikan stick saat bola bergerak (reduce visual clutter), tampilkan saat berhenti
    if (balls[0].isMoving()) {
        stick.setVisible(false);
    } else {
        stick.setVisible(true);
    }
    // Update stick position, rotation, power bar berdasarkan mouse dan ball position
    stick.update(window, balls[0].sprite->getPosition());
    
    // ===== AUTO-RESET FOR NEXT SHOT =====
    // Ketika bola putih sudah berhenti dan stick siap: reset untuk tembak berikutnya
    if (!balls[0].isMoving() && stick.isReadyToShoot()) {
        stick.resetForNextShot();
    }
    
    // ===== UPDATE ALL BALLS =====
    // Update fisik semua bola: movement, friction, collision
    for (auto& ball : balls) {
        // Apply friction dan update posisi sprite berdasarkan velocity
        ball.update();
        
        // ===== COLLISION: WALL =====
        // Cek bola nabrak dinding, bounce dengan energy loss
        table.checkWallCollision(ball);
        
        // ===== COLLISION: POCKET =====
        // Cek bola masuk lubang
        if (table.checkPocketCollision(ball)) {
            ball.velocity = {0.f, 0.f};  // Stop ball immediately
            if (ball.sprite) {
                // Spesial handling: bola putih masuk -> reset ke tengah table
                if (ball.isWhite) {
                    ball.sprite->setPosition({640.f, 360.f});  // Center position (table center)
                } 
                // Bola lain (solid/striped/black) -> move offscreen (out of play)
                else {
                    ball.sprite->setPosition({-1000.f, -1000.f}); // Far outside table bounds
                }
            }
        }
    }
    
    // ===== COLLISION: BALL-TO-BALL =====
    // Check dan resolve elastic collisions antara semua pasangan bola
    table.checkBallCollisions(balls);
}

void Game::render() {
    // ===== RENDERING PIPELINE =====
    // 1. Clear screen dengan warna abu-abu gelap
    window.clear(sf::Color(50, 50, 50));
    
    // 2. Draw table (green surface + brown outline + pockets)
    table.render(window);
    
    // 3. Draw semua bola dengan tekstur mereka
    for (auto& ball : balls) { 
        ball.render(window); 
    }
    
    // 4. Draw cue stick (jika visible)
    stick.render(window);
    
    // 5. Draw UI text jika ada
    if (infoText) window.draw(*infoText);

    // 6. Display ke monitor (swap buffers)
    window.display();
}