#include <iostream>
#include <SFML/Graphics.hpp>
#include "juego.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>

using namespace std;

enum class Pantalla { Portada, Juego, Pausa };

namespace {
using Color = sf::Color;

const Color fondo{31, 25, 23}, pared{104, 88, 76}, blanco{251, 238, 216}, gris{204, 184, 162};
const Color verde{170, 202, 116}, oro{245, 203, 103}, rojo{241, 119, 112};
const Color turquesa{86, 217, 203}, naranja{255, 143, 62}, violeta{180, 153, 223};

sf::Vector2f enPantalla(Posicion p) {
    return {18 + 2 * p.x, 72 + 2 * p.y};
}

void caja(sf::RenderTarget &ventana, float x, float y, float ancho, float alto, Color color) {
    sf::RectangleShape forma({ancho, alto});
    forma.setPosition({x, y});
    forma.setFillColor(color);
    ventana.draw(forma);
}

void ficha(sf::RenderTarget &ventana, sf::Vector2f centro, float radio, unsigned lados, Color color) {
    sf::CircleShape forma(radio, lados);

    forma.setOrigin({radio, radio});
    forma.setPosition(centro);
    forma.setFillColor(color);
    ventana.draw(forma);
}

void texto(sf::RenderTarget &ventana, const sf::Font &fuente, float x, float y, std::string_view contenido, unsigned tam, Color color) {
    sf::Text t(fuente, sf::String::fromUtf8(contenido.begin(), contenido.end()), tam);
    t.setFillColor(color);
    t.setPosition({x, y});
    ventana.draw(t);
}

void dibujarEnemigo(sf::RenderTarget &ventana, const Enemigo &e) {
    auto p = enPantalla(e.lugar());
    switch (e.especie()) {
    case Especie::Sombra:
        ficha(ventana, p, 12, 4, violeta);
        break;
    case Especie::Polilla:
        ficha(ventana, {p.x - 6, p.y}, 9, 3, rojo);
        ficha(ventana, {p.x + 6, p.y}, 9, 3, rojo);
        break;
    case Especie::Baba:
        ficha(ventana, p, 12, 24, verde);
        break;
    case Especie::Escarabajo:
        ficha(ventana, p, 14, 6, oro);
        caja(ventana, p.x - 1, p.y, 2, 12, pared);
        break;
    case Especie::Vigia: {
        if (e.avisa())
            ficha(ventana, p, 29, 4, oro);
        ficha(ventana, p, 21, 6, rojo);
        caja(ventana, p.x - 19, p.y - 31, 38, 4, pared);
        caja(ventana, p.x - 19, p.y - 31, 38.f * e.salud() / e.saludMaxima(), 4, rojo);
        break;
    }
    }
    caja(ventana, p.x - 6, p.y - 3, 3, 3, fondo);
    caja(ventana, p.x + 3, p.y - 3, 3, 3, fondo);
}

void dibujarSala(sf::RenderTarget &ventana, const Partida &partida) {
    static const Color pisos[] = {
        {52, 46, 43}, {44, 58, 44}, {72, 44, 34}, {42, 50, 63},
        {50, 49, 61}, {64, 57, 51}, {63, 39, 44}, {38, 56, 55}
    };

    int id = partida.numeroSala();
    caja(ventana, 18, 72, 640, 448, pared);
    caja(ventana, 26, 80, 624, 432, pisos[id]);

    for (int y= 1; y< 9; ++y)
       for (int x= 1; x< 13; ++x)                                                        
            caja (ventana, 18+48 * x, 72+48 * y, 3, 2, pared);

        for (auto salida : partida.mapa().salidas(id)) {
            auto lado =Mazmorra::plano[salida.destino] - Mazmorra::plano[id];
            auto p= enPantalla({160 + lado.x * 158, 112 + lado.y * 110});
            bool libre = Mazmorra::abierto(salida.paso, partida.progreso(),partida.inventario().cantidad(Objeto::Llave) > 0);
            float w = lado.x == 0 ? 68.f : 8.f, h = lado.x == 0 ? 8.f : 68.f;
            caja(ventana, p.x - w / 2, p.y - h / 2, w, h, libre ? verde : rojo);
    }

        auto obj = enPantalla(Partida::puntoInteres(id));
        if (id == 1 && !partida.sala().recogido) {
        ficha(ventana, obj, 7, 16, oro);
        caja(ventana, obj.x, obj.y - 2, 17, 4, oro);
        caja(ventana, obj.x + 12, obj.y, 3, 7, oro);
    }

        if ((id == 2 || id == 5) && !partida.sala().recogido) {
        caja(ventana, obj.x - 7, obj.y - 7, 14, 16, verde);
        caja(ventana, obj.x - 3, obj.y - 12, 6, 5, blanco);
    }

        if (id == 4 || id == 7) {
        Color c= (id == 7 || partida.progreso().altar) ? verde : oro;
        ficha(ventana, obj, 22, 4, c);
        ficha(ventana, obj, 15, 4, pisos[id]);
        if (id == 4)
        ficha(ventana, obj, 7, 4, c);
    }

        for (const auto &enemigo : partida.sala().enemigos)dibujarEnemigo(ventana, *enemigo);

        auto j= enPantalla(partida.lugar()), b = enPantalla(partida.companero());
        ficha(ventana, j, 13, 24, partida.inmunidad() > 0 ? blanco : turquesa);
        caja(ventana, j.x - 5, j.y - 3, 3, 3, fondo);
        caja(ventana, j.x + 2, j.y - 3, 3, 3, fondo);
        ficha(ventana, b, 8, 4, naranja);

        if (partida.destello() > 0) {
        sf::Vertex linea[] = {{b, naranja, {}}, {enPantalla(partida.blanco()), blanco, {}}};
        ventana.draw(linea, 2, sf::PrimitiveType::Lines);
    }
}
        sf::Vector2f casilla(int id) {
        return {702 + 48 * Mazmorra::plano[id].x, 235 + 38 * Mazmorra::plano[id].y};
        }

