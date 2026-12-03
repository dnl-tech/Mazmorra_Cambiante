#include <iostream>
#include <SFML/Graphics.hpp>

using namespace std;

namespace {
using Color = sf::Color;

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
    sf::RenderWindow ventana(sf::VideoMode({800, 600}), "La Mazmorra Cambiante");
    ventana.setFramerateLimit(60);

        while (ventana.isOpen()) {
        while (auto evento = ventana.pollEvent()) {
            if (evento->is<sf::Event::Closed>()) {
                ventana.close();
            }
        }
        if (ventana.isOpen()) {
            ventana.clear(sf::Color(35, 30, 40));
            caja(ventana, 18, 72, 640, 448, {104, 88, 76});         
            caja(ventana, 26, 80, 624, 432, {52, 46, 43});          
            ficha(ventana, {400.f, 300.f}, 15.f, 30, {86, 217, 203});
            ventana.display();
        }
    }

    return 0;
}