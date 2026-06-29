#ifndef PLAYLIST_H
#define PLAYLIST_H

#include "artistas.h"
//Declaracion anticipada para evitar dependencias circulares
typedef struct Usuario Usuario; //en vez de <#include "usuarios.h">
typedef struct ColaAnuncios ColaAnuncios; //en vez de <#include "anuncios.h">

typedef struct NodoPlaylist NodoPlaylist;
typedef struct Playlist Playlist;

//Nodo de canciones dentro de un playlist
struct NodoPlaylist{
    Cancion *cancion; // Cancion almacenada
    NodoPlaylist *sig;
};

//Playlist personal de un usuario
struct Playlist{
    char nombre[100]; //Nombre de la playlist
    NodoPlaylist *canciones; // Lista de canciones
    Playlist *sig;
};

//Crea un playlist vacio
Playlist *crearPlaylist(char nombre[]);

//Agrega una cancion al playlist
void agregarCancionPlaylist(Playlist *playlist, Cancion *cancion);

//Eliminar cancion del playlist
void eliminarCancionPlaylist(Playlist *playlist, char nombre[]);

//Muestra todas las canciones
void mostrarPlaylist(Playlist *playlist);

//Busca si una cancion ya existe en el playlist
int existeCancionPlaylist(Playlist *playlist, Cancion *cancion);

//Busca un playlist
Playlist *buscarPlaylist(Playlist *lista, char nombre[]);

//liberar toda la playlist de un usuario
void liberarPlaylist(Playlist *lista);

//Buscar el nodo anterior al que se esta reproduciendo
NodoPlaylist *buscarAnterior(Playlist *playlist, NodoPlaylist *actual);

//Mostrar cancion antes de reproducir
void mostrarCancion(Cancion *cancion);

//Reproducir cancion
void reproducirCancion(Usuario *usuario, Cancion *cancion, ColaAnuncios *cola);

//Reproducir playlist
void reproducirPlaylist(Usuario *usuario, Playlist *playlist, ColaAnuncios *cola);

#endif