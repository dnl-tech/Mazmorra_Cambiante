#include <iostream>
#include <SFML/Graphics.hpp>

using namespace std;

int main() {
    sf::RenderWindow ventana(sf::VideoMode({800, 600}), "La Mazmorra Cambiante");
    ventana.setFramerateLimit(60);

    sf::CircleShape jugador(15.f);
    jugador.setFillColor(sf::Color(86, 217, 203));
    jugador.setOrigin({15.f, 15.f});
    jugador.setPosition({400.f, 300.f});

    while (ventana.isOpen()) {
        while (auto evento = ventana.pollEvent()) {
            if (evento->is<sf::Event::Closed>()) {
                ventana.close();
            }
        }
        if (ventana.isOpen()) {
            ventana.clear(sf::Color(35, 30, 40));
            ventana.draw(jugador);
            ventana.display();
        }
    }

    return 0;
}