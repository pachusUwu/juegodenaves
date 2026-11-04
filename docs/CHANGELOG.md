# Changelog – juegodenaves

Todos los cambios importantes de este proyecto se documentan en este archivo.
El formato se basa en [Keep a Changelog](https://keepachangelog.com/es-ES/1.1.0/) y el proyecto usa [Versionado Semántico](https://semver.org/lang/es/).

## [1.0.0] - 2026-11-04

### Agregado
- **Funcionalidad extra: sistema de puntaje.** Atributo privado `puntaje`, métodos `getPuntaje()` y `sumarPuntos(int)`, +10 puntos por asteroide destruido, puntaje en el HUD y en la pantalla final.
- Constructor `Nave(string _nombre, int _x, int _y, int _vidas)` con el nombre del piloto.
- Constante `CUADROS_POR_PASO_ASTEROIDE` para regular la velocidad de los asteroides.
- Documentación: informe APA v7, manual del programador, manual del usuario, README.

### Corregido
- Fuga de memoria al reemplazar asteroides (`delete` antes de cada `new`) y liberación de todos los objetos al finalizar.
- Se salteaba una bala al borrar elementos del `vector` (`i--` después de `erase`).
- `reducirVida()` ya no permite vidas negativas.
- Texto de la pantalla de *game over* reorganizado para que no se corte.

## [0.1.0] - 2026-10-15

### Agregado
- Motor base del juego (clases `Nave`, `Asteroide`, `Bala`) transcripto de la guía.
- Estructura del repositorio, `.gitattributes`, `.gitignore` y `LICENSE`.
