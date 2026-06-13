#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../include/playlist.h"

//Crea un playlist vacio
Playlist *crearPlaylist(char nombre[]){
    Playlist *nuevo=malloc(sizeof(Playlist));
    if(nuevo==NULL){
        printf("Err. No hay memoria disponible\n");
        return NULL;
    }

    strcpy(nuevo->nombre, nombre);

    nuevo->canciones=NULL;
    nuevo->sig=NULL;

    return nuevo;
}

//Agrega una cancion al playlist
void agregarCancionPlaylist(Playlist *playlist, Cancion *cancion){
    if(playlist==NULL || cancion==NULL){
        return;
    }

    NodoPlaylist *nuevo=malloc(sizeof(NodoPlaylist));
    if(nuevo==NULL){
        printf("Err. No hay memoria disponible\n");
        return;
    }

    nuevo->cancion=cancion;
    nuevo->sig=NULL;

    if(playlist->canciones==NULL){
        playlist->canciones=nuevo;
        return;
    }
    
    NodoPlaylist *actual=playlist->canciones;
    while(actual->sig!=NULL){
        actual=actual->sig;
    }
    actual->sig=nuevo;
}

//Muestra todas las canciones
void mostrarPlaylist(Playlist *playlist){
    if(playlist==NULL){
        printf("No se encontro la playlist\n");
        return;
    }
    NodoPlaylist *actual=playlist->canciones;
    if(actual==NULL){
        printf("Playlist vacia\n");
        return;
    }
    printf("\n--------------- %s ---------------\n", playlist->nombre);
    while(actual!=NULL){
        printf("Cancion: %s\n", actual->cancion->nombre);
        printf("Duracion: %d\n\n", actual->cancion->duracion);
        actual=actual->sig;
    }
}

//liberar toda la playlist de un usuario
void liberarPlaylist(Playlist *lista){
    Playlist *auxPlaylist;
    NodoPlaylist *auxCancion;

    while(lista!=NULL){
        while(lista->canciones!=NULL){ //liberamos los nodo canciones
            auxCancion=lista->canciones;
            lista->canciones=lista->canciones->sig;
            free(auxCancion);
        }

        //liberamos la playlist
        auxPlaylist=lista;
        lista=lista->sig;
        free(auxPlaylist);
    }
}