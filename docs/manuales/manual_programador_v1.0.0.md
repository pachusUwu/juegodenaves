---
tipo: manual
kicker: Manual del Programador
titulo: Juego de Naves en Consola
subtitulo: Actividad 8 – Programación Orientada a Objetos (class Nave)
proyecto: juegodenaves
actividad: Actividad 8 – LPR 2026
version: v1.0.0
salida: manual_programador_v1.0.0.pdf
---

**Autor:** Ian Quiroga – 5.º 3.ª · Cuenta de GitHub: [pachusUwu](https://github.com/pachusUwu) · Nombre visible: **IanQuiroga**

# 1. Propósito del documento

Este manual técnico describe el motor del **Juego de Naves en Consola**: sus clases, atributos y métodos, el bucle principal, la detección de colisiones, la gestión de memoria dinámica y la funcionalidad extra de **puntaje**. Está dirigido a quien necesite mantener o ampliar el juego.

# 2. Requisitos

| Elemento | Detalle |
|---|---|
| Sistema operativo | Windows 10/11 (usa `<windows.h>` y `<conio.h>`) |
| Compilador | g++ 16.1.0 (MSYS2 UCRT64) |
| Consola | Ventana de al menos 80 × 25 caracteres |
| Bibliotecas | `<iostream>`, `<string>`, `<vector>`, `<ctime>`, `<cctype>`, `<windows.h>`, `<conio.h>` |

> No compila en Linux ni en OnlineGDB por depender de la API de Windows (`SetConsoleCursorPosition`, `_kbhit`, `_getch`, `Sleep`).

# 3. Estructura del repositorio

```
juegodenaves/
├── .gitattributes  ├── .gitignore  ├── LICENSE  ├── README.md
├── docs/
│   ├── InformeEEST1_LPR2026_ACT08_QuirogaIan_v1.0.0.pdf
│   ├── CHANGELOG.md
│   └── manuales/manual_programador_v1.0.0.pdf, manual_usuario_v1.0.0.pdf
├── src/main.cpp
└── capturas/combate_consola.png, game_over.png, git_remote_dual.png
```

# 4. Diagrama de clases

```
+--------------------------------+   +----------------------+   +----------------------+
|              Nave              |   |      Asteroide       |   |         Bala         |
+--------------------------------+   +----------------------+   +----------------------+
| - nombre : string              |   | - x, y : int         |   | - x, y : int         |
| - x, y   : int                 |   +----------------------+   +----------------------+
| - vidas  : int                 |   | + Asteroide(x, y)    |   | + Bala(x, y)         |
| - puntaje: int   (extra)       |   | + getX(), getY()     |   | + getX(), getY()     |
+--------------------------------+   | + pintar(), borrar() |   | + mover()            |
| + Nave(nombre, x, y, vidas)    |   | + mover()            |   | + fueraDeRango()     |
| + getNombre(), getX(), getY()  |   +----------------------+   +----------------------+
| + getVidas(), getPuntaje()     |
| + reducirVida()                |
| + sumarPuntos(int)   (extra)   |
| + pintar(), borrar(), mover(c) |
+--------------------------------+
```

# 5. Referencia de la clase Nave

| Método | Descripción | Regla de encapsulamiento |
|---|---|---|
| `Nave(string, int, int, int)` | Constructor: nombre, posición inicial y vidas | Vidas ≤ 0 se corrigen a 1; puntaje = 0 |
| `reducirVida()` | Resta una vida | Nunca baja de 0 |
| `sumarPuntos(int puntos)` | Suma puntos al marcador | Ignora valores ≤ 0 |
| `mover(char tecla)` | Mueve con w/a/s/d dentro de los límites | x ∈ [2, 70], y ∈ [3, 20] |
| `pintar()` / `borrar()` | Dibuja / borra la nave de 5 × 3 caracteres | — |

# 6. Bucle principal

Cada iteración (≈ 30 ms):

1. Dibuja el HUD: piloto, vidas y puntaje.
2. Si hay una tecla (`_kbhit()`): espacio crea una `Bala`; w/a/s/d mueven la nave.
3. Mueve las balas y elimina las que salen de la pantalla (`delete` + `erase` + `i--`).
4. Cada `CUADROS_POR_PASO_ASTEROIDE` (3) cuadros mueve los asteroides.
5. Colisión Asteroide → Nave: resta una vida y reaparece el asteroide arriba.
6. Colisión Bala → Asteroide: destruye ambos y llama `sumarPuntos(10)`.
7. `Sleep(30)`. Si las vidas llegan a 0, termina el bucle.

# 7. Gestión de memoria

Los asteroides y balas se crean con `new` y se guardan en `vector<Asteroide*>` y `vector<Bala*>`. Reglas aplicadas:

- Antes de reemplazar un asteroide: `delete asteroides[i];`.
- Al eliminar una bala: `delete balas[i];` y luego `balas.erase(...)`.
- Al terminar el juego se recorren ambos vectores liberando todos los objetos.

# 8. Constantes configurables

| Constante | Valor | Efecto |
|---|---|---|
| `PUNTOS_POR_ASTEROIDE` | 10 | Puntos por asteroide destruido |
| `CUADROS_POR_PASO_ASTEROIDE` | 3 | Mayor valor = asteroides más lentos |
| Vidas iniciales | 3 | Tercer argumento del constructor |
| Cantidad de asteroides | 5 | Ciclo `for` inicial de `main()` |

# 9. Compilación

Todos los comandos se escriben en la terminal integrada de Visual Studio Code (**Ctrl + Ñ**), con la carpeta `juegodenaves` abierta en VS Code. No se usa CMD, PowerShell ni MSYS2 por fuera de VS Code.

```powershell
g++ src/main.cpp -o src/juegodenaves.exe
.\src\juegodenaves.exe
```

# 10. Cómo agregar una nueva funcionalidad

1. Si es un dato de la nave, agregarlo como atributo `private`.
2. Inicializarlo en el constructor.
3. Exponer solo los métodos `public` necesarios, validando los valores.
4. Llamarlos desde el bucle principal en el punto correspondiente.
5. Registrar el cambio en `docs/CHANGELOG.md` subiendo la versión MINOR.
