#include <stdio.h> 
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "../include/historial.h"
#include "../include/usuarios.h"

//Inserta una reproduccion en la pila
void pushHistorial(Reproduccion **tope, Cancion *cancion, char fecha[]){
    Reproduccion *nuevo=malloc(sizeof(Reproduccion));
    if(nuevo==NULL){
        printf("Err. No hay memoria disponible\n");
        return;
    }

    strcpy(nuevo->fecha, fecha);
    nuevo->cancion=cancion;
    nuevo->sig=*tope;
    *tope=nuevo;
}

//Registrar reproduccion automáticamente
void agregarHistorial(Usuario *usuario, Cancion *cancion){
    if(usuario==NULL || cancion==NULL){
        return;
    }

    char fecha[20];

    time_t t=time(NULL);
    struct tm *hoy=localtime(&t);

    sprintf(fecha,"%02d/%02d/%04d", hoy->tm_mday, hoy->tm_mon+1, hoy->tm_year+1900);

    pushHistorial(&usuario->historial,cancion,fecha);
}

//Muestra el historial desde la reproduccion mas reciente
void peekHistorial(Reproduccion *tope){
    if(tope==NULL){
        printf("Historial vacio\n");
        return;
    }

    while(tope!=NULL){
        printf("       Cancion: %s\n", tope->cancion->nombre);
        printf("         Fecha: %s\n", tope->fecha);
        printf("Reproducciones: %d\n\n", tope->cancion->reproducciones);

        tope=tope->sig;
    }
}

//liberar las reproduciones
void liberarHistorial(Reproduccion *tope){
    Reproduccion *aux;
    while(tope!=NULL){
        aux=tope;
        tope=tope->sig;
        free(aux);
    }
}