/*
Alumno: Octavio Ruiz
Materia: Programacion 1
Descripcion: Crea el juego de Gorrilla
*/
#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <ctime>
#include <cstdlib>
#include <thread> // Para pausas de animación
#include <chrono>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

using namespace std;

// Colores para la terminal
#define RESET   "\033[0m"
#define ROJO    "\033[31m"
#define VERDE   "\033[32m"
#define AMARILLO "\033[33m"
#define AZUL    "\033[34m"
#define CIELO   "\033[36m"

struct Jugador {
    string nombre;
    int x, y;
    int vidas = 3;
};

// --- PROTOTIPOS ---
void generarCiudad(vector<int>& edificios, int ancho);
void dibujarPantalla(const vector<int>& edificios, const Jugador& j1, const Jugador& j2, int projX, int projY);
bool animarDisparo(vector<int>& edificios, Jugador& atacante, Jugador& victima, double ang, double vel, bool esJ1);

const int ANCHO = 75;
const int ALTO = 20;

int main() {
    srand(time(0));
    Jugador p1 = {ROJO "Gorilla_A" RESET, 6, 0};
    Jugador p2 = {AZUL "Gorilla_B" RESET, 68, 0};
    vector<int> ciudad(ANCHO);

    generarCiudad(ciudad, ANCHO);
    p1.y = ciudad[p1.x];
    p2.y = ciudad[p2.x];

    int turno = 1;

    while (p1.vidas > 0 && p2.vidas > 0) {
        system("cls || clear");
        dibujarPantalla(ciudad, p1, p2, -1, -1);
        
        cout << "\n" << (turno == 1 ? p1.nombre : p2.nombre) << " | Vidas: " << (turno == 1 ? p1.vidas : p2.vidas) << endl;
        double ang, vel;
        cout << "Angulo (0-180): "; cin >> ang;
        cout << "Velocidad (1-100): "; cin >> vel;

        bool impacto = false;
        if (turno == 1) {
            impacto = animarDisparo(ciudad, p1, p2, ang, vel, true);
            if (impacto) p2.vidas--;
        } else {
            impacto = animarDisparo(ciudad, p2, p1, ang, vel, false);
            if (impacto) p1.vidas--;
        }

        if (impacto) {
            cout << AMARILLO "\n¡BOOM! IMPACTO CRITICO!" RESET << endl;
            this_thread::sleep_for(chrono::milliseconds(1500));
        }
        
        turno = (turno == 1) ? 2 : 1;
    }

    cout << "\n--- FIN DEL JUEGO ---" << endl;
    cout << "EL GANADOR ES: " << (p1.vidas > 0 ? p1.nombre : p2.nombre) << endl;

    return 0;
}

void generarCiudad(vector<int>& edificios, int ancho) {
    int h = 5 + rand() % 5;
    for (int i = 0; i < ancho; i++) {
        if (i % 8 == 0) h = 4 + rand() % 12;
        edificios[i] = h;
    }
}

void dibujarPantalla(const vector<int>& edificios, const Jugador& j1, const Jugador& j2, int projX, int projY) {
    for (int y = ALTO; y >= 0; y--) {
        for (int x = 0; x < ANCHO; x++) {
            // Dibujar Proyectil
            if (x == projX && y == projY) cout << AMARILLO "*" RESET;
            // Dibujar Gorillaz (Usamos un caracter más robusto)
            else if (x == j1.x && y == j1.y + 1) cout << ROJO "ô" RESET;
            else if (x == j2.x && y == j2.y + 1) cout << AZUL "ô" RESET;
            // Dibujar Edificios
            else if (y < edificios[x]) cout << CIELO "▒" RESET;
            else cout << " ";
        }
        cout << endl;
    }
}

bool animarDisparo(vector<int>& edificios, Jugador& atacante, Jugador& victima, double ang, double vel, bool esJ1) {
    double rad = (esJ1 ? ang : 180 - ang) * M_PI / 180.0;
    double vx = cos(rad) * vel * 0.5;
    double vy = sin(rad) * vel * 0.5;
    double g = 9.8;

    for (double t = 0; t < 50; t += 0.2) {
        int px = atacante.x + (int)(vx * t);
        int py = (atacante.y + 2) + (int)(vy * t - 0.5 * g * t * t);

        if (px < 0 || px >= ANCHO || py < 0) return false;

        // Si el proyectil está en pantalla, lo dibujamos
        if (py < ALTO) {
            system("cls || clear");
            dibujarPantalla(edificios, (esJ1 ? atacante : victima), (esJ1 ? victima : atacante), px, py);
            this_thread::sleep_for(chrono::milliseconds(30));
        }

        // Colisión con edificios
        if (py < edificios[px]) return false;

        // Colisión con el enemigo
        if (px == victima.x && abs(py - (victima.y + 1)) <= 1) return true;
    }
    return false;
}