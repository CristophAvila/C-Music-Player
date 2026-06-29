#include <stdio.h> 
#include <stdlib.h>
#include <string.h>

#include "../include/anuncios.h"
#include "../include/usuarios.h"


//Inserta un anuncio en la cola
void encolarAnuncio(ColaAnuncios *cola, char contenido[], char anunciante[]){
    Anuncio *nuevo=malloc(sizeof(Anuncio));
    if(nuevo==NULL){
        printf("Err. No hay memoria disponible\n");
        return;
    }

    strcpy(nuevo->contenido, contenido);
    strcpy(nuevo->anunciante, anunciante);
    nuevo->sig=NULL;

    if(cola->frente==NULL){
        cola->frente=nuevo;
        cola->final=nuevo;
    }else{
        cola->final->sig=nuevo;
        cola->final=nuevo;
    }
}

//Elimina el anuncio del frente
void desencolarAnuncio(ColaAnuncios *cola){
    if(cola->frente==NULL){
        printf("No hay anuncios que eliminar\n");
        return;
    }   
    Anuncio *aux=cola->frente;
    cola->frente=cola->frente->sig;
    
    if(cola->frente==NULL){
        cola->final=NULL;
    }

    free(aux);
}

//Muestra todos los anuncios
void mostrarAnuncios(ColaAnuncios *cola){
    if(cola->frente==NULL){
        printf("No hay anuncios que mostrar\n");
        return;
    }
    Anuncio *aux=cola->frente;
    while(aux!=NULL){
        printf("\n--------------------------------------\n");
        printf("Anunciante: %s\n", aux->anunciante);
        printf("Contenido : %s\n", aux->contenido);
        
        aux=aux->sig;
    }
}

//liberar todo los anuncios de la cola
void liberarAnuncios(ColaAnuncios *cola){
    Anuncio *aux;
    while(cola->frente!=NULL){
        aux=cola->frente;
        cola->frente=cola->frente->sig;
        free(aux);
    }
    cola->final=NULL;
}

//Inicializar la cola de anuncios en vacio
void inicializarCola(ColaAnuncios *cola){
    cola->frente=NULL;
    cola->final=NULL;
}

//funcion para reproducir Anuncios
void reproducirAnuncio(ColaAnuncios *cola, Usuario *usuario){
    if(usuario==NULL || cola==NULL){
        return;
    }

    if(cola->frente==NULL){
        printf("No hay anuncios disponibles.\n");
        return;
    }

    Anuncio *actual = cola->frente;

    printf("\n===============================================================\n");
    printf("          PUBLICIDAD \n");
    printf("----------------------------------------------------------------\n");
    printf("Anunciante: %s\n", actual->anunciante);
    printf("Anuncio   : %s\n", actual->contenido);
    printf("==============================================================\n");

    usuario->anunciosEscuchados++;
    usuario->cancionesDesdeAnuncio = 0;

    // Mover el anuncio al final para rotarlo
    if(cola->frente != cola->final){
        cola->frente = actual->sig;
        cola->final->sig = actual;
        cola->final = actual;
        actual->sig = NULL;
    }
}
