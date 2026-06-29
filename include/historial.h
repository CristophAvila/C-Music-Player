#ifndef HISTORIAL_H
#define HISTORIAL_H

#include "artistas.h"
//Declaracion anticipada para evitar dependencias circulares
typedef struct Usuario Usuario; //en vez de <#include "usuarios.h">

typedef struct Reproduccion Reproduccion;

//Nodo de la pila de reproducciones
struct Reproduccion{
    char fecha[20]; // Fecha de reproduccion
    Cancion *cancion; // Cancion reproducida
    Reproduccion *sig;
};

//Inserta una reproduccion en la pila
void pushHistorial(Reproduccion **tope, Cancion *cancion, char fecha[]);

//Registrar reproduccion automáticamente
void agregarHistorial(Usuario *usuario, Cancion *cancion);

//Muestra el historial desde la reproduccion mas reciente
void peekHistorial(Reproduccion *tope);

//liberar las reproduciones
void liberarHistorial(Reproduccion *tope);
#endif