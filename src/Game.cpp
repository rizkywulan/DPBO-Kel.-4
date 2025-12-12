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
}

// FIX KONSTRUKTOR FINAL
Game::Game(sf::RenderWindow* win) 
{
    // INISIALISASI POINTER ke NULL atau window yang diberikan
    infoText = nullptr;
    window = win;
    
    // INISIALISASI SCORING VARIABLES
    score = 0;              // Total kemenangan = 0
    roundScore = 0;         // Poin round = 0
    gameOver = false;       // Game masih berjalan
    playerWon = false;      // Belum ada hasil
    blackBallPocketed = false;  // Bola hitam belum masuk
    
    // Jika window tidak diberikan, buat window baru
    if (window == nullptr) {
        sf::ContextSettings settings;
        settings.antiAliasingLevel = 16;  // Naikkan antialiasing untuk hasil lebih smooth
        
        // PERBAIKAN ERROR 304: Panggilan create 5-argumen yang paling eksplisit
        window = new sf::RenderWindow(
            sf::VideoMode({Config::WINDOW_WIDTH, Config::WINDOW_HEIGHT}), 
            "SFML Billiard - KELOMPOK 4", 
            sf::Style::Default, 
            sf::State::Windowed, // Argumen SFML 3.0 yang seringkali diperlukan
            settings
        );
        window->setFramerateLimit(60);
    }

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
    
    // ===== CREATE INFO TEXT =====
    infoText = new sf::Text(font, "Wins: 0 | Score: 0", 20);
    infoText->setFillColor(sf::Color::White);
    infoText->setPosition({10.f, Config::WINDOW_HEIGHT - 40.f});  // Bottom-left corner (dibawah power bar)
    
    // Debug output
    std::cout << "Window created: " << Config::WINDOW_WIDTH << "x" << Config::WINDOW_HEIGHT << std::endl;
    
    initBalls();
}

