// Cuestick.cpp: Implementasi class CueStick
// Berisi inisialisasi, logika positioning, charging power, dan perhitungan tembakan

#include "CueStick.h"
#include <cmath>
#include <SFML/System.hpp>

// ===== CONSTRUCTOR =====
// Menginisialisasi bentuk cue stick dan power bar dengan styling
CueStick::CueStick() {
    // Inisialisasi badan cue stick utama: rectangle coklat panjang yang mewakili stick
    shape.setSize({300.f, 12.f});           // Panjang 300 px, lebar 12 px
    shape.setFillColor(sf::Color(210, 180, 140));  // Warna tan/kayu
    shape.setOrigin({50.f, 6.f});           // Origin di dekat ujung untuk rotasi yang tepat

    // Inisialisasi power bar outline: border visual yang menunjukkan batas power bar
    powerBarOutline.setSize({200.f, 15.f});
    powerBarOutline.setFillColor(sf::Color::Transparent);
    powerBarOutline.setOutlineThickness(2.f);
    powerBarOutline.setOutlineColor(sf::Color::White);
    powerBarOutline.setPosition({50.f, 20.f});

    // Inisialisasi power bar fill: bar hijau/kuning/merah yang bertambah saat charging
    powerBarFill.setSize({0.f, 15.f});
    powerBarFill.setFillColor(sf::Color::Green);
    powerBarFill.setPosition({50.f, 20.f});

    // Inisialisasi state
    isCharging = false;
    currentPower = 0.f;
    isActive = true;
}

// ===== METODE KONTROL TEMBAKAN =====
// StartCharging: Mulai mengumpulkan power saat pemain klik
void CueStick::startCharging() {
    if (isActive) {
        isCharging = true;
        currentPower = 0.f;
    }
}

// StopCharging: Berhenti mengumpulkan power saat pemain lepas klik
void CueStick::stopCharging() {
    isCharging = false;
}

// ===== METODE RELEASESHOT =====
// Menghitung vektor velocity berdasarkan power saat ini dan sudut tembakan
// Velocity dikembalikan dan diaplikasikan ke bola putih
sf::Vector2f CueStick::releaseShot() {
    // Skala power ke magnitude velocity: power lebih besar = tembakan lebih cepat
    float magnitude = currentPower * 2.f;
    
    // Hitung komponen velocity menggunakan sudut tembakan (arah mouse)
    // shootAngleRad menyimpan sudut yang dihitung di update()
    sf::Vector2f velocity(
        std::cos(shootAngleRad) * magnitude,
        std::sin(shootAngleRad) * magnitude
    );
    
    // Reset power dan tandai stick sebagai inactive sampai bola berhenti
    currentPower = 0.f;
    isActive = false;
    return velocity;
}

// ResetForNextShot: Reset state setelah bola putih berhenti bergerak
void CueStick::resetForNextShot() {
    isActive = true;
    isCharging = false;
    currentPower = 0.f;
}

// ===== METODE UPDATE (OVERRIDE) =====
// Override dari base class GameObject::update()
// Update posisi cue stick, rotasi, dan power charging berdasarkan posisi mouse dan bola
void CueStick::update(const sf::RenderWindow& window, sf::Vector2f whiteBallPos) {
    // Dapatkan posisi mouse saat ini dan konversi ke world coordinates
    sf::Vector2i mousePosInt = sf::Mouse::getPosition(window);
    sf::Vector2f mousePos = window.mapPixelToCoords(mousePosInt);

    // Hitung sudut dari bola putih ke mouse (arah tembakan)
    float dx = mousePos.x - whiteBallPos.x;
    float dy = mousePos.y - whiteBallPos.y;
    float angleRad = std::atan2(dy, dx);  // Sudut dalam radian
    
    // Simpan sudut untuk digunakan di releaseShot() - ini adalah arah bola akan bergerak
    shootAngleRad = angleRad;
    
    // Posisikan stick BERLAWANAN dengan arah mouse (180 derajat) dari bola
    // Ini menciptakan efek visual menarik stick ke belakang sebelum tembakan
    float oppositeAngle = angleRad + 3.14159f;
    float distFromBall = 80.f;  // Jarak untuk menempatkan stick dari bola
    sf::Vector2f stickBasePos = whiteBallPos + sf::Vector2f(
        std::cos(oppositeAngle) * distFromBall,
        std::sin(oppositeAngle) * distFromBall
    );
    
    // Set posisi dan rotasi stick
    shape.setPosition(stickBasePos);
    shape.setRotation(sf::radians(oppositeAngle));
    
    // ===== LOGIKA CHARGING POWER =====
    // Tambah power saat charging, dibatasi maksimal di MAX_POWER
    if (isCharging) {
        currentPower += Config::CHARGE_SPEED;
        if (currentPower > Config::MAX_POWER) {
            currentPower = Config::MAX_POWER;
        }
    }
    
    // ===== UPDATE VISUAL POWER BAR =====
    // Update lebar fill untuk mewakili power saat ini sebagai persentase
    float powerPercent = currentPower / Config::MAX_POWER;
    powerBarFill.setSize({200.f * powerPercent, 15.f});
    
    // Terapkan gradient warna: Hijau (0%) -> Kuning (50%) -> Merah (100%)
    // Ini memberikan feedback visual tentang intensitas level power
    if (powerPercent < 0.5f) {
        // Transisi dari Hijau ke Kuning (tambah komponen merah)
        float t = powerPercent * 2.f;  // Skala ke range 0-1 untuk segmen ini
        int r = static_cast<int>(255 * t);
        int g = 255;
        int b = 0;
        powerBarFill.setFillColor(sf::Color(r, g, b));
    } else {
        // Transisi dari Kuning ke Merah (kurangi komponen hijau)
        float t = (powerPercent - 0.5f) * 2.f;  // Skala ke range 0-1 untuk segmen ini
        int r = 255;
        int g = static_cast<int>(255 * (1.f - t));
        int b = 0;
        powerBarFill.setFillColor(sf::Color(r, g, b));
    }
}

// ===== METODE RENDER =====
// Menggambar cue stick dan power bar ke window
void CueStick::render(sf::RenderWindow& window) {
    // Gambar badan cue stick hanya jika visible (tersembunyi saat bola bergerak)
    if (isVisible) {
        window.draw(shape);
    }
    
    // Selalu gambar power bar outline (menunjukkan batas)
    window.draw(powerBarOutline);
    
    // Gambar filled power bar hanya saat charging (untuk menghindari visual clutter)
    if (isCharging) {
        window.draw(powerBarFill);
    }
}