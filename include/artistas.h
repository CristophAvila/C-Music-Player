#ifndef ARTISTAS_H
#define ARTISTAS_H

typedef struct Cancion Cancion;
typedef struct Disco Disco;
typedef struct Artista Artista;

//Nodo de la lista de canciones
struct Cancion{
    char nombre[100]; // Nombre de la cancion
    int duracion; // Duracion en segundos
    char origen[200]; // MP3, URL, etc.
    int reproducciones; // Cantidad de reproducciones

    Artista *artista; //asignamos el artista de la cancion ayuda con los reportes
    Cancion *sig;
};

//Nodo de la lista de discos/albums
struct Disco{

    char nombre[100]; //Nombre del disco
    char fecha[20]; // Fecha de lanzamiento
    Cancion *listaCanciones; // Lista de canciones
    Disco *sig;
};

//Nodo del ABB de artistas
struct Artista{
    char nombre[100]; //nombre del artista
    Disco *listaDiscos; // Lista de discos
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

//Busca un disco dentro de un artista
Disco *buscarDisco(Artista *artista, char nombre[]);

//crea una nueva cancion
Cancion *crearCancion(char nombre[], int duracion, char origen[], Artista *artista);

//Agrega una cancion al disco/album
void agregarCancion(Artista *artista, Disco *disco, Cancion *nueva);

//Busca un cancion
Cancion *buscarCancion(Disco *disco, char nombre[]);

//Libera toda la memoria del ABB de artistas
void liberarArtistas(Artista *raiz);


#endif