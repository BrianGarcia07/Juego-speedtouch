#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <windows.h>
#include <time.h>
#include <string.h>
#include "gotoxy.h"

#define MAX_TIEMPO_NORMAL 1000   // 1 segundo en milisegundos
#define MAX_TIEMPO_DIFICIL 500   // 0.5 segundos en milisegundos
#define MAX_RECORDS 100

typedef struct {
    int score;
    char initials[4];  // 3 letras + '\0'
} Record;

void setColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void printCenter(int y, const char* texto) {
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    int columns;

    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    columns = csbi.srWindow.Right - csbi.srWindow.Left + 1;

    int x = (columns - (int)strlen(texto)) / 2;
    gotoxy(x, y);
    printf("%s", texto);
}

void sonidoAcierto() {
    Beep(1000, 150);
}

void sonidoError() {
    Beep(400, 500);
}

void cuentaRegresiva() {
    system("cls");
    for (int i = 3; i > 0; i--) {
        char buffer[20];
        sprintf(buffer, "Comienza en %d...", i);
        printCenter(10, buffer);
        Sleep(1000);
        system("cls");
    }
}

void guardarRecord(int score) {
    FILE* f = fopen("record.dat", "wb");
    if (f != NULL) {
        fwrite(&score, sizeof(int), 1, f);
        fclose(f);
    }
}

int cargarRecord() {
    int record = 0;
    FILE* f = fopen("record.dat", "rb");
    if (f != NULL) {
        fread(&record, sizeof(int), 1, f);
        fclose(f);
    }
    return record;
}

void agregarPuntaje(Record r) {
    FILE *f = fopen("puntajes.dat", "ab");
    if (f != NULL) {
        fwrite(&r, sizeof(Record), 1, f);
        fclose(f);
    }
}

int compararRecords(const void* a, const void* b) {
    Record* r1 = (Record*)a;
    Record* r2 = (Record*)b;
    return r2->score - r1->score;
}

void mostrarPuntajes() {
    FILE *f = fopen("puntajes.dat", "rb");
    if (f == NULL) {
        system("cls");
        printCenter(10, "No hay puntajes guardados.");
        printCenter(12, "Presiona cualquier tecla para volver...");
        getch();
        return;
    }

    Record records[MAX_RECORDS];
    int count = 0;

    while (fread(&records[count], sizeof(Record), 1, f) == 1 && count < MAX_RECORDS) {
        count++;
    }
    fclose(f);

    qsort(records, count, sizeof(Record), compararRecords);

    int fila = 5;
    system("cls");
    setColor(11);
    printCenter(fila++, "=== HISTORIAL DE PUNTAJES ===");
    setColor(15);

    for (int i = 0; i < count; i++) {
        char buffer[50];
        sprintf(buffer, "%2d. Puntaje: %d   Iniciales: %s", i + 1, records[i].score, records[i].initials);
        printCenter(fila++, buffer);
        if (fila > 20) {
            printCenter(fila++, "Presiona una tecla para continuar...");
            getch();
            system("cls");
            fila = 5;
        }
    }

    printCenter(fila + 2, "Presiona cualquier tecla para volver al menu...");
    getch();
}

void limpiarPuntajes() {
    remove("puntajes.dat");
}

int menu() {
    int opcion = 0;
    while (1) {
        system("cls");
        setColor(11);
        printCenter(5, "===== JUEGO DE FLECHITAS =====");
        setColor(15);
        printCenter(7, "1. Jugar");
        printCenter(8, "2. Ver puntajes");
        printCenter(9, "3. Borrar puntajes");
        printCenter(10, "4. Salir");
        printCenter(12, "Seleccione una opcion:");

        int tecla = getch();

        if (tecla == '3') {
            limpiarPuntajes();
            system("cls");
            printCenter(8, "Historial borrado.");
            printCenter(10, "Presiona cualquier tecla para volver al menu...");
            getch();
            continue;
        }

        if (tecla == '1' || tecla == '2' || tecla == '4') {
            opcion = tecla - '0';
            break;
        }
    }
    return opcion;
}

int elegirDificultad() {
    int dificultad = 0;
    while (1) {
        system("cls");
        setColor(11);
        printCenter(7, "Selecciona la dificultad:");
        setColor(15);
        printCenter(9, "1. Normal (1 segundo por flecha)");
        printCenter(10, "2. Dificil (0.5 segundos por flecha)");
        printCenter(12, "Seleccione una opcion:");

        int tecla = getch();
        if (tecla == '1' || tecla == '2') {
            dificultad = tecla - '0';
            break;
        }
    }
    return dificultad;
}

int getDireccion(int *codDir) {
    int dir = rand() % 4;
    switch (dir) {
        case 0: *codDir = 72; return dir;
        case 1: *codDir = 80; return dir;
        case 2: *codDir = 75; return dir;
        case 3: *codDir = 77; return dir;
    }
    return 0;
}

