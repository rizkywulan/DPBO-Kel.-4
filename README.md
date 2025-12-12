# 🎱 Project Billiard - KELOMPOK 4

**Status**: ✅ Selesai (Scoring System Implemented)  
**Tanggal**: 11 Desember 2025  
**Platform**: Windows (SFML 3.0.2)

---

## 📋 Daftar Isi - FOKUS LAPORAN
1. [1. UKURAN MEJA & BOLA](#1-ukuran-meja--bola)
2. [2. MENU SYSTEM (PLAY & EXIT)](#2-menu-system-play--exit)
3. [3. TRAPESIUM CUSHION](#3-trapesium-cushion)

---

## 1. UKURAN MEJA & BOLA

### 📍 File Konfigurasi
**Lokasi**: `src/Config.h` (line 1-35)

### Ukuran MEJA (Table)

| Parameter | Nilai | Keterangan |
|-----------|-------|-----------|
| **TABLE_WIDTH** | 1180 × 0.7 = **826 pixel** | Lebar meja (dengan GAME_SCALE 0.7) |
| **TABLE_HEIGHT** | 620 × 0.7 = **434 pixel** | Tinggi meja (dengan GAME_SCALE 0.7) |
| **TABLE_X** | (1280 - 826) / 2 = **227** | Posisi X (horizontal center) |
| **TABLE_Y** | (720 - 434) / 2 = **143** | Posisi Y (vertical center) |

**Kode di Config.h**:
```cpp
const float TABLE_WIDTH = 1180.f * GAME_SCALE;      // Lebar meja (scaled)
const float TABLE_HEIGHT = 620.f * GAME_SCALE;      // Tinggi meja (scaled)
const float TABLE_X = (WINDOW_WIDTH - TABLE_WIDTH) / 2.f;    // Center horizontal
const float TABLE_Y = (WINDOW_HEIGHT - TABLE_HEIGHT) / 2.f;  // Center vertical
```

### Ukuran BOLA (Ball)

| Parameter | Nilai | Keterangan |
|-----------|-------|-----------|
| **BALL_RADIUS** | 20 × 0.7 = **14 pixel** | Radius bola (diameter = 28 pixel) |
| **Friction** | **0.985** | Bola melambat 1.5% setiap frame |

**Kode di Config.h**:
```cpp
const float GAME_SCALE = 0.7f;              // Skala game 70%
const float BALL_RADIUS = 20.f * GAME_SCALE; // 14 pixel radius
const float POCKET_RADIUS = 25.f * GAME_SCALE; // 17.5 pixel pocket detection
const float FRICTION = 0.985f;              // Friction coefficient
```

### Visualisasi Meja

```
WINDOW: 1280 × 720
┌────────────────────────────────────────────────────────┐
│                                                        │
│       ┌─────── MEJA: 826 × 434 ──────┐                │
│       │                               │                │
│       │  (227, 143)                   │ (1053, 143)    │
│       │     ●─────────────────────●                    │
│       │     │                     │                    │
│       │     │  434 pixel height   │                    │
│       │     │      (826 width)    │                    │
│       │     │                     │                    │
│       │     ●─────────────────────●                    │
│       │  (227, 577)               (1053, 577)         │
│       │                               │                │
│       └───────────────────────────────┘                │
│                                                        │
└────────────────────────────────────────────────────────┘
```

### Posisi POCKET (Lubang Meja)

**Total**: 6 pocket dengan POCKET_RADIUS = 17.5 pixel

```
TOP-LEFT     TOP-CENTER      TOP-RIGHT
(227, 143)   (640, 143)      (1053, 143)
    ●           ●                ●

LEFT-CENTER               RIGHT-CENTER
(227, 360)                (1053, 360)
    ●                          ●

BOT-LEFT     BOT-CENTER      BOT-RIGHT
(227, 577)   (640, 577)      (1053, 577)
    ●           ●                ●
```

**Kode di Table.cpp**:
```cpp
// Inisialisasi 6 pocket
pockets = {
    {TABLE_X, TABLE_Y},                              // Top-Left
    {TABLE_X + TABLE_WIDTH/2, TABLE_Y},              // Top-Center
    {TABLE_X + TABLE_WIDTH, TABLE_Y},                // Top-Right
    {TABLE_X, TABLE_Y + TABLE_HEIGHT/2},             // Left-Center
    {TABLE_X + TABLE_WIDTH, TABLE_Y + TABLE_HEIGHT/2}, // Right-Center
    {TABLE_X, TABLE_Y + TABLE_HEIGHT},               // Bot-Left
    {TABLE_X + TABLE_WIDTH/2, TABLE_Y + TABLE_HEIGHT}, // Bot-Center
    {TABLE_X + TABLE_WIDTH, TABLE_Y + TABLE_HEIGHT}  // Bot-Right
};
```

---

## 2. MENU SYSTEM (PLAY & EXIT)

### 📍 File Menu
- **Header**: `src/Menu.h` (line 1-50)
- **Implementation**: `src/Menu.cpp` (line 1-150)
- **Entry Point**: `src/main.cpp` (Menu loop line 15-45)

### Menu Layout & Positioning

```
WINDOW: 1280 × 720
┌────────────────────────────────────────┐
│                                        │
│      BILLIARD GAME (Judul, size 80)   │
│                                        │
│                                        │
│      ┌──────────────────┐              │
│      │     PLAY         │ ← Hijau (#00C864)
│      │   (size: 50)     │   X: tengah, Y: 300
│      └──────────────────┘              │
│                                        │
│                                        │
│      ┌──────────────────┐              │
│      │     EXIT         │ ← Coklat (#8B6914)
│      │   (size: 50)     │   X: tengah, Y: 450
│      └──────────────────┘              │
│                                        │
└────────────────────────────────────────┘
```

### Kode Menu (Menu.h)

```cpp
// File: src/Menu.h
class Menu {
private:
    sf::RenderWindow* window;
    sf::Font font;
    std::optional<sf::Text> titleText;      // "BILLIARD GAME"
    std::optional<sf::Text> playButtonText; // "PLAY"
    std::optional<sf::Text> exitButtonText; // "EXIT"
    
    int selectedButton;  // 0=PLAY, 1=EXIT
    
public:
    Menu(sf::RenderWindow* win, const sf::Font& f);
    int handleInput();   // Return: 1=PLAY, -1=EXIT, 0=CONTINUE
    void render();       // Draw menu
    void update();       // Update button states
};
```

### Kode Menu (Menu.cpp)

**Constructor - Inisialisasi Button**:
```cpp
Menu::Menu(sf::RenderWindow* win, const sf::Font& f) 
    : window(win), font(f), selectedButton(0) {
    
    // Title: "BILLIARD GAME"
    titleText.emplace(font, "BILLIARD GAME", 80);
    titleText->setPosition(WINDOW_WIDTH/2 - 250, 80);
    titleText->setFillColor(sf::Color::White);
    
    // PLAY Button (Hijau)
    playButtonText.emplace(font, "PLAY", 50);
    playButtonText->setPosition(WINDOW_WIDTH/2 - 60, 300);
    playButtonText->setFillColor(sf::Color(0, 200, 100));
    
    // EXIT Button (Coklat)
    exitButtonText.emplace(font, "EXIT", 50);
    exitButtonText->setPosition(WINDOW_WIDTH/2 - 50, 450);
    exitButtonText->setFillColor(sf::Color(139, 105, 20));
}
```

**Render - Menggambar Menu**:
```cpp
void Menu::render() {
    window->clear(sf::Color::Black);
    
    // Draw title
    window->draw(*titleText);
    
    // Draw PLAY button (highlight jika selected)
    if (selectedButton == 0)
        playButtonText->setOutlineThickness(3.f);  // Highlight
    window->draw(*playButtonText);
    
    // Draw EXIT button (highlight jika selected)
    if (selectedButton == 1)
        exitButtonText->setOutlineThickness(3.f);  // Highlight
    window->draw(*exitButtonText);
    
    window->display();
}
```

**Input Handling - Mouse & Keyboard**:
```cpp
int Menu::handleInput() {
    sf::Event event;
    
    while (window->pollEvent(event)) {
        // MOUSE MOVE - detect hover
        if (event.type == sf::Event::MouseMoved) {
            sf::Vector2f mousePos(event.mouseMove.x, event.mouseMove.y);
            
            // Check collision dengan PLAY button
            if (playButtonGlobal.getGlobalBounds().contains(mousePos))
                selectedButton = 0;
            // Check collision dengan EXIT button
            else if (exitButtonGlobal.getGlobalBounds().contains(mousePos))
                selectedButton = 1;
        }
        
        // MOUSE CLICK
        if (event.type == sf::Event::MouseButtonPressed) {
            if (selectedButton == 0) return 1;   // PLAY
            if (selectedButton == 1) return -1;  // EXIT
        }
        
        // KEYBOARD - Arrow Up/Down
        if (event.type == sf::Event::KeyPressed) {
            if (event.key.code == sf::Keyboard::Key::Up || 
                event.key.code == sf::Keyboard::Key::W)
                selectedButton = 0;  // Select PLAY
            
            if (event.key.code == sf::Keyboard::Key::Down || 
                event.key.code == sf::Keyboard::Key::S)
                selectedButton = 1;  // Select EXIT
            
            // ENTER - confirm selection
            if (event.key.code == sf::Keyboard::Key::Enter) {
                if (selectedButton == 0) return 1;   // PLAY
                if (selectedButton == 1) return -1;  // EXIT
            }
        }
    }
    return 0;  // Continue menu
}
```

### Main Game Flow (main.cpp)

**Kode di main.cpp line 15-50**:
```cpp
int main() {
    // Create window
    sf::RenderWindow window({WINDOW_WIDTH, WINDOW_HEIGHT}, "Billiard Game");
    window.setFramerateLimit(60);
    
    // Load font
    sf::Font font;
    font.openFromFile("../assets/fonts/arial.ttf");
    
    // ===== MENU LOOP =====
    Menu menu(&window, font);
    int menuState = 0;  // 0=continue, 1=play, -1=exit
    
    while (menuState == 0) {
        menuState = menu.handleInput();  // Get button press
        menu.render();                   // Draw menu
    }
    
    if (menuState == -1) {
        window.close();
        return 0;  // Exit game
    }
    
    // ===== GAME LOOP =====
    Game game(&window);
    game.run();  // Start game
    
    window.close();
    return 0;
}
```

### Button Interaksi

| Aksi | Warna | Efek |
|------|-------|------|
| **PLAY** Normal | Hijau (#00C864) | - |
| **PLAY** Hover | Lebih terang | Outline muncul |
| **PLAY** Click | Hijau | Return 1 → Game start |
| **EXIT** Normal | Coklat (#8B6914) | - |
| **EXIT** Hover | Lebih terang | Outline muncul |
| **EXIT** Click | Coklat | Return -1 → Close app |

---

## 3. TRAPESIUM CUSHION

### 📍 File Cushion
**Lokasi**: `src/Table.cpp` (line 80-150)  
**Header**: `src/Table.h` (cushion definition)

### Total Cushion: 6 Buah

Meja billiard punya 6 cushion (trapesium):
- **3 di TOP** (left, center, right)
- **3 di BOTTOM** (left, center, right)

### Struktur TRAPESIUM

Setiap cushion adalah **ConvexShape dengan 4 poin** (trapesium):

```
Point 0 (TOP-IN) ─────────────────── Point 1 (TOP-OUT)
         ╱                                      ╲
        ╱     (Slope/Kemiringan)                ╲
       ╱                                          ╲
Point 3 (BOT-IN) ─────────────────── Point 2 (BOT-OUT)

Depth (kemiringan) = 20 pixel
Width = bervariasi sesuai posisi (85-250 pixel)
```

### Contoh: TOP-LEFT CUSHION

**Visualisasi**:
```
Meja position: (227, 143)

┌─────────────────────────────┐
│ (247, 143) P0               │
│   ╱                         │
│  ╱  Slope 20px              │
│ ╱                           │
│ (227, 163) P3               │
│                             │
│ [Trapesium shape]           │
└─────────────────────────────┘
```

**Kode di Table.cpp**:
```cpp
// TOP-LEFT CUSHION
sf::ConvexShape topLeftCushion;
topLeftCushion.setPointCount(4);

// P0: Ujung dalam (atas, mengarah ke meja)
topLeftCushion.setPoint(0, {55.f, -20.f});

// P1: Ujung luar (atas, keluar dari meja)
topLeftCushion.setPoint(1, {55.f, 20.f});

// P2: Ujung luar (bawah)
topLeftCushion.setPoint(2, {0.f, 20.f});

// P3: Ujung dalam (bawah)
topLeftCushion.setPoint(3, {0.f, -20.f});

// Position: Top-left corner dari table
topLeftCushion.setPosition(TABLE_X, TABLE_Y);
topLeftCushion.setFillColor(sf::Color(34, 139, 34));  // Dark green
```

### Semua 6 CUSHION

| No | Nama | Position (X, Y) | Width | Height | Kemiringan | Warna |
|---|------|-----------------|-------|--------|-----------|-------|
| 1 | **TOP-LEFT** | (227, 143) | 55px | 40px | 20px in/out | Hijau |
| 2 | **TOP-CENTER** | (640, 143) | 250px | 40px | 20px slope | Hijau |
| 3 | **TOP-RIGHT** | (1053, 143) | 55px | 40px | 20px in/out | Hijau |
| 4 | **BOT-LEFT** | (227, 577) | 55px | 40px | 20px in/out | Hijau |
| 5 | **BOT-CENTER** | (640, 577) | 250px | 40px | 20px slope | Hijau |
| 6 | **BOT-RIGHT** | (1053, 577) | 55px | 40px | 20px in/out | Hijau |

**Setup semua cushion di Table::Table()**:
```cpp
Table::Table() {
    // TOP-LEFT
    setupCushion(topLeftCushion, TABLE_X, TABLE_Y, 
                 {55.f, -20.f}, {55.f, 20.f}, {0.f, 20.f}, {0.f, -20.f});
    
    // TOP-CENTER (lebih panjang)
    setupCushion(topCenterCushion, TABLE_X + 110, TABLE_Y,
                 {250.f, -20.f}, {250.f, 20.f}, {0.f, 20.f}, {0.f, -20.f});
    
    // TOP-RIGHT
    setupCushion(topRightCushion, TABLE_X + TABLE_WIDTH - 55, TABLE_Y,
                 {55.f, -20.f}, {55.f, 20.f}, {0.f, 20.f}, {0.f, -20.f});
    
    // BOTTOM-LEFT, CENTER, RIGHT (sama seperti TOP tapi Y = TABLE_Y + TABLE_HEIGHT)
    setupCushion(botLeftCushion, TABLE_X, TABLE_Y + TABLE_HEIGHT, ...);
    setupCushion(botCenterCushion, TABLE_X + 110, TABLE_Y + TABLE_HEIGHT, ...);
    setupCushion(botRightCushion, TABLE_X + TABLE_WIDTH - 55, TABLE_Y + TABLE_HEIGHT, ...);
}
```

### Collision Detection dengan CUSHION

**Fungsi di Table.cpp**:
```cpp
void Table::checkCushionCollision(Ball& ball) {
    // Array semua 6 cushion
    std::vector<sf::ConvexShape*> cushions = {
        &topLeftCushion, &topCenterCushion, &topRightCushion,
        &botLeftCushion, &botCenterCushion, &botRightCushion
    };
    
    // Check setiap cushion
    for (auto cushion : cushions) {
        // Line-segment distance algorithm untuk collision
        float distance = getMinDistanceToConvexShape(ball.getPosition(), cushion);
        
        // Jika bola menyentuh cushion
        if (distance < BALL_RADIUS) {
            // Compute normal & reflect velocity
            sf::Vector2f normal = computeNormal(ball, cushion);
            ball.velocity = reflect(ball.velocity, normal) * CUSHION_BOUNCE;
        }
    }
}
```

### Bounce Physics

**Koefisien Bounce**:
```cpp
const float CUSHION_BOUNCE = 0.9f;  // 90% energy preserved

// Reflection formula:
// velocity_reflected = velocity - 2 * (velocity · normal) * normal
```

**Contoh**: Bola horizontal ke kanan, nabrak cushion atas:
```
SEBELUM:        SESUDAH (dengan CUSHION_BOUNCE = 0.9):
→ (10, 0)       ↓ (0, -9)  [magnitude * 0.9, arah tercermin]
```

### Visualisasi MEJA Lengkap

```
         ┌─ TOP-LEFT (55px wide)
         │
    ┌─────┬──────────────┬─────┐
    │╱ ╱  │              │  ╲ ╲│
    │ ╱ ╱ │ TOP-CENTER   │ ╲ ╲ │  Height: 434px
    ├─────┤  (250px)     ├─────┤
    │     │              │     │
    │     │              │     │
    ├─────┤              ├─────┤
    │     │              │     │  Width: 826px
    │     │              │     │
    ├─────┤              ├─────┤
    │ ╲ ╲ │ BOT-CENTER   │ ╱ ╱ │
    │╲ ╲  │  (250px)     │  ╱ ╱│
    └─────┴──────────────┴─────┘
         │
         └─ BOT-LEFT (55px wide)

6 Pocket di sudut & tengah:
● Top-Left (227, 143)      ● Top-Center (640, 143)     ● Top-Right (1053, 143)
● Bot-Left (227, 577)      ● Bot-Center (640, 577)     ● Bot-Right (1053, 577)
```

---

## 📊 RINGKASAN 3 POIN UTAMA

| Aspek | Detail | Lokasi |
|-------|--------|--------|
| **MEJA** | 826 × 434 pixel (scaled 0.7) | Config.h line 20-28 |
| **BOLA** | Radius 14 pixel (28 diameter) | Config.h line 16 |
| **MENU** | PLAY (Hijau) + EXIT (Coklat) | Menu.h/cpp, main.cpp line 20-50 |
| **CUSHION** | 6 trapesium (3 atas + 3 bawah) | Table.cpp line 80-150 |

---

**Last Updated**: 11 Desember 2025  
**Status**: ✅ Production Ready
