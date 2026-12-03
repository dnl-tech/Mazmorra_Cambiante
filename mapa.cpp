#include "juego.h"
#include <cmath>

float distancia(Posicion a, Posicion b) { return std::hypot(a.x - b.x, a.y - b.y); }

Posicion direccion(Posicion origen, Posicion destino) {
    const float longitud = distancia(origen, destino);
    return longitud > 0.001f ? (destino - origen) * (1.f / longitud) : Posicion{};
}