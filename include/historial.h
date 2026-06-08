#ifndef HISTORIAL_H
#define HISTORIAL_H

#include "artistas.h"

typedef struct Reproduccion Reproduccion;

//Nodo de la pila de reproducciones
struct Reproduccion{

    // Fecha de reproduccion
    char fecha[20];

    // Cancion reproducida
    Cancion *cancion;

    Reproduccion *sig;
};

//Inserta una reproduccion en la pila
void pushHistorial(Reproduccion **tope, Cancion *cancion, char fecha[]);

//Muestra el historial desde la reproduccion mas reciente
void mostrarHistorial(Reproduccion *tope);

#endif