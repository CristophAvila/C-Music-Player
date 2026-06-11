#ifndef PLAYLIST_H
#define PLAYLIST_H

#include "artistas.h"

typedef struct NodoPlaylist NodoPlaylist;
typedef struct Playlist Playlist;

//Nodo de canciones dentro de un playlist
struct NodoPlaylist{

    // Cancion almacenada
    Cancion *cancion;

    NodoPlaylist *sig;
};

//Playlist personal de un usuario
struct Playlist{

    char nombre[100];

    // Lista de canciones
    NodoPlaylist *canciones;

    Playlist *sig;
};

//Crea un playlist vacio
Playlist *crearPlaylist(char nombre[]);

//Agrega una cancion al playlist
void agregarCancionPlaylist(Playlist *playlist, Cancion *cancion);

//Muestra todas las canciones
void mostrarPlaylist(Playlist *playlist);

//liberar toda la playlist de un usuario
void liberarPlaylist(Playlist *lista);

#endif