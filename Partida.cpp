#include "juego.h"
#include <algorithm>
#include <cmath>
#include <utility>

int Inventario::cantidad(Objeto objeto) const {
    auto it = existencias.find(objeto);
    return it == existencias.end() ? 0 : it->second;
}

void Inventario::recoger(Objeto objeto) { recoger(objeto, 1); }
void Inventario::recoger(Objeto objeto, int unidades) {
    if (unidades>0)
    {
        existencias[objeto]+=unidades;
    }
}

bool Inventario::usar(Objeto objeto){
    if (cantidad(objeto)==0)
    {
        return false;
    }
    --existencias[objeto];
    return true;
}

Partida::Partida(bool variante) : mapa_(variante) {
    bolsa.recoger(Objeto::Pocion);
    prepararSala(0);
}

Posicion Partida::puntoInteres(int id) {
    if (id==1)
    {
        return {157, 82};
    }
    if (id==2||id==5)
    {
        return{105, 105};
    }
    return{160, 100};
}

void Partida::prepararSala(int id) {
    auto &s = salas[id];
    if (s.visitada)
    {
        return;
    }
    s.visitada = true;
    s.oleada = prepararOleada(id);
}

void Partida::anunciar(std::string texto) {
    textoAviso = std::move(texto);
    aviso = 2.6f;
}

void Partida::cruzar(const Conexion &puerta, Posicion rumbo) {
    if (!Mazmorra::abierto(puerta.paso, progreso_, bolsa.cantidad(Objeto::Llave) > 0))
    {
        if (puerta.paso == Paso::Llave)
        {
            anunciar("Necesitas la llave del jardin");
        }else if (puerta.paso == Paso::Guardian)
        {
            anunciar("Derrota al vigia para abrir");
        }else
        {
            anunciar("El altar controla este muro");
        }
        return;
    }

    if (puerta.paso == Paso::Llave && !progreso_.puerta)
    {
        bolsa.usar(Objeto::Llave);
        progreso_.puerta = true;
        anunciar("La llave abre el sello de cobre");
    }else
    {
        textoAviso.clear();
        aviso = 0;
    }
    actual=puerta.destino;
    jugador = {160 - rumbo.x * 134, 112 - rumbo.y * 85};
    invulnerable = std::max(invulnerable, 0.75f);
    brillo = 0;
    prepararSala(actual);
}


void Partida::caminar(Posicion movimiento, float dt) {
    auto rumbo = direccion({}, movimiento);
    auto p = jugador + rumbo * (82 * dt);
    jugador = {std::clamp(p.x, 12.f, 308.f), std::clamp(p.y, 12.f, 212.f)};
    Posicion lado{};
    if (std::abs(p.y- 112) <= 17)
    {
        if(p.x < 12)
        {
            lado.x = -1;
        }
        if(p.x > 308)
        {
            lado.x = 1;
        }
    }
    if (std::abs(p.x - 160) <= 17)
    {
       if(p.y < 12)
       {
           lado. y= -1;
       }
       if(p.y>212)
       {
           lado.y = 1;
       }
    }
    if (lado.x == 0 && lado.y == 0)
    {
        return;
    }
    for (auto c : mapa_.salidas(actual))
    {
        auto d= Mazmorra::plano[c.destino] - Mazmorra::plano[actual];
        if (d.x == lado.x && d.y == lado.y)
        {
            cruzar(c, lado);
            return;
        }
    }
}

Posicion Partida::companero() const {
    return jugador + Posicion{12.f + 2 * std::cos(tiempo_ * 3), -12.f + 2 * std::sin(tiempo_ * 4)};
}

void Partida::recogerCerca (){
    auto &s = salas[actual];
    if (s.recogido || distancia(jugador, puntoInteres(actual)) > 14)
    {
        return;
    }
    if (actual == 1)
    {
        bolsa.recoger(Objeto::Llave);
        s.recogido = true;
        anunciar("Llave obtenida. Vuelve al umbral");
    }else if (actual == 2 || actual == 5)
    {
        int unidades = actual == 5 ? 2 : 1;
        bolsa.recoger(Objeto::Pocion, unidades);
        s.recogido = true;
        anunciar(unidades == 2 ? "Dos pociones obtenidas. Usa Q para sanar" 
                             : "Pocion obtenida. Usa Q para sanar");
    }
}

void Partida::interactuar(){
    if (estado_ != Estado::Jugando || distancia(jugador, puntoInteres(actual))>25)
    {
        return;
    }
    if (actual == 4&& !progreso_.altar)
    {
        progreso_.altar=true;
        anunciar("Los muros ceden. Brasa ataca mas rapido");
    }
    if (actual == 7 && progreso_.guardian)
    {
        estado_ = Estado::Victoria;
    }
    
}

void Partida::beber(){
    if (estado_ != Estado::Jugando)
    {
        return;
    }if (salud_ == 6)
    {
        anunciar("Ya tienes la vida completa");
        return;
    }if (!bolsa.usar(Objeto::Pocion))
    {
        anunciar("Ya tienes la vida completa");
        return;
    }
    salud_ = std::min(6, salud_ + 3);
    anunciar("Pocion usada: +3 de vida");
}

void Partida::actualizar(float dt, Posicion movimiento){
    if (estado_ != Estado::Jugando || dt <= 0)
    {
        return;
    }
    tiempo_ += dt;
    invulnerable = std::max(0.f, invulnerable - dt );
    recarga -= dt;
    brillo = std::max(0.f, brillo - dt);
    aviso -= dt;
    caminar(movimiento, dt);
    recogerCerca();
    perseguirEntreSalas(dt);
    combatir(dt);
}

int Partida::objetivo() const {
    if (!progreso_.puerta)
    {
        return bolsa.cantidad(Objeto::Llave) > 0 ? 2 : 1;
    }if (!progreso_.altar)
    {
        return 4;
    }
    return progreso_.guardian ? 7 : 6;
}

int Partida::salasVisitadas() const {
    return int(std::count_if(salas.begin(), salas.end(), [](const Sala &s) { return s.visitada;}));
}