#pragma once
#include <array>
#include <string_view>
#include <vector>

// El mapa representa cada habitación con un número del 0 al 7.
struct Posicion {
    float x = 0, y = 0;
    Posicion operator+(Posicion otra) const { return {x + otra.x, y + otra.y}; }
    Posicion operator-(Posicion otra) const { return {x - otra.x, y - otra.y}; }
    Posicion operator*(float escala) const { return {x * escala, y * escala}; }
};

float distancia(Posicion a, Posicion b);
Posicion direccion(Posicion origen, Posicion destino);

class Mazmorra {
public:
    static constexpr int total = 8;
    static const std::array<std::string_view, total> nombres;
    static const std::array<Posicion, total> plano;
};