        void tramo(sf::RenderTarget &ventana, int origen, int destino, Color c) {
        auto a = casilla(origen), b = casilla(destino);
        caja(ventana, std::min(a.x, b.x) - 1, std::min(a.y, b.y) - 1, std::abs(a.x - b.x) + 3, std::abs(a.y - b.y) + 3, c);
}


        void dibujarMapa(sf::RenderTarget &ventana, const Partida &partida) {
        int sala = partida.numeroSala();
        bool llave = partida.inventario().cantidad(Objeto::Llave) > 0;
        auto visibles = partida.mapa().alcanzables(sala, partida.progreso(), llave);

        for (int i = 0; i < Mazmorra::total; ++i)
            for (auto c : partida.mapa().salidas(i))
                if (c.destino > i)
                tramo(ventana, i, c.destino, pared);

        auto ruta = partida.mapa().ruta(sala, partida.objetivo(), partida.progreso(), llave);
            for (std::size_t i = 1; i < ruta.size(); ++i)
            tramo(ventana, ruta[i - 1], ruta[i], oro);

        for (int i = 0; i < Mazmorra::total; ++i) {
        auto p = casilla(i);
        caja(ventana, p.x - 7, p.y - 7, 14, 14, visibles[i] ? gris : pared);
            if (i == sala)
            ficha(ventana, p, 6, 20, turquesa);
                if (i == partida.objetivo())
                ficha(ventana, p, 3, 4, oro);
    }
}

        const char *siguienteObjetivo(int sala) {
        switch (sala) {
        case 1:
        return "Recoge la llave en el jardin.";
        case 2:
        return "Vuelve al umbral y cruza la puerta del este.";
        case 4:
        return "Acercate al altar y pulsa E.";
        case 6:
        return "Derrota al vigia. Esquiva cuando brille.";
        default:
        return "Acercate al portal de la brecha y pulsa E.";
    }
}