void printFlecha(int dir) {
    const char* flechas[] = {"arriba", "abajo", "izquierda", "derecha"};
    printCenter(8, "Presiona la flecha que se muestra:");
    printCenter(10, flechas[dir]);
}

void ingresarIniciales(char initials[4]) {
    system("cls");
    printCenter(10, "Ingresaste un nuevo puntaje!");
    printCenter(12, "Ingrese sus 3 iniciales:");

    int pos = 0;
    char c;
    while (pos < 3) {
        c = getch();
        if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')) {
            if (c >= 'a' && c <= 'z') c -= 32;
            initials[pos] = c;
            initials[pos+1] = '\0';
            char buffer[20];
            sprintf(buffer, "%s_", initials);
            system("cls");
            printCenter(10, "Ingresaste un nuevo puntaje!");
            printCenter(12, "Ingrese sus 3 iniciales:");
            printCenter(14, buffer);
            pos++;
        } else if (c == 8 && pos > 0) {
            pos--;
            initials[pos] = '\0';
            system("cls");
            char buffer[20];
            sprintf(buffer, "%s_", initials);
            printCenter(10, "Ingresaste un nuevo puntaje!");
            printCenter(12, "Ingrese sus 3 iniciales:");
            printCenter(14, buffer);
        }
    }
}

void mostrarBarraTiempo(int restante, int maxTiempo) {
    int totalBloques = 10;
    int bloques = (restante * totalBloques) / maxTiempo;
    char barra[20];
    int i, idx = 0;
    barra[idx++] = '[';
    for (i = 0; i < totalBloques; i++) {
        barra[idx++] = (i < bloques) ? 'o' : ' ';
    }
    barra[idx++] = ']';
    barra[idx] = '\0';

    // Centramos la barra
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    int columns;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    columns = csbi.srWindow.Right - csbi.srWindow.Left + 1;
    int x = (columns - (int)strlen(barra)) / 2;
    gotoxy(x, 13);
    setColor(10);
    printf("%s", barra);
    setColor(15);
}

void jugar(int maxTiempo) {
    int score = 0, direccion, tecla, codDir;
    int tiempo_limite = maxTiempo;

    int record = cargarRecord();
    char resultado[50];

    srand(time(NULL));
    system("cls");

    cuentaRegresiva();

    while (1) {
        system("cls");
        printCenter(5, "JUEGO DE FLECHITAS");

        char puntajeTexto[40];
        sprintf(puntajeTexto, "Puntaje: %d", score);
        printCenter(6, puntajeTexto);

        if (maxTiempo == MAX_TIEMPO_NORMAL)
            printCenter(20, "Tiempo limite para responder: 1 segundo");
        else
            printCenter(20, "Tiempo limite para responder: 0.5 segundos");

        direccion = getDireccion(&codDir);
        printFlecha(direccion);

        DWORD start = GetTickCount();
        DWORD actual;
        int tiempoRestante = tiempo_limite;

        while (!kbhit()) {
            actual = GetTickCount();
            DWORD transcurrido = actual - start;

            if (transcurrido >= tiempo_limite) {
                sonidoError();
                setColor(12);
                printCenter(12, "Se acabo el tiempo!");
                setColor(15);
                goto fin_juego;
            }

            tiempoRestante = tiempo_limite - transcurrido;
            mostrarBarraTiempo(tiempoRestante, tiempo_limite);
            Sleep(50);
        }

        tecla = getch();
        if (tecla == 224) tecla = getch();

        if (tecla == codDir) {
            score++;
            sonidoAcierto();
            setColor(10);
            printCenter(12, "Correcto!");
            setColor(15);
        } else {
            sonidoError();
            setColor(12);
            printCenter(12, "Tecla incorrecta!");
            setColor(15);
            break;
        }

        Sleep(800);
    }

fin_juego:
    sprintf(resultado, " Puntaje final: %d", score);
    printCenter(14, resultado);

    Record r;
    r.score = score;
    if (score > 0) {
        ingresarIniciales(r.initials);
        agregarPuntaje(r); // SOLO guarda si hay puntaje
    }

    if (score > record) {
        printCenter(16, "Nuevo record!");
        guardarRecord(score);
    } else if (score == record && score > 0) {
        printCenter(16, "Igualaste el record!");
    } else {
        sprintf(resultado, "Record actual: %d", record);
        printCenter(16, resultado);
    }

    printCenter(18, "Presiona cualquier tecla para volver al menu...");
    getch();
}

int main() {
    while (1) {
        int op = menu();
        if (op == 1) {
            int dificultad = elegirDificultad();
            if (dificultad == 1)
                jugar(MAX_TIEMPO_NORMAL);
            else
                jugar(MAX_TIEMPO_DIFICIL);
        } else if (op == 2) {
            mostrarPuntajes();
        } else if (op == 4) {
            break;
        }
    }
    system("cls");
    setColor(15);
    printf("Gracias por jugar!\n");
    return 0;
}
