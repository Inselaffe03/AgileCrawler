//
// Created by Justus on 15.05.2025.
//

#ifndef FH_PROJEKT_CONSTANTS_H
#define FH_PROJEKT_CONSTANTS_H

// window dimensions
#define WINDOW_WIDTH 1600
#define WINDOW_HEIGHT 900

// Timing
#define FPS 60
#define PLAYER_SPEED 5

// Box2D
#define PPM 30.0f // Pixels per meter. Box2D uses metric units, so we need to define a conversion

// Math stuff
#define DEG_PER_RAD 57.2957795f // Angle: degrees per radians
#define PI 3.14159f

// Room scales
#define ROOM_HEIGHT 19
#define ROOM_WIDTH 33
#define TILE_SIZE 48
#define OFFSETX (WINDOW_WIDTH - ROOM_WIDTH * TILE_SIZE)/2
#define OFFSETY (WINDOW_HEIGHT - ROOM_HEIGHT * TILE_SIZE)/2

#define CHEST_OPEN_DISTANCE 4

#endif //FH_PROJEKT_CONSTANTS_H
