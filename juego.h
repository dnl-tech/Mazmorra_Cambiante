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

enum class Especie{ Sombra, Polilla, Baba, Escarabajo, Vigia };

class Enemigo{
protected:
    Posicion posicion;
    int vida, maxima;
    float velocidad;
    void avanzar(Posicion hacia, float dt);

public:
    Enemigo(Posicion donde, int salud, float rapidez);
    virtual ~Enemigo() = default;
    virtual void mover(Posicion jugador, float dt, float tiempo) = 0;
    virtual bool avisa() const { return false; }
    virtual Especie especie() const = 0;
    Posicion lugar() const { return posicion; }
    void entrar(Posicion puerta) { posicion = puerta; }
    int salud() const { return vida; }
    int saludMaxima() const { return maxima; }
    void herir(int golpes) { vida -= golpes; }
};

struct Aparicion {
    float segundo;
    Posicion posicion;
    Especie especie;

    bool operator<(const Aparicion &otra) const {
        return segundo > otra.segundo;
    }
};

class Partida{
    Mazmorra mapa_;


    public:
    explicit Partida(bool variante=false);
};