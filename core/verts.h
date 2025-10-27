#pragma once

float px = 0.5f / 64.0f; // padding

// U ranges per texture
float uGrass0  = 0.00f + px, uGrass1  = 0.25f - px; // top
float uDirt0   = 0.25f + px, uDirt1   = 0.50f - px; // sides
float uBottom0 = 0.50f + px, uBottom1 = 0.75f - px; // bottom

// V range
float v0 = 0.0f + px;
float v1 = 1.0f - px;


float vertices[] = {
    // positions          // normals           // texture coords

    // FRONT (Dirt)
    -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  uDirt0, v0, // Bottom-left
     0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  uDirt1, v0, // Bottom-right
     0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  uDirt1, v1, // Top-right
     0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  uDirt1, v1, // Top-right
    -0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  uDirt0, v1, // Top-left
    -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  uDirt0, v0, // Bottom-left

    // BACK (Dirt)
    -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  uDirt0, v0,
     0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  uDirt1, v1,
     0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  uDirt1, v0,
     0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  uDirt1, v1,
    -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  uDirt0, v0,
    -0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  uDirt0, v1,

    // LEFT (Dirt)
    -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  uDirt1, v1,
    -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  uDirt0, v0,
    -0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  uDirt0, v1,
    -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  uDirt0, v0,
    -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  uDirt1, v1,
    -0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  uDirt1, v0,

    // RIGHT (Dirt)
     0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  uDirt1, v1,
     0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  uDirt0, v1,
     0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  uDirt0, v0,
     0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  uDirt0, v0,
     0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  uDirt1, v0,
     0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  uDirt1, v1,

    // BOTTOM (Dirt bottom)
    -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  uBottom0, v1,
     0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  uBottom1, v0,
     0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  uBottom1, v1,
     0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  uBottom1, v0,
    -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  uBottom0, v1,
    -0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  uBottom0, v0,

    // TOP (Grass)
    -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  uGrass0, v1,
     0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  uGrass1, v1,
     0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  uGrass1, v0,
     0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  uGrass1, v0,
    -0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  uGrass0, v0,
    -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  uGrass0, v1
};


