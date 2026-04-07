#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// ====== ESTRUCTURAS ======

typedef struct Carta {
    char nombre[50];
    int ataque;
    int defensa;
    int nivel;
    struct Carta* siguiente;
} Carta;

// PILA
typedef struct {
    Carta* tope;
} Pila;

// COLA
typedef struct NodoCola {
    Carta* carta;
    struct NodoCola* siguiente;
} NodoCola;

typedef struct {
    NodoCola* frente;
    NodoCola* final;
} Cola;

// JUGADOR
typedef struct {
    char nombre[50];
    char tipo[20];
    int vida;
    Pila mano;
} Jugador;

// ====== FUNCIONES ======

Carta* crearCarta(char nombre[], int atk, int def, int nivel) {
    Carta* nueva = (Carta*) malloc(sizeof(Carta));
    strcpy(nueva->nombre, nombre);
    nueva->ataque = atk;
    nueva->defensa = def;
    nueva->nivel = nivel;
    nueva->siguiente = NULL;
    return nueva;
}

// PILA
void push(Pila* pila, Carta* carta) {
    carta->siguiente = pila->tope;
    pila->tope = carta;
}

Carta* pop(Pila* pila) {
    if (pila->tope == NULL) return NULL;
    Carta* temp = pila->tope;
    pila->tope = pila->tope->siguiente;
    return temp;
}

// COLA
void enqueue(Cola* cola, Carta* carta) {
    NodoCola* nuevo = (NodoCola*) malloc(sizeof(NodoCola));
    nuevo->carta = carta;
    nuevo->siguiente = NULL;

    if (cola->final == NULL) {
        cola->frente = cola->final = nuevo;
    } else {
        cola->final->siguiente = nuevo;
        cola->final = nuevo;
    }
}

Carta* dequeue(Cola* cola) {
    if (cola->frente == NULL) return NULL;

    NodoCola* temp = cola->frente;
    Carta* carta = temp->carta;

    cola->frente = cola->frente->siguiente;
    if (cola->frente == NULL) cola->final = NULL;

    free(temp);
    return carta;
}

// ====== GENERAR CARTA CON NOMBRES ======

Carta* generarCarta(char tipo[]) {
    int nivel = rand() % 3 + 1;

    int atk = (rand() % 10 + 5) * nivel;
    int def = (rand() % 5) * nivel;

    char nombre[50];

    // GUERRERO
    if (strcmp(tipo, "Guerrero") == 0) {
        if (nivel == 1) strcpy(nombre, "Guerrero Novato");
        else if (nivel == 2) strcpy(nombre, "Guerrero Elite");
        else strcpy(nombre, "Guerrero Maestro");
    }
    // MAGO
    else if (strcmp(tipo, "Mago") == 0) {
        if (nivel == 1) strcpy(nombre, "Mago Aprendiz");
        else if (nivel == 2) strcpy(nombre, "Mago Arcano");
        else strcpy(nombre, "Mago Supremo");
    }
    // SACERDOTE
    else if (strcmp(tipo, "Sacerdote") == 0) {
        if (nivel == 1) strcpy(nombre, "Sacerdote Acolito");
        else if (nivel == 2) strcpy(nombre, "Sacerdote Clerigo");
        else strcpy(nombre, "Sacerdote Sagrado");
    }
    // PALADIN
    else if (strcmp(tipo, "Paladin") == 0) {
        if (nivel == 1) strcpy(nombre, "Paladin Escudero");
        else if (nivel == 2) strcpy(nombre, "Paladin Justiciero");
        else strcpy(nombre, "Paladin Cruzado");
    }
    else {
        sprintf(nombre, "%s Nv%d", tipo, nivel);
    }

    return crearCarta(nombre, atk, def, nivel);
}

// CARTAS INICIALES
void darCartasIniciales(Jugador* j) {
    for (int i = 0; i < 3; i++) {
        push(&j->mano, generarCarta(j->tipo));
    }
}

