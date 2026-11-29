/*
============================================================================================
   Institución: E.E.S.T. N° 1 "Eduardo Ader" -- Vicente López
   Archivo: src/main.cpp
   Actividad 8: Introducción a POO - Motor de Juego de Naves (Clases, Objetos y Constructores)
   Docente: Mansilla Muñoz York
   Estudiante: Ian Quiroga - 5to 3ra
   GitHub: pachusUwu (nombre visible: IanQuiroga)
   Funcionalidad extra elegida: SISTEMA DE PUNTAJE (SCORE) encapsulado en la clase Nave
============================================================================================
*/
#include <iostream>
#include <string>
#include <windows.h>
#include <conio.h>
#include <vector>
#include <ctime>
#include <cctype> // Para tolower()
using namespace std;

// Puntos que se suman por cada asteroide destruido
const int PUNTOS_POR_ASTEROIDE = 10;
// Los asteroides bajan una fila cada 3 cuadros (si bajan en todos, el juego es injugable)
const int CUADROS_POR_PASO_ASTEROIDE = 3;

void gotoxy(int x, int y) {
    HANDLE hCon = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD dwPos;
    dwPos.X = x; dwPos.Y = y;
    SetConsoleCursorPosition(hCon, dwPos);
}

void ocultarCursor() {
    HANDLE hCon = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cci;
    cci.dwSize = 2; cci.bVisible = FALSE;
    SetConsoleCursorInfo(hCon, &cci);
}

// ========================================================================
// CLASE NAVE (El Jugador)
// ========================================================================
class Nave {
private:
    // ---- ATRIBUTOS PRIVADOS: nadie puede modificarlos desde el main() ----
    string nombre;
    int x, y;
    int vidas;
    int puntaje; // FUNCIONALIDAD EXTRA: puntaje acumulado del piloto

public:
    // ---- METODOS PUBLICOS: las "puertas controladas" del objeto ----

    // Constructor: se ejecuta automaticamente al crear el objeto y
    // deja la nave en un estado inicial valido
    Nave(string _nombre, int _x, int _y, int _vidas) {
        nombre = _nombre;
        x = _x; y = _y;
        vidas = (_vidas > 0) ? _vidas : 1; // nunca arranca con vidas negativas
        puntaje = 0;
    }

    string getNombre() { return nombre; }
    int getX() { return x; }
    int getY() { return y; }
    int getVidas() { return vidas; }
    int getPuntaje() { return puntaje; }

    // Encapsulamiento: las vidas nunca bajan de 0
    void reducirVida() { if (vidas > 0) vidas--; }

    // FUNCIONALIDAD EXTRA: el puntaje solo puede aumentar con valores positivos
    void sumarPuntos(int puntos) { if (puntos > 0) puntaje += puntos; }

    void pintar() {
        gotoxy(x, y);     cout << "  ^  ";
        gotoxy(x, y + 1); cout << " (O) ";
        gotoxy(x, y + 2); cout << "^^^^^";
    }

    void borrar() {
        gotoxy(x, y);     cout << "     ";
        gotoxy(x, y + 1); cout << "     ";
        gotoxy(x, y + 2); cout << "     ";
    }

    void mover(char tecla) {
        borrar();
        if (tecla == 'a' && x > 2) x--;
        if (tecla == 'd' && x < 70) x++;
        if (tecla == 'w' && y > 3) y--;
        if (tecla == 's' && y < 20) y++;
        pintar();
    }
};

// ========================================================================
// CLASE ASTEROIDE Y BALA (Simplificadas)
// ========================================================================
class Asteroide {
private:
    int x, y;
public:
    Asteroide(int _x, int _y) { x = _x; y = _y; }
    int getX() { return x; }
    int getY() { return y; }
    void pintar() { gotoxy(x, y); cout << "O"; }
    void borrar() { gotoxy(x, y); cout << " "; }
    void mover() {
        borrar();
        y++;
        if (y > 23) { y = 4; x = (rand() % 70) + 2; }
        pintar();
    }
};

class Bala {
private:
    int x, y;
public:
    Bala(int _x, int _y) { x = _x; y = _y; }
    int getX() { return x; }
    int getY() { return y; }
    void mover() {
        gotoxy(x, y); cout << " ";
        y--;
        gotoxy(x, y); cout << "|";
    }
    bool fueraDeRango() { return y < 4; }
};

