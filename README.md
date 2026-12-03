# La Mazmorra Cambiante

Proyecto de Estructuras de Datos II y Programación II de la Universidad Autonoma de Aguascalientes.

Vamos a desarrollar un videojuego 2D en C++ con SFML. El jugador explorara ocho habitaciones con la ayuda de Kevin, un compañero que atacara a los enemigos cercanos. Para escapar, tendra que encontrar una llave, activar un altar que cambia los caminos y derrotar al guardian de la salida.

## Reparto del trabajo

- Pantalla y controles — [Daniel Alejandro Rodriguez Gonzalez] **`main.cpp`** 
- Mapa, habitaciones y puertas — [Emilio Axel Manzano Monjaraz] **`mapa.cpp`** 
- Enemigos y combate — [Leonardo Aaron Vazquez Nieto] **`enemigos.cpp`** 
- Jugador, inventario y objetivos — [Luis Manuel Romo Gonzalez] **`partida.cpp`** 

## Relacion con las materias

En Estructuras de Datos II usaremos un grafo para conectar las habitaciones y encontrar rutas. En Programación II usaremos herencia para que los enemigos compartan caracteristicas, como la vida, pero cada tipo tenga su propia forma de moverse.

## Archivos compartidos

- **`juego.h`** Cada integrante añadira las funciones o clases de su parte que necesiten usar los demas.

