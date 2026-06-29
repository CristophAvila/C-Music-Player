#include <stdio.h> 
#include <stdlib.h>
#include <string.h>

#include "../include/artistas.h"
#include "../include/utils.h"

//Crea un artista
Artista *crearArtista(char nombre[]){
    Artista *nuevo=malloc(sizeof(Artista));
    if(nuevo==NULL){
        printf("Err. No hay memoria disponible\n");
        return NULL;
    }
    strcpy(nuevo->nombre, nombre);

    nuevo->listaDiscos=NULL;
    nuevo->izq=NULL;
    nuevo->der=NULL;

    return nuevo;
}

//Inserta un artista en el ABB
Artista *insertarArtista(Artista *raiz, char nombre[]){
    if(raiz==NULL){
        printf("creando artista\n");
        return crearArtista(nombre);
    }
    if(strcmp(nombre, raiz->nombre)<0){
        raiz->izq=insertarArtista(raiz->izq, nombre);
    }else if(strcmp(nombre, raiz->nombre)>0){
        raiz->der=insertarArtista(raiz->der, nombre);
    }else{
        printf("El artista ya existe\n");
    }
    return raiz;
}

//Busca un artista por nombre
Artista *buscarArtista(Artista *raiz, char nombre[]){
    if(raiz==NULL){
        return NULL;
    }

    int comparacion=comparacionCadenas(nombre, raiz->nombre);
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
        return NULL;
    }

    strcpy(nuevo->nombre, nombre);
    strcpy(nuevo->fecha, fecha);

    nuevo->listaCanciones=NULL;
    nuevo->sig=NULL;

    return nuevo;
}

//Inserta un disco a un artista
void agregarDiscoArtista(Artista *artista, Disco *nuevo){
    if(artista==NULL || nuevo==NULL){
        return;
    }
    if(artista->listaDiscos==NULL){
        artista->listaDiscos=nuevo;
        return;
    }
    Disco *actual=artista->listaDiscos;
    while(actual->sig!=NULL){
        actual=actual->sig;
    }
    actual->sig=nuevo;
}

//Busca un disco dentro de un artista
Disco *buscarDisco(Artista *artista, char nombre[]){
    if(artista==NULL){
        return NULL;
    }
    Disco *aux=artista->listaDiscos;
    
    while(aux!=NULL){
        int comparacion=comparacionCadenas(aux->nombre, nombre);
        if(comparacion==0){
            return aux;
        }
        aux=aux->sig;
    }
    return NULL;
}

//crea una nueva cancion
Cancion *crearCancion(char nombre[], int duracion, char origen[], Artista *artista){
    Cancion *nuevo=malloc(sizeof(Cancion));
    if(nuevo==NULL){
        printf("Err. No hay memoria disponible\n");
        return NULL;
    }

    strcpy(nuevo->nombre, nombre);
    nuevo->duracion=duracion;
    strcpy(nuevo->origen, origen);
    nuevo->reproducciones=0;
    nuevo->artista=artista;
    nuevo->sig=NULL;

    return nuevo;
}

//Agrega una cancion al disco/album
void agregarCancion(Artista *artista, Disco *disco, Cancion *nueva){
    nueva->artista=artista;
    if(disco==NULL || nueva==NULL){
        return;
    }

    if(disco->listaCanciones==NULL){
        disco->listaCanciones=nueva;
        return;
    }

    Cancion *actual=disco->listaCanciones;
    while(actual->sig!=NULL){
        actual=actual->sig;
    }
    actual->sig=nueva;
}

//Busca un cancion
Cancion *buscarCancion(Disco *disco, char nombre[]){
    Cancion *aux=disco->listaCanciones;
    while(aux!=NULL){
        int comparacion=comparacionCadenas(aux->nombre, nombre);
        if(comparacion==0){
            return aux;
        }
        aux=aux->sig;
    }
    return NULL;
}

//Libera toda la memoria del ABB de artistas
void liberarArtistas(Artista *raiz){
    if(raiz==NULL){
        return;
    }
    liberarArtistas(raiz->izq);
    liberarArtistas(raiz->der);

    Disco *auxDisco;
    Cancion *auxCancion;

    while(raiz->listaDiscos!=NULL){
        //primero liberamos las canciones del disco
        while(raiz->listaDiscos->listaCanciones!=NULL){
            auxCancion=raiz->listaDiscos->listaCanciones;
            raiz->listaDiscos->listaCanciones=raiz->listaDiscos->listaCanciones->sig;
            free(auxCancion);
        }
        
        //El disco ya no tiene canciones liberamos el disco
        auxDisco=raiz->listaDiscos;
        raiz->listaDiscos=raiz->listaDiscos->sig;
        free(auxDisco);
    }
    free(raiz);
}

