#pragma once
#include <array>
#include <string_view>
#include <vector>
#include <queue>

// El mapa representa cada habitación con un número del 0 al 7.
struct Posicion {
    float x = 0, y = 0;
    Posicion operator+(Posicion otra) const { return {x + otra.x, y + otra.y}; }
    Posicion operator-(Posicion otra) const { return {x - otra.x, y - otra.y}; }
    Posicion operator*(float escala) const { return {x * escala, y * escala}; }
};

float distancia(Posicion a, Posicion b);
Posicion direccion(Posicion origen, Posicion destino);

enum class Paso { Libre, Llave, Muro, Altar, Guardian };

struct Conexion {
    int destino;
    Paso paso;
};
struct Progreso {
    bool puerta = false, altar = false, guardian = false;
};

class Mazmorra {
public:
    static constexpr int total = 8;
    static const std::array<std::string_view, total> nombres;
    static const std::array<Posicion, total> plano;
    explicit Mazmorra(bool variante = false);
    static bool abierto(Paso paso, const Progreso &progreso, bool llevaLlave = false);
    std::vector<int> ruta(int origen, int meta, const Progreso &, bool llevaLlave) const;
    
private:
    std::array<std::vector<Conexion>, total> aristas;
    void conectar(int a, int b, Paso paso = Paso::Libre);
};