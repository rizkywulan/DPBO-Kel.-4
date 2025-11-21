# BILLIARD DPBO KELOMPOK 4

# Install SFML versi 3.0.2

# Folder
1. src -> tempat simpen source code
2. assets -> tempat simpen gambar
3. lib -> library

# Cara COMPILE
Linux : g++ main.cpp Game.cpp ball.cpp Cuestick.cpp Table.cpp \
    -o biliard \
    -lsfml-graphics -lsfml-window -lsfml-system
Windows : g++ main.cpp Game.cpp ball.cpp Cuestick.cpp Table.cpp ^
    -o billiard.exe ^
    -lsfml-graphics -lsfml-window -lsfml-system

# Cara RUN
abis di-compile pasti muncul file biliard/billiard.exe, terus run
Linux : ./biliard
Windows : .\billiard.exe