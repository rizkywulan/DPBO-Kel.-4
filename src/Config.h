#ifndef CONFIG_H
#define CONFIG_H

#include <SFML/System.hpp>
#include <cmath>

// ===== KONFIGURASI GLOBAL GAME =====
namespace Config {
    // Ukuran window aplikasi game
    const unsigned int WINDOW_WIDTH = 1280;
    const unsigned int WINDOW_HEIGHT = 720;
    
    // Radius bola billiard (dalam pixel)
    const float BALL_RADIUS = 20.f;
    // Radius lubang di meja (untuk deteksi bola masuk)
    const float POCKET_RADIUS = 25.f;
    // Friction coefficient - bola melambat dengan faktor ini setiap frame (0.985 = 1.5% lambat per frame)
    const float FRICTION = 0.985f;

    // Posisi dan ukuran meja billiard (atur berdasarkan ukuran window)
    const float TABLE_X = 50.f;         // Jarak dari kiri
    const float TABLE_Y = 50.f;         // Jarak dari atas
    const float TABLE_WIDTH = 1180.f;   // Lebar meja
    const float TABLE_HEIGHT = 620.f;   // Tinggi meja

    // Power bar configuration - kecepatan pengisian power bar saat menembak
    const float MAX_POWER = 30.f;       // Power maksimal
    const float CHARGE_SPEED = 0.5f;    // Kecepatan pengisian power per frame
}

// ===== UTILITY FUNCTIONS =====
// Menghitung dot product antara dua vector (untuk physics calculation)
inline float dotProduct(sf::Vector2f v1, sf::Vector2f v2) { return v1.x * v2.x + v1.y * v2.y; }
// Menghitung jarak kuadrat antara dua point (untuk collision detection)
inline float distSq(sf::Vector2f p1, sf::Vector2f p2) {
    float dx = p1.x - p2.x; float dy = p1.y - p2.y; return dx*dx + dy*dy;
}

#endif // CONFIG_H