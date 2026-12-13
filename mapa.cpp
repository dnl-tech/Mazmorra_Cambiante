#include "juego.h"
#include <cmath>
#include <algorithm>
#include <utility>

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

Mazmorra::Mazmorra(bool variante) {
    conectar(0, 1);
    conectar(0, 2, Paso::Llave);
    conectar(2, 3);
    conectar(2, 5, variante ? Paso::Muro : Paso::Libre);
    conectar(3, 4, variante ? Paso::Libre : Paso::Muro);
    conectar(4, 5);
    conectar(4, 6, Paso::Altar);
    conectar(5, 7, Paso::Guardian);
    conectar(6, 7, Paso::Guardian);
}

void Mazmorra::conectar(int a, int b, Paso paso) {
    aristas[a].push_back({b, paso});
    aristas[b].push_back({a, paso});
}

bool Mazmorra::abierto(Paso paso, const Progreso &p, bool llave) {
    switch (paso) {
    case Paso::Llave:
        return p.puerta || llave;
    case Paso::Altar:
    case Paso::Muro:
        return p.altar;
    case Paso::Guardian:
        return p.guardian;
    default:
        return true;
    }
}

// BFS reconstruye la ruta con menos puertas hasta el siguiente objetivo.
std::vector<int> Mazmorra::ruta(int origen, int meta, const Progreso &p, bool llave) const {
    std::array<int, total> anterior;
    anterior.fill(-1);
    std::queue<int> pendientes;
    pendientes.push(origen);
    anterior[origen] = origen;
    while (!pendientes.empty()) {
        int actual = pendientes.front();
        pendientes.pop();
        if (actual == meta)
            break;
        for (auto c : aristas[actual]) {
            if (anterior[c.destino] != -1 || !abierto(c.paso, p, llave))
                continue;
            anterior[c.destino] = actual;
            pendientes.push(c.destino);
        }
    }
    std::vector<int> camino;
    if (anterior[meta] == -1)
        return camino;
    for (int i = meta; i != origen; i = anterior[i])
        camino.push_back(i);
    camino.push_back(origen);
    std::reverse(camino.begin(), camino.end());
    return camino;
}

// DFS ilumina todas las salas accesibles desde la actual.
void Mazmorra::visitar(int sala, const Progreso &p, bool llave, std::array<bool, total> &vistos) const {
    vistos[sala] = true;
    for (auto c : aristas[sala])
        if (!vistos[c.destino] && abierto(c.paso, p, llave))
            visitar(c.destino, p, llave, vistos);
}
std::array<bool, Mazmorra::total> Mazmorra::alcanzables(int origen, const Progreso &p,
                                                        bool llave) const {
    std::array<bool, total> vistos{};
    visitar(origen, p, llave, vistos);
    return vistos;
}

// Las sombras usan el mismo grafo que aparece en el minimapa.
void Partida::perseguirEntreSalas(float dt) {
    struct Traslado {
        int destino;
        std::unique_ptr<Enemigo> enemigo;
    };
    std::vector<Traslado> traslados;
    for (int id = 0; id < Mazmorra::total; ++id) {
        if (id == actual || salas[id].enemigos.empty())
            continue;
        auto ruta = mapa_.ruta(id, actual, progreso_, false);
        if (ruta.size() < 2)
            continue;
        const int siguiente = ruta[1];
        const auto rumbo = Mazmorra::plano[siguiente] - Mazmorra::plano[id];
        const Posicion salida{160 + rumbo.x * 146, 112 + rumbo.y * 98};
        auto &grupo = salas[id].enemigos;
        for (auto it = grupo.begin(); it != grupo.end();) {
            auto &enemigo = *it;
            if (enemigo->especie() != Especie::Sombra) {
                ++it;
                continue;
            }
            enemigo->mover(salida, dt, tiempo_);
            if (distancia(enemigo->lugar(), salida) > 2) {
                ++it;
                continue;
            }
            enemigo->entrar({160 - rumbo.x * 140, 112 - rumbo.y * 92});
            traslados.push_back({siguiente, std::move(enemigo)});
            it = grupo.erase(it);
        }
    }
    // Cada sombra puede cruzar como máximo una puerta durante una actualización.
    for (auto &traslado : traslados)
        salas[traslado.destino].enemigos.push_back(std::move(traslado.enemigo));
}