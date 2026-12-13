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

static std::unique_ptr<Enemigo> crearEnemigo(Aparicion a){
    switch(a.especie){
    case Especie::Sombra:
        return std::make_unique<Sombra>(a.posicion);
    case Especie::Polilla:
        return std::make_unique<Polilla>(a.posicion);
    case Especie::Baba:
        return std::make_unique<Baba>(a.posicion);
    case Especie::Escarabajo:
        return std::make_unique<Escarabajo>(a.posicion);
    case Especie::Vigia:
        return std::make_unique<Vigia>(a.posicion);
    }
    throw std::logic_error("Especie desconocida");
}

Oleada prepararOleada(int sala){
    Oleada oleada;
    if(sala == 0 || sala == 7)
        return oleada;
    if(sala == 6){
        oleada.push({0, {179, 90}, Especie::Vigia});
        oleada.push({1.5f, {80, 68}, Especie::Baba});
        oleada.push({2.5f, {262, 65}, Especie::Polilla});
        oleada.push({4, {252, 149}, Especie::Escarabajo});
        oleada.push({4.8f, {61, 160}, Especie::Polilla});
        oleada.push({7.2f, {255, 172}, Especie::Sombra});
        oleada.push({9.5f, {107, 175}, Especie::Sombra});
        oleada.push({12, {238, 80}, Especie::Baba});
        return oleada;
    }
    oleada.push({0, {225, 75}, Especie::Sombra});
    oleada.push({1.5f, {76, 162}, Especie::Baba});
    oleada.push({2.4f, {71, 70}, Especie::Polilla});
    oleada.push({5, {259, 49}, Especie::Sombra});
    oleada.push({6.5f, {245, 167}, Especie::Sombra});
    oleada.push({9, {94, 155}, Especie::Baba});
    if(sala != 1){
        oleada.push({0, {78, 149}, Especie::Sombra});
        oleada.push({1.2f, {244, 162}, Especie::Polilla});
        oleada.push({3.2f, {68, 52}, Especie::Escarabajo});
        oleada.push({8, {238, 58}, Especie::Escarabajo});
    }
    return oleada;
}

void incorporarEnemigos(float tiempo, Oleada &pendientes, GrupoEnemigos &enemigos){
    while(!pendientes.empty() && pendientes.top().segundo <= tiempo){
        enemigos.push_back(crearEnemigo(pendientes.top()));
        pendientes.pop();
    }
}

void Partida::combatir(float dt){
    auto &s = salas[actual];
    s.tiempo += dt;
    incorporarEnemigos(s.tiempo, s.oleada, s.enemigos);

    Enemigo *cercano = nullptr;
    float alcance = 94;
    for(auto &e : s.enemigos){
        e->mover(jugador, dt, s.tiempo);
        float d = distancia(companero(), e->lugar());
        if(d < alcance){
            alcance = d;
            cercano = e.get();
        }
    }

    if (cercano && recarga <= 0){
        impacto = cercano->lugar();
        brillo = 0.19f;
        recarga = progreso_.altar ? 0.36f : 0.55f;
        cercano->herir(1);
    }

    for(const auto &e : s.enemigos){
        if(e->salud() <= 0){
            ++bajas_;
            if(e->especie() == Especie::Vigia){
                progreso_.guardian = true;
                anunciar("Vigia vencido. Busca la brecha");
            }
        }else if(invulnerable <= 0 && distancia(jugador, e->lugar()) < (e->especie() == Especie::Vigia ? 15.f : 9.f)) {
            salud_ = std::max(0, salud_ - (e->especie() == Especie::Vigia ? 2 : 1));
            invulnerable = 1.25f;
            if(salud_ == 0)
                estado_ = Estado::Derrota;
        }
    }

    s.enemigos.erase(std::remove_if(s.enemigos.begin(),s.enemigos.end(),[](const auto &e)
    {return e->salud() <= 0;}),s.enemigos.end());
}