void Game::initBalls() {
    // Clear any existing balls and reserve memory untuk 20 bola (1 white + 15 striped/solid/black)
    balls.clear();
    balls.reserve(20);
    
    // ===== 1. BOLA PUTIH (CUE BALL) =====
    // Posisi di kiri meja, tengah vertikal (25% dari table width)
    // File texture: assets/textures/cue_ball_outline.png
    float whiteBallX = Config::TABLE_X + Config::TABLE_WIDTH * 0.25f;  // 25% ke kanan dari table start
    float whiteBallY = Config::TABLE_Y + Config::TABLE_HEIGHT / 2.f;    // Tengah vertikal table
    balls.emplace_back(whiteBallX, whiteBallY, "cue_ball_outline.png", true, false, false);
    std::cout << "Created cue ball at (" << whiteBallX << ", " << whiteBallY << ")" << std::endl;

    // ===== 2. RACK SEGITIGA (15 BOLA LAINNYA) =====
    // Setup formasi segitiga klasik billiard: pyramid shape (5 rows)
    // Spacing/jarak antar bola (dengan margin kecil)
    float ballSpacing = Config::BALL_RADIUS * 2.f + 3.f;  // Diameter + 3px gap
    
    // Posisi rack: di kanan meja (75% ke kanan), centered vertikal
    float rackCenterX = Config::TABLE_X + Config::TABLE_WIDTH * 0.75f;  // 75% ke kanan
    float rackCenterY = Config::TABLE_Y + Config::TABLE_HEIGHT / 2.f;    // Tengah vertikal
    
    // Data setiap bola: nama file texture, apakah striped, apakah black 8-ball
    // Bola nomor 1-7 = solid (isStriped=false), nomor 9-15 = striped (isStriped=true), nomor 8 = black
    std::vector<BallSetupData> ballData = {
        {"pool_ball_outline_1.png", false, false}, 
        {"pool_ball_outline_9.png", true, false}, 
        {"pool_ball_outline_2.png", false, false}, 
        {"pool_ball_outline_10.png", true, false}, 
        {"pool_ball_outline_8.png", false, true},    // Black 8-ball (center)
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
    
    // Iterasi buat rack triangle: 5 rows (col 0-4), dengan rows yang bertambah
    // Posisi rata tengah (centered)
    int dataIndex = 0;
    for (int col = 0; col < 5; ++col) {
        // Hitung posisi X untuk setiap column
        float x = rackCenterX + (col * ballSpacing);
        
        // Hitung jumlah bola di row ini (col 0->1 bola, col 1->2 bola, dst)
        int ballsInRow = col + 1;
        
        // Hitung offset Y untuk center vertically
        float rowHeight = ballsInRow * ballSpacing;
        float startY = rackCenterY - (rowHeight / 2.f);
        
        for (int row = 0; row < ballsInRow; ++row) {
            try {
                float y = startY + (row * ballSpacing);
                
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
    // Update on-screen text dengan info scoring dan status game
    std::stringstream ss;
    ss << "Wins: " << score << " | Score: " << roundScore;
    
    if (gameOver) {
        if (playerWon) {
            ss << " | YOU WIN! (Press SPACE for next round)";
        } else {
            ss << " | YOU LOSE! (Press SPACE for next round)";
        }
    }
    
    // Update infoText jika ada
    if (infoText) {
        infoText->setString(ss.str());
    }
} 

void Game::resetRound() {
    // Reset round-specific variables
    gameOver = false;            // Game mulai lagi
    playerWon = false;           // Belum ada hasil
    blackBallPocketed = false;   // Reset black ball flag
    roundScore = 0;              // Reset poin round (score total tetap!)
    
    std::cout << "ROUND RESET - Starting new game! (Total Wins: " << score << ")" << std::endl;
    
    // Reset flags untuk semua bola
    for (auto& ball : balls) {
        ball.isPocketed = false;
        ball.isActive = true;    // Buat semua bola aktif lagi
    }
    
    // Re-inisialisasi posisi bola
    initBalls();
}

void Game::handleCollisions() { 
    // Kosong untuk Week 3
}

void Game::run() {
    // ===== MAIN GAME LOOP =====
    // Berjalan selama window terbuka: process input -> update physics -> render frame
    // Target 60 FPS (set oleh window->setFramerateLimit(60))
    while (window->isOpen()) { 
        processEvents();  // Handle mouse, keyboard, window events
        update();         // Update physics, collisions, state
        render();         // Draw all entities to screen
    }
}

void Game::processEvents() { 
    // ===== EVENT POLLING =====
    // Poll window events: close, mouse click, keyboard, dll
    while (const std::optional event = window->pollEvent()) {
        // Event 1: Window close button clicked
        if (event->is<sf::Event::Closed>()) { 
            window->close(); 
        }
        // Event 2: Mouse left button PRESSED
        else if (event->is<sf::Event::MouseButtonPressed>()) {
            auto mouseEvent = event->getIf<sf::Event::MouseButtonPressed>();
            // Check: left click dan SEMUA bola harus berhenti dulu sebelum boleh tembak
            if (mouseEvent && mouseEvent->button == sf::Mouse::Button::Left) {
                if (!balls.empty()) {
                    // Cek apakah SEMUA bola sudah berhenti (tidak bergerak)
                    bool allBallsStopped = true;
                    for (const auto& ball : balls) {
                        if (ball.isMoving()) {
                            allBallsStopped = false;
                            break;
                        }
                    }
                    // Hanya bisa charging jika semua bola berhenti
                    if (allBallsStopped) {
                        stick.startCharging();
                    }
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
        // Event 4: Key Pressed
        else if (event->is<sf::Event::KeyPressed>()) {
            auto keyEvent = event->getIf<sf::Event::KeyPressed>();
            if (keyEvent) {
                // SPACE key: Reset round jika game sudah selesai
                if (keyEvent->code == sf::Keyboard::Key::Space && gameOver) {
                    resetRound();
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
    stick.update(*window, balls[0].sprite->getPosition());
    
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
        
        // ===== COLLISION: CUSHION =====
        // Cek bola nabrak cushion trapesium, bounce dengan energy loss
        table.checkCushionCollision(ball);
        
        // ===== COLLISION: POCKET =====
        // Cek bola masuk lubang - HANYA jika belum di-mark sebagai pocketed
        if (table.checkPocketCollision(ball) && !ball.isPocketed) {
            ball.velocity = {0.f, 0.f};  // Stop ball immediately
            
            // ===== SPECIAL CASE: WHITE BALL =====
            if (ball.isWhite) {
                float resetX = Config::TABLE_X + Config::TABLE_WIDTH * 0.2f;
                float resetY = Config::TABLE_Y + Config::TABLE_HEIGHT / 2.f;
                ball.sprite->setPosition({resetX, resetY});
                std::cout << "WHITE BALL POCKETED - Reset to center" << std::endl;
                // White ball tidak di-mark pocketed, hanya di-reset posisi
            } 
            // ===== BLACK BALL (8-BALL) =====
            else if (ball.isBlack) {
                ball.isPocketed = true;
                ball.isActive = false;
                blackBallPocketed = true;
                
                // Hitung bola solid/striped yang MASIH AKTIF di meja
                int nonBlackRemaining = 0;
                for (auto& b : balls) {
                    if (b.isActive && !b.isWhite && !b.isBlack) {
                        nonBlackRemaining++;
                    }
                }
                
                // Jika masih ada bola non-black di meja: KALAH
                if (nonBlackRemaining > 0) {
                    gameOver = true;
                    playerWon = false;
                    std::cout << "BLACK BALL POCKETED TOO EARLY! (" << nonBlackRemaining 
                              << " bola masih tersisa) - YOU LOSE!" << std::endl;
                } 
                // Jika SEMUA bola sudah masuk: MENANG
                else {
                    gameOver = true;
                    playerWon = true;
                    score += 1;  // INCREMENT TOTAL SCORE HANYA saat WIN
                    std::cout << "BLACK BALL POCKETED LAST! YOU WIN! (Total Wins: " << score << ")" << std::endl;
                }
                
                if (ball.sprite) {
                    ball.sprite->setPosition({-1000.f, -1000.f});
                }
            }
            // ===== SOLID/STRIPED BOLA =====
            else {
                ball.isPocketed = true;
                ball.isActive = false;
                roundScore += 1;  // HANYA +1 ketika bola benar-benar masuk
                
                std::cout << "BALL POCKETED! Round Score: " << roundScore << std::endl;
                
                if (ball.sprite) {
                    ball.sprite->setPosition({-1000.f, -1000.f});
                }
            }
        }
    }
    
    // ===== COLLISION: BALL-TO-BALL =====
    // Check dan resolve elastic collisions antara semua pasangan bola
    table.checkBallCollisions(balls);
    
    // ===== UPDATE TEXT DISPLAY =====
    updateText();
}

void Game::render() {
    // ===== RENDERING PIPELINE =====
    // 1. Clear screen dengan warna abu-abu gelap
    window->clear(sf::Color(50, 50, 50));
    
    // 2. Draw table (green surface + brown outline + pockets)
    table.render(*window);
    
    // 3. Draw semua bola dengan tekstur mereka
    for (auto& ball : balls) { 
        ball.render(*window); 
    }
    
    // 4. Draw cue stick (jika visible)
    stick.render(*window);
    
    // 5. Draw UI text jika ada
    if (infoText) window->draw(*infoText);

    // 6. Display ke monitor (swap buffers)
    window->display();
}