# La Mazmorra Cambiante

Proyecto final de Estructuras de Datos II y Programación II, Universidad Autonoma de Aguascalientes.

Es un videojuego 2D en C++ con SFML. El jugador explora ocho habitaciones con Brasa, un compañero que ataca a los enemigos cercanos. Para escapar hay que recoger la llave del jardin, abrir la puerta de cobre, activar el altar (que cambia los caminos), vencer al vigia y salir por el portal. Cada partida nueva alterna entre dos variantes del mapa.

## Reparto del trabajo

- Pantalla: Daniel Alejandro Rodriguez Gonzalez `main.cpp`
- Mapa: Emilio Axel Manzano Monjaraz `mapa.cpp`
- Enemigos: Leonardo Aaron Vazquez Nieto `enemigos.cpp`
- Partida: Luis Manuel Romo Gonzalez `Partida.cpp`
- Cabecera compartida: todos, `juego.h`
- Apoyo general: Joshua Alejandro Bravo Gonzalez

`juego.h` lo trabajamos entre todos. Cada quien declara ahi las clases y funciones de su parte que los demas necesitan usar.

## Estructuras de Datos II

- **Grafo:** conecta las habitaciones. Cada puerta tiene un tipo (libre, llave, muro, altar o guardián) que decide si se puede cruzar.
- **BFS (con una cola):** calcula la ruta con menos puertas hasta el siguiente objetivo. Se dibuja en el minimapa y tambien hace que las sombras sigan al jugador entre habitaciones.
- **DFS:** marca las habitaciones que se pueden alcanzar con el progreso actual.
- **Montículo (cola de prioridad):** decide que enemigo aparece primero en cada oleada.
- **Tabla hash:** guarda el inventario (llaves y pociones).

## Programación II

- **Herencia:** las cinco especies de enemigos heredan de `Enemigo`.
- **Polimorfismo:** cada especie redefine `mover`, y el juego lo llama mediante punteros a la clase base.
- **Sobrecarga:** `Inventario::recoger` tiene dos versiones, y `Posicion` sobrecarga los operadores `+`, `-` y `*`.

## Cómo compilar y ejecutar

Necesitas Windows de 64 bits y MSYS2 en `C:\msys64`. Probado con g++ 16.2 y SFML 3.1.

1. Clona el repositorio y entra a la carpeta:

```sh
git clone https://github.com/dnl-tech/Mazmorra_Cambiante.git
cd Mazmorra_Cambiante
```

2. Compila:

```sh
g++ -std=c++17 main.cpp mapa.cpp enemigos.cpp Partida.cpp -o juego -lsfml-graphics -lsfml-window -lsfml-system
```

3. Ejecuta y pulsa **Enter** para empezar:

```sh
./juego
```

El juego usa la fuente Consolas que ya trae Windows, asi que no hay que agregar archivos de fuente. Si la compilación falla, revisa que estes en la terminal **UCRT64** y que SFML este instalado. Cierra el juego antes de volver a compilar.

## Controles

| Tecla | Acción |
| --- | --- |
| WASD o flechas | Moverse. Las puertas verdes se cruzan por el centro. |
| E | Activar el altar o salir por el portal |
| Q | Beber una poción (recupera hasta 3 de vida) |
| Esc | Pausar o continuar |
| R en pausa / Enter al terminar | Reiniciar la partida |

## Archivos

| Archivo | Contenido |
| --- | --- |
| `juego.h` | Cabecera compartida con las clases y estructuras |
| `mapa.cpp` | Grafo de habitaciones, BFS, DFS y persecucion de enemigos entre salas |
| `enemigos.cpp` | Enemigos, oleadas y combate |
| `Partida.cpp` | Movimiento, inventario, puertas y condiciones de victoria y derrota |
| `main.cpp` | Ventana, teclado, dibujo, portada, pausa y minimapa |
