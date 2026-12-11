#include "juego.h"
#include <algorithm>
#include <cmath>
#include <memory>
#include <stdexcept>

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

class Baba final: public Enemigo{
    float ciclo = 0;
    Posicion salto{};

    public:
    explicit Baba(Posicion p) : Enemigo(p, 2, 64) {}
    void mover(Posicion jugador, float dt, float tiempo) override;
    Especie especie() const override { return Especie::Baba;}
};

void Baba::mover(Posicion jugador, float dt, float){
    if(ciclo == 0)
        salto = direccion(posicion, jugador);
    if(ciclo < 0.48f)
        avanzar(salto, dt);
    ciclo += dt;
    if (ciclo >= 1.25f)
        ciclo = 0;
}

class Escarabajo final : public Enemigo{
    public:
    explicit Escarabajo(Posicion p) : Enemigo(p, 4, 26) {}
    void mover(Posicion jugador, float dt, float tiempo) override;
    Especie especie() const override {return Especie::Escarabajo; }
};

void Escarabajo::mover(Posicion jugador, float dt, float){
    Posicion diferencia = jugador - posicion;
    Posicion paso{};
    if(std::abs(diferencia.x) > std::abs(diferencia.y))
        paso.x = diferencia.x > 0 ? 1.f : -1.f;
    else if(diferencia.y != 0)
        paso.y = diferencia.y > 0 ? 1.f : -1.f;
    avanzar(paso, dt);
}

class Vigia final : public Enemigo{
    float fase = 0;
    Posicion rumbo{};

    public:
    explicit Vigia(Posicion p) : Enemigo(p, 26, 25) {}
    void mover(Posicion jugador, float dt, float tiempo) override;
    Especie especie() const override {return Especie::Vigia;}
    bool avisa() const override {return fase >= 2.1f && fase < 2.8f; }
    bool embiste() const {return fase >= 2.8f; }
};

void Vigia::mover(Posicion jugador, float dt, float){
    fase = std::fmod(fase + dt, 3.35f);
    if(avisa())
        return;
    if(embiste())
        avanzar(rumbo, dt * 4.5f);
    else{
        rumbo = direccion(posicion, jugador);
        avanzar(rumbo, dt);
    }
}