// ====================================================================
// PROGRAMA PRINCIPAL
// ====================================================================
int main() {
    srand(time(NULL));

    // SISTEMA ANTI-COPIA: Petición de datos
    string nombrePiloto;
    cout << "Ingresa tu Nombre y Apellido (Se mostrara en la captura de pantalla): ";
    getline(cin, nombrePiloto);

    system("cls");
    ocultarCursor();

    bool gameOver = false;
    Nave jugador(nombrePiloto, 35, 20, 3);
    vector<Asteroide*> asteroides;
    vector<Bala*> balas;

    for (int i = 0; i < 5; i++) {
        asteroides.push_back(new Asteroide((rand() % 70) + 2, (rand() % 5) + 4));
    }

    jugador.pintar();
    int cuadro = 0;

    while (!gameOver) {
        cuadro++;
        // HUD CON NOMBRE DEL ESTUDIANTE Y PUNTAJE (funcionalidad extra)
        gotoxy(2, 1); cout << "PILOTO: " << jugador.getNombre() << "   ";
        gotoxy(2, 2); cout << "VIDAS: " << jugador.getVidas()
                           << "   PUNTAJE: " << jugador.getPuntaje() << "   ";

        if (_kbhit()) {
            char tecla = tolower(_getch()); // tolower evita el problema del Bloq Mayús
            if (tecla == ' ') {
                balas.push_back(new Bala(jugador.getX() + 2, jugador.getY() - 1));
            } else {
                jugador.mover(tecla);
            }
        }

        for (int i = 0; i < (int)balas.size(); i++) {
            balas[i]->mover();
            if (balas[i]->fueraDeRango()) {
                gotoxy(balas[i]->getX(), balas[i]->getY()); cout << " ";
                delete balas[i];
                balas.erase(balas.begin() + i);
                i--; // al borrar, el siguiente elemento ocupa la posicion i
            }
        }

        for (int i = 0; i < (int)asteroides.size(); i++) {
            if (cuadro % CUADROS_POR_PASO_ASTEROIDE == 0) asteroides[i]->mover();

            // Colisión Asteroide -> Jugador
            if ((asteroides[i]->getX() >= jugador.getX() && asteroides[i]->getX() <= jugador.getX() + 4) &&
                (asteroides[i]->getY() >= jugador.getY() && asteroides[i]->getY() <= jugador.getY() + 2)) {
                jugador.borrar();
                jugador.reducirVida();
                asteroides[i]->borrar();
                delete asteroides[i]; // se libera el asteroide viejo antes de reemplazarlo
                asteroides[i] = new Asteroide((rand() % 70) + 2, 4);
                jugador.pintar();
                if (jugador.getVidas() == 0) gameOver = true;
            }

            // Colisión Bala -> Asteroide
            for (int j = 0; j < (int)balas.size(); j++) {
                if (asteroides[i]->getX() == balas[j]->getX() &&
                    (asteroides[i]->getY() == balas[j]->getY() || asteroides[i]->getY() + 1 == balas[j]->getY())) {
                    gotoxy(balas[j]->getX(), balas[j]->getY()); cout << " ";
                    delete balas[j];
                    balas.erase(balas.begin() + j);
                    asteroides[i]->borrar();
                    delete asteroides[i];
                    asteroides[i] = new Asteroide((rand() % 70) + 2, 4);
                    jugador.sumarPuntos(PUNTOS_POR_ASTEROIDE); // FUNCIONALIDAD EXTRA
                    break;
                }
            }
        }

        Sleep(30);
    }

    // Liberacion de la memoria dinamica (Heap) antes de salir
    for (int i = 0; i < (int)asteroides.size(); i++) delete asteroides[i];
    for (int i = 0; i < (int)balas.size(); i++) delete balas[i];

    system("cls");
    gotoxy(30, 10);
    cout << "G A M E   O V E R... O sea... Perdiste!!";
    gotoxy(30, 11);
    cout << "Piloto: " << jugador.getNombre();
    gotoxy(30, 12);
    cout << "PUNTAJE FINAL: " << jugador.getPuntaje() << " puntos";
    gotoxy(30, 14);
    system("pause");
    return 0;
}