        void panel(sf::RenderTarget &ventana, const sf::Font &fuente, const Partida &partida) {
        texto(ventana, fuente, 18, 16, Mazmorra::nombres[partida.numeroSala()], 31, blanco);
        texto(ventana, fuente, 510, 32, "Sala " + std::to_string(partida.numeroSala() + 1) + " de 8", 17, gris);

        texto(ventana, fuente, 682, 77, "Vida", 20, blanco);
        for (int i = 0; i < 6; ++i)
        caja(ventana, 683 + i * 28, 111, 22, 9, i < partida.salud() ? rojo : pared);

        texto(ventana, fuente, 682, 140,"Llaves  " + std::to_string(partida.inventario().cantidad(Objeto::Llave)), 17, oro);
        texto(ventana, fuente, 775, 140,"Pociones  " + std::to_string(partida.inventario().cantidad(Objeto::Pocion)), 17, verde);

        texto(ventana, fuente, 682, 189, "Mapa", 20, blanco);
        dibujarMapa(ventana, partida);
        texto(ventana, fuente, 682, 292, "Turquesa: tu   /   Oro: meta", 14, gris);

        texto(ventana, fuente, 682, 344, "Objetivos", 20, blanco);
        const bool hechos[] = {partida.progreso().puerta, partida.progreso().altar, partida.progreso().guardian};
        const char *nombres[] = {"Abrir la puerta", "Activar el altar", "Vencer al vigia"};
        for (int i = 0; i < 3; ++i) {
        caja(ventana, 685, 390 + i * 32, 10, 10, hechos[i] ? verde : pared);
        texto(ventana, fuente, 706, 382 + i * 32, nombres[i], 17, hechos[i] ? verde : gris);
    }

        auto mensaje = partida.mensaje();
        texto(ventana, fuente, 18, 535, mensaje.empty() ? std::string_view(siguienteObjetivo(partida.objetivo())) : mensaje, 19, mensaje.empty() ? blanco : oro);
        texto(ventana, fuente, 18, 572,"Flechas o WASD   Moverse       E   Activar       Q   Curarse       Esc   Pausa", 15, gris);
}
} 

        void dibujar(sf::RenderTarget &ventana, const sf::Font &fuente, const Partida &partida,
        Pantalla pantalla) {
        ventana.clear(fondo);
        if (pantalla == Pantalla::Portada) {
        ficha(ventana, {104, 146}, 27, 24, turquesa);
        ficha(ventana, {141, 121}, 13, 4, naranja);
        texto(ventana, fuente, 73, 201, "La mazmorra cambiante", 47, blanco);
        texto(ventana, fuente, 76, 295, "Explora ocho salas, abre los sellos y encuentra la salida.",21, gris);
        texto(ventana, fuente, 76, 335, "Brasa dispara cuando te acercas a un enemigo.", 20, gris);
        texto(ventana, fuente, 76, 441, "Enter para jugar", 24, oro);
        return;
    }

    dibujarSala(ventana, partida);
    panel(ventana, fuente, partida);
    if (pantalla != Pantalla::Pausa && partida.estado() == Estado::Jugando)
    return;

    caja(ventana, 125, 201, 445, 126, fondo);
    const char *titulo = "Pausa";
    const char *accion = "Esc para continuar   /   R para reiniciar";
    if (partida.estado() != Estado::Jugando) {
        titulo = partida.estado() == Estado::Victoria ? "Escapaste CRACK" : "Te quedaste sin vida";
        accion = "Enter para volver a jugar";
    }
    texto(ventana, fuente, 151, 218, titulo, 30, blanco);
    texto(ventana, fuente, 152, 277, accion, 18, oro);
}

using Tecla = sf::Keyboard::Key;
bool pulsada(Tecla a, Tecla b) {
return sf::Keyboard::isKeyPressed(a) || sf::Keyboard::isKeyPressed(b);
}


int main() {
        const char *windows = std::getenv("WINDIR");
        std::string directorio = windows ? windows : "C:/Windows";
        sf::Font fuente;
        if (!fuente.openFromFile(directorio + "/Fonts/consola.ttf")) {
        std::cerr << "No se pudo abrir la fuente Consola de Windows.\n";
        return 1;
        }


        sf::RenderWindow ventana(sf::VideoMode({920, 608}), "La Mazmorra Cambiante",sf::Style::Titlebar | sf::Style::Close);
        ventana.setFramerateLimit(60);
        ventana.setKeyRepeatEnabled(false);

        sf::Clock reloj;
        Pantalla pantalla = Pantalla::Portada;
        bool variante = false;
        Partida partida(variante);
        

        while (ventana.isOpen()) {
        float dt = std::min(reloj.restart().asSeconds(), 0.05f);
        while (auto evento = ventana.pollEvent()) {
        if (evento->is<sf::Event::Closed>())
            ventana.close();
                if (evento->is<sf::Event::FocusLost>() && pantalla == Pantalla::Juego &&partida.estado() == Estado::Jugando)
                pantalla = Pantalla::Pausa;

            auto tecla = evento->getIf<sf::Event::KeyPressed>();
            if (!tecla)
                continue;
            bool final = partida.estado() != Estado::Jugando;
            if ((tecla->code == Tecla::Enter && (pantalla == Pantalla::Portada || final)) ||
                (tecla->code == Tecla::R && pantalla == Pantalla::Pausa)) {
                variante = !variante;
                partida = Partida(variante);
                pantalla = Pantalla::Juego;
            } else if (tecla->code == Tecla::Escape) {
                if (pantalla == Pantalla::Portada)
                    ventana.close();
                else if (final)
                    pantalla = Pantalla::Portada;
                else
                    pantalla = pantalla == Pantalla::Pausa ? Pantalla::Juego : Pantalla::Pausa;
            } else if (pantalla == Pantalla::Juego) {
                if (tecla->code == Tecla::E)
                    partida.interactuar();
                if (tecla->code == Tecla::Q)
                    partida.beber();
            }
        }

                if (!ventana.isOpen())
            break;
        if (pantalla == Pantalla::Juego) {
            Posicion movimiento{};
            if (pulsada(Tecla::W, Tecla::Up))
                --movimiento.y;
            if (pulsada(Tecla::S, Tecla::Down))
                ++movimiento.y;
            if (pulsada(Tecla::A, Tecla::Left))
                --movimiento.x;
            if (pulsada(Tecla::D, Tecla::Right))
                ++movimiento.x;
            partida.actualizar(dt, movimiento);
        }
        dibujar(ventana, fuente, partida, pantalla);
        ventana.display();
    }
    return 0;
}