// MOSTRAR MANO
void mostrarMano(Pila* pila) {
    Carta* temp = pila->tope;
    printf("\n--- Mano ---\n");

    if (temp == NULL) {
        printf("Sin cartas\n");
        return;
    }

    while (temp != NULL) {
        printf("%s | ATK:%d DEF:%d Nivel:%d\n",
               temp->nombre, temp->ataque, temp->defensa, temp->nivel);
        temp = temp->siguiente;
    }
}

// MOSTRAR ESTADO
void mostrarEstado(Jugador j1, Jugador j2) {
    printf("\n========================\n");
    printf("%s (HP: %d)\n", j1.nombre, j1.vida);
    printf("%s (HP: %d)\n", j2.nombre, j2.vida);
    printf("========================\n");
}

// FUSION
void fusionar(Pila* pila) {
    Carta* c1 = pop(pila);
    Carta* c2 = pop(pila);

    if (c1 == NULL || c2 == NULL) {
        printf("No hay suficientes cartas\n");
        return;
    }

    if (c1->nivel != c2->nivel) {
        printf("No son del mismo nivel\n");
        push(pila, c2);
        push(pila, c1);
        return;
    }

    int nuevoAtk = (c1->ataque + c2->ataque) * 1.5;
    int nuevoDef = (c1->defensa + c2->defensa) * 1.5;

    Carta* nueva = crearCarta("Carta Fusionada", nuevoAtk, nuevoDef, c1->nivel + 1);

    free(c1);
    free(c2);

    push(pila, nueva);

    printf("Fusion realizada!\n");
}

// ATACAR
void atacar(Jugador* atacante, Cola* cola) {
    Carta* carta = pop(&atacante->mano);

    if (carta == NULL) {
        printf("No tienes cartas\n");
        return;
    }

    enqueue(cola, carta);
}

// RESOLVER ATAQUES
void resolverAtaques(Cola* cola, Jugador* j1, Jugador* j2) {
    Carta* c;

    while ((c = dequeue(cola)) != NULL) {
        j2->vida -= c->ataque;
        printf("Ataque con %s: -%d HP\n", c->nombre, c->ataque);
        free(c);
    }
}

// ====== MAIN ======

int main() {
    srand(time(NULL));

    Jugador j1, j2;
    Cola cola = {NULL, NULL};
    int opcion;

    // DATOS JUGADORES
    printf("Jugador 1 nombre: ");
    scanf("%s", j1.nombre);
    printf("Tipo (Guerrero/Mago/Paladin/Sacerdote): ");
    scanf("%s", j1.tipo);

    j1.vida = 100;
    j1.mano.tope = NULL;

    printf("\nJugador 2 nombre: ");
    scanf("%s", j2.nombre);
    printf("Tipo (Guerrero/Mago/Paladin/Sacerdote): ");
    scanf("%s", j2.tipo);

    j2.vida = 100;
    j2.mano.tope = NULL;

    // CARTAS INICIALES
    darCartasIniciales(&j1);
    darCartasIniciales(&j2);

    // JUEGO
    while (j1.vida > 0 && j2.vida > 0) {

        mostrarEstado(j1, j2);

        // TURNO J1
        printf("\nTurno de %s\n", j1.nombre);
        mostrarMano(&j1.mano);
        printf("1. Atacar\n2. Fusionar\nOpcion: ");
        scanf("%d", &opcion);

        if (opcion == 1)
            atacar(&j1, &cola);
        else if (opcion == 2)
            fusionar(&j1.mano);

        // TURNO J2
        printf("\nTurno de %s\n", j2.nombre);
        mostrarMano(&j2.mano);
        printf("1. Atacar\n2. Fusionar\nOpcion: ");
        scanf("%d", &opcion);

        if (opcion == 1)
            atacar(&j2, &cola);
        else if (opcion == 2)
            fusionar(&j2.mano);

        // RESOLVER
        printf("\n--- Resolviendo ataques ---\n");
        resolverAtaques(&cola, &j1, &j2);

        // ROBAR
        push(&j1.mano, generarCarta(j1.tipo));
        push(&j2.mano, generarCarta(j2.tipo));
    }

    // RESULTADO
    printf("\n===== FIN DEL JUEGO =====\n");

    if (j1.vida <= 0)
        printf("Gana %s\n", j2.nombre);
    else
        printf("Gana %s\n", j1.nombre);

    return 0;
}