#ifndef ANUNCIOS_H
#define ANUNCIOS_H

typedef struct Anuncio Anuncio;
typedef struct ColaAnuncios ColaAnuncios;

//Nodo de anuncio
struct Anuncio{
    char contenido[200]; // Texto, MP3 o URL
    char anunciante[100]; // Empresa anunciante
    Anuncio *sig;
};

//Cola de anuncios
struct ColaAnuncios{
    Anuncio *frente; // Primer anuncio
    Anuncio *final; // Ultimo anuncio
};

//Inserta un anuncio en la cola
void encolarAnuncio(ColaAnuncios *cola, char contenido[], char anunciante[]);

//Elimina el anuncio del frente
void desencolarAnuncio(ColaAnuncios *cola);

//Muestra todos los anuncios
void mostrarAnuncios(ColaAnuncios *cola);

//liberar todo los anuncios de la cola
void liberarAnuncios(ColaAnuncios *cola);

//Inicializar la cola de anuncios en vacio
void inicializarCola(ColaAnuncios *cola);

#endif