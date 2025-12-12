#ifndef CONFIG_H
#define CONFIG_H

#include <SFML/System.hpp>
#include <cmath>

// ===== KONFIGURASI GLOBAL GAME =====
namespace Config {
    // Ukuran window aplikasi game (tetap sama)
    const unsigned int WINDOW_WIDTH = 1280;
    const unsigned int WINDOW_HEIGHT = 720;
    
    // Scale factor untuk semua game entities (buat game lebih kecil di layar)
    // 0.7 berarti semua ukuran menjadi 70% dari original
    const float GAME_SCALE = 0.7f;
    
    // Radius bola billiard (dalam pixel, akan di-scale)
    const float BALL_RADIUS = 20.f * GAME_SCALE;
    // Radius lubang di meja (untuk deteksi bola masuk, akan di-scale)
    const float POCKET_RADIUS = 25.f * GAME_SCALE;
    // Friction coefficient - bola melambat dengan faktor ini setiap frame (0.985 = 1.5% lambat per frame)
    const float FRICTION = 0.985f;

    // Posisi dan ukuran meja billiard (centered di window)
    const float TABLE_WIDTH = 1180.f * GAME_SCALE;                  // Lebar meja (scaled)
    const float TABLE_HEIGHT = 620.f * GAME_SCALE;                  // Tinggi meja (scaled)
    const float TABLE_X = (WINDOW_WIDTH - TABLE_WIDTH) / 2.f;       // Center horizontally
    const float TABLE_Y = (WINDOW_HEIGHT - TABLE_HEIGHT) / 2.f;     // Center vertically

    // Power bar configuration - kecepatan pengisian power bar saat menembak
    const float MAX_POWER = 30.f;       // Power maksimal (tidak di-scale karena relative)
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