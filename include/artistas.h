#ifndef ARTISTAS_H
#define ARTISTAS_H

typedef struct Cancion Cancion;
typedef struct Disco Disco;
typedef struct Artista Artista;

//Nodo de la lista de canciones
struct Cancion{

    // Nombre de la cancion
    char nombre[100];

    // Duracion en segundos
    int duracion;

    // MP3, URL, etc.
    char origen[200];

    // Cantidad de reproducciones
    int reproducciones;

    Cancion *sig;
};

//Nodo de la lista de discos/albums
struct Disco{

    char nombre[100];

    // Fecha de lanzamiento
    char fecha[20];

    // Lista de canciones
    Cancion *listaCanciones;

    Disco *sig;
};

//Nodo del ABB de artistas
struct Artista{

    char nombre[100];

    // Lista de discos
    Disco *listaDiscos;

    Artista *izq;
    Artista *der;
};

//Crea un artista
Artista *crearArtista(char nombre[]);

//Inserta un artista en el ABB
Artista *insertarArtista(Artista *raiz, char nombre[]);

//Busca un artista por nombre
Artista *buscarArtista(Artista *raiz, char nombre[]);

//Recorre y muestra artistas
void mostrarArtistas(Artista *raiz);

//Crea un disco
Disco *crearDisco(char nombre[], char fecha[]);

//Inserta un disco a un artista
void agregarDiscoArtista(Artista *artista, Disco *nuevo);

//crea una nueva cancion
Cancion *crearCancion(char nombre[], int duracion, char origen[]);

//Agrega una cancion al disco/album
void agregarCancion(Disco *disco, Cancion *nueva);

//Libera toda la memoria del ABB de artistas
void liberarArtistas(Artista *raiz);

#endif