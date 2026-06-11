#ifndef ANUNCIOS_H
#define ANUNCIOS_H

typedef struct Anuncio Anuncio;
typedef struct ColaAnuncios ColaAnuncios;

//Nodo de anuncio
struct Anuncio{

    // Texto, MP3 o URL
    char contenido[200];

    // Empresa anunciante
    char anunciante[100];

    Anuncio *sig;
};

//Cola de anuncios
struct ColaAnuncios{

    // Primer anuncio
    Anuncio *frente;

    // Último anuncio
    Anuncio *final;
};

//Inserta un anuncio en la cola
void encolarAnuncio(ColaAnuncios *cola, char contenido[], char anunciante[]);

//Elimina el anuncio del frente
void desencolarAnuncio(ColaAnuncios *cola);

//Muestra todos los anuncios
void mostrarAnuncios(ColaAnuncios *cola);

//liberar todo los anuncios de la cola
void liberarAnuncios(ColaAnuncios *cola);

#endif