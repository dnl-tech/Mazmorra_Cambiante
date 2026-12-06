#include "juego.h"
#include <algorithm>
#include <cmath>

class Sombra final : public Enemigo{
    public:
    explicit Sombra(Posicion p) : Enemigo(p, 2, 25){}
    void mover(Posicion jugador, float dt, float tiempo) override;
    Especie especie() const override {return Especie::Sombra; }
};

Enemigo::Enemigo(Posicion donde, int salud, float rapidez)
    : posicion(donde), vida(salud), maxima(salud), velocidad(rapidez) {}
  
void Enemigo::avanzar(Posicion hacia, float dt){
    posicion = posicion + hacia * (velocidad * dt);
    posicion.x = std::clamp(posicion.x, 12.f, 308.f);
    posicion.y = std::clamp(posicion.y, 12.f, 212.f);
}    

void Sombra::mover(Posicion jugador, float dt, float){
    avanzar(direccion(posicion, jugador), dt);
}

class Polilla final : public Enemigo{
    public:
    explicit Polilla(Posicion p) : Enemigo(p, 2, 34) {}
    void mover(Posicion jugador, float dt, float tiempo) override;
    Especie especie() const override { return Especie::Polilla; }
};

void Polilla::mover(Posicion jugador, float dt, float tiempo){
    const auto frente = direccion(posicion, jugador);
    const Posicion lado{ -frente.y, frente.x};
    avanzar(frente + lado * (0.8f* std::sin(tiempo * 4)),dt);
}