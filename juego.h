#pragma once
#include <array>
#include <string_view>
#include <vector>
#include <queue>
#include <string>
#include <unordered_map>
#include <memory>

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
    const std::vector<Conexion> &salidas(int sala) const { return aristas.at(sala); }
    std::array<bool, total> alcanzables(int origen, const Progreso &, bool llevaLlave) const;
    
private:
    std::array<std::vector<Conexion>, total> aristas;
    void conectar(int a, int b, Paso paso = Paso::Libre);
    void visitar(int sala, const Progreso &, bool llave, std::array<bool, total> &vistos) const;
};

//Objetos que se pueden recoger y usar en la partida
enum class Objeto{Llave, Pocion};
class Inventario{
    std::unordered_map<Objeto, int>existencias;

    public:
    int cantidad(Objeto objeto) const;
    void recoger(Objeto objeto);
    void recoger(Objeto objeto, int unidades);
    bool usar(Objeto objeto);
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

using Oleada=std::priority_queue<Aparicion>;
using GrupoEnemigos=std::vector<std::unique_ptr<Enemigo>>;

Oleada prepararOleada(int sala);
void incorporarEnemigos(float tiempo, Oleada &pendientes, GrupoEnemigos &enemigos);

enum class Estado{Jugando, Victoria, Derrota};
struct Sala
{
    bool visitada=false, recogido=false;
    float tiempo=0;
    GrupoEnemigos enemigos;
    Oleada oleada;

};

class Partida{
    Mazmorra mapa_;
    std::array<Sala, Mazmorra::total>salas;
    Progreso progreso_;
    Inventario bolsa;
    Estado estado_=Estado::Jugando;
    int actual= 0, salud_= 6, bajas_ = 0;
    float tiempo_ = 0, invulnerable = 0, recarga = 0, brillo = 0, aviso = 0;
    Posicion jugador{160, 143}, impacto{};
    std::string textoAviso;
    void prepararSala(int id);
    void caminar(Posicion movimiento, float dt);
    void cruzar(const Conexion &puerta, Posicion sentido);
    void combatir(float dt);
    void perseguirEntreSalas(float dt);
    void recogerCerca();
    void anunciar(std::string texto);

    public:
    explicit Partida(bool variante=false);
    void actualizar(float dt, Posicion movimiento={});
    void interactuar();
    void beber();
    const Mazmorra &mapa() const{return mapa_;}
    const Progreso &progreso() const{return progreso_;}
    const Inventario &inventario() const {return bolsa;}
    const Sala &sala() const{return salas[actual];}
    int numeroSala() const{return actual;}
    int salud() const{return salud_;}
    int bajas() const{return bajas_;}
    int objetivo() const;
    int salasVisitadas() const;
    float tiempo() const{return tiempo_;}
    float inmunidad() const{return invulnerable;}
    float destello() const{return brillo;}
    Posicion blanco() const {return impacto;}
    Posicion lugar() const {return jugador;}
    Posicion companero() const;
    Estado estado () const{return estado_;}
    std::string_view mensaje() const{return aviso>0? std::string_view(textoAviso) : std::string_view{};}
    static Posicion puntoInteres(int id);
};