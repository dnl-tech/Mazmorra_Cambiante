#include "juego.h"
#include <cmath>

float distancia(Posicion a, Posicion b) { return std::hypot(a.x - b.x, a.y - b.y); }

Posicion direccion(Posicion origen, Posicion destino) {
    const float longitud = distancia(origen, destino);
    return longitud > 0.001f ? (destino - origen) * (1.f / longitud) : Posicion{};
}

const std::array<std::string_view, 8> Mazmorra::nombres = {
    "El umbral",     "Jardín de ceniza", "La forja",       "Pozo lunar",
    "Altar del eco", "Galería de sal",   "Nido del vigía", "La brecha"};
const std::array<Posicion, 8> Mazmorra::plano = {
    {{0, 1}, {0, 0}, {1, 1}, {1, 0}, {2, 0}, {2, 1}, {3, 0}, {3, 1}}};

void Mazmorra::conectar(int a, int b, Paso paso) {
    aristas[a].push_back({b, paso});
    aristas[b].push_back({a, paso});
}