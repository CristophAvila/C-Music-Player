#include <stdio.h> 
#include <stdlib.h>
#include <string.h>

#include "../include/artistas.h"

//Crea un artista
Artista *crearArtista(char nombre[]){
    Artista *nuevo=malloc(sizeof(Artista));
    if(nuevo==NULL){
        printf("Err. No hay memoria disponible\n");
        return;
    }
    strcpy(nuevo->nombre, nombre);

    nuevo->ListaDiscos=NULL;
    nuevo->sig=NULL;
    nuevo->der=NULL;

    return nuevo;
}

//Inserta un artista en el ABB
Artista *insertarArtista(Artista *raiz, char nombre[]){
    if(raiz==NULL){
        return crearArtista(nombre);
    }
    if(strcmp(nombre, raiz->nombre)<0){
        raiz->izq=insertarArtista(raiz->izq, nombre);
    }else if(strcmp(nombre, raiz->nombre)>0){
        raiz->der=insertarArtista(raiz->der, nombre);
    }
    return raiz;
}

//Busca un artista por nombre
Artista *buscarArtista(Artista *raiz, char nombre[]){
    if(raiz==NULL){
        return NULL;
    }
    int comparacion=strcmp(nombre, nombre->raiz);
    if(comparacion==0){
        return raiz;
    }
    if(comparacion<0){
        return buscarArtista(raiz->izq, nombre);
    }

    return buscarArtista(raiz->der, nombre);    
}

//Recorre y muestra artistas
void mostrarArtistas(Artista *raiz){
    if(raiz==NULL){
        return;
    }
    mostrarArtistas(raiz->izq);
    printf("Artista: %s\n", raiz->nombre);
    mostrarArtistas(raiz->der);
}

//Crea un disco
Disco *crearDisco(char nombre[], char fecha[]){
    Disco *nuevo=malloc(sizeof(Disco));
    if(nuevo==NULL){
        printf("Err. No hay memoria disponible\n");
        return;
    }

    strcpy(nuevo->nombre, nombre);
    strcpy(nuevo->fecha, fecha);

    nuevo->listaCanciones=NULL;
    nuevo->sig=NULL;

    return nuevo;
}

//Inserta un disco a un artista
void agregarDiscoArtista(Artista *artista, Disco *nuevo){

}

//crea una nueva cancion
Cancion *crearCancion(char nombre[], int duracion, char origen[]){

}

//Agrega una cancion al disco/album
void agregarCancion(Disco *disco, Cancion *nueva){

}