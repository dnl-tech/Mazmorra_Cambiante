#include <iostream>
#include <SFML/Graphics.hpp>
#include "juego.h"

using namespace std;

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
} 


int main() {
    sf::RenderWindow ventana(sf::VideoMode({920, 608}), "La Mazmorra Cambiante",
        sf::Style::Titlebar | sf::Style::Close);
        ventana.setFramerateLimit(60);
        ventana.setKeyRepeatEnabled(false);

        while (ventana.isOpen()) {
        while (auto evento = ventana.pollEvent()) {
            if (evento->is<sf::Event::Closed>()) {
                ventana.close();
            }
        }
        if (ventana.isOpen()) {
            ventana.clear(fondo);
            caja(ventana, 18, 72, 640, 448, pared);
            caja(ventana, 26, 80, 624, 432, {52, 46, 43});
            ficha(ventana, {400.f, 300.f}, 15.f, 30, turquesa);
            ventana.display();
        }
    }

    return 0;
}