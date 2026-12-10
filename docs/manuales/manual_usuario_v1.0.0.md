---
tipo: manual
kicker: Manual del Usuario
titulo: Juego de Naves en Consola
subtitulo: Guía para pilotos
proyecto: juegodenaves
actividad: Actividad 8 – LPR 2026
version: v1.0.0
salida: manual_usuario_v1.0.0.pdf
---

**Autor:** Ian Quiroga – 5.º 3.ª · Cuenta de GitHub: [pachusUwu](https://github.com/pachusUwu) · Nombre visible: **IanQuiroga**

# 1. Objetivo del juego

Pilotás una nave espacial que debe sobrevivir a una lluvia de asteroides. Podés esquivarlos o destruirlos disparando. Cada asteroide destruido suma **10 puntos**. Empezás con **3 vidas** y perdés una cada vez que un asteroide choca contra tu nave. Cuando te quedás sin vidas, aparece la pantalla de *GAME OVER* con tu puntaje final.

# 2. Cómo iniciar

Todos los comandos se escriben en la terminal integrada de Visual Studio Code (**Ctrl + Ñ**), con la carpeta `juegodenaves` abierta en VS Code. No se usa CMD, PowerShell ni MSYS2 por fuera de VS Code.

1. Abrí la carpeta `juegodenaves` en Visual Studio Code y la terminal (**Ctrl + Ñ**).
2. Compilá (solo la primera vez):

```powershell
g++ src/main.cpp -o src/juegodenaves.exe
```

3. Ejecutá:

```powershell
.\src\juegodenaves.exe
```

4. Escribí tu nombre y apellido y presioná **Enter**.

# 3. Controles

| Tecla | Acción |
|---|---|
| **W** | Mover hacia arriba |
| **A** | Mover a la izquierda |
| **S** | Mover hacia abajo |
| **D** | Mover a la derecha |
| **Barra espaciadora** | Disparar |

Las teclas funcionan con mayúsculas o minúsculas (Bloq Mayús no afecta).

# 4. Pantalla de juego

![Pantalla de combate](../../capturas/combate_consola.png)

| Elemento | Significado |
|---|---|
| `PILOTO:` | Tu nombre |
| `VIDAS:` | Vidas restantes |
| `PUNTAJE:` | Puntos acumulados |
| `^ (O) ^^^^^` | Tu nave |
| `O` | Asteroide |
| `|` | Disparo |

# 5. Fin del juego

![Game over](../../capturas/game_over.png)

Presioná cualquier tecla para volver a la terminal. Para jugar otra vez, ejecutá de nuevo `.\src\juegodenaves.exe`.

# 6. Consejos

- Quedate en la parte baja de la pantalla para tener más tiempo de reacción.
- Disparar justo debajo de un asteroide es la forma más segura de sumar puntos.
- Maximizá la ventana de la consola para ver toda el área de juego.

# 7. Problemas frecuentes

| Problema | Solución |
|---|---|
| Las teclas no responden | Hacé clic dentro de la ventana de la consola para darle foco. |
| La pantalla se ve cortada | Agrandá la ventana a por lo menos 80 × 25 caracteres. |
| No compila en OnlineGDB | El juego usa funciones exclusivas de Windows; compilalo en una PC con Windows. |
