#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../include/playlist.h"
#include "../include/usuarios.h"
#include "../include/anuncios.h"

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

//Eliminar cancion del playlist
void eliminarCancionPlaylist(Playlist *playlist, char nombre[]){
    if(playlist==NULL){
        return;
    }
    NodoPlaylist *actual=playlist->canciones;
    NodoPlaylist *anterior=NULL;

    while(actual!=NULL){
        if(strcmp(actual->cancion->nombre, nombre)==0){
            //primer nodo
            if(anterior==NULL){
                playlist->canciones=actual->sig;
            }else{
                anterior->sig=actual->sig;
            }
            free(actual);
            printf("Cancion eliminada\n");
            return;
        }
        anterior=actual;
        actual=actual->sig;
    }
    printf("Cancion no encontrada en la playlist\n");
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

//Busca si una cancion ya existe en el playlist
int existeCancionPlaylist(Playlist *playlist, Cancion *cancion){
    if(playlist==NULL){
        return 0; //si el playlist esta vacio
    }
    NodoPlaylist *actual=playlist->canciones;
    while(actual!=NULL){
        if(actual->cancion==cancion){
            return 1; //si encuentra la cancion
        }
        actual = actual->sig;
    }
    return 0; //si no se encuentra la cancion
}

//Busca un playlist
Playlist *buscarPlaylist(Playlist *lista, char nombre[]){
    while(lista!=NULL){
        if(strcmp(lista->nombre, nombre)==0){
            return lista;
        }
        lista=lista->sig;
    }
    return NULL;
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

//Buscar el nodo anterior al que se esta reproduciendo
NodoPlaylist *buscarAnterior(Playlist *playlist, NodoPlaylist *actual){
    if(playlist==NULL || actual==NULL){
        return NULL;
    }
    NodoPlaylist *aux=playlist->canciones;
    if(aux==actual){
        return NULL;
    }
    while(aux!=NULL){
        if(aux->sig==actual){
            return aux;
        }
        aux=aux->sig;
    }
    return NULL;
}

//Mostrar cancion antes de reproducir
void mostrarCancion(Cancion *cancion){
    if(cancion==NULL){
        return;
    }

    printf("\n------------------------ CANCION ACTUAL -----------------------\n");
    printf("    Cancion : %s\n", cancion->nombre);
    printf("    Duracion: %d segundos\n", cancion->duracion);
    printf("    Origen  : %s\n", cancion->origen);
    printf("---------------------------------------------------------------\n");
}

//Reproducir cancion
void reproducirCancion(Usuario *usuario, Cancion *cancion){
    if(usuario==NULL || cancion==NULL){
        return;
    }

    printf("\n************************ REPRODUCIENDO ************************\n");
    printf("|    Cancion : %s\n", cancion->nombre);
    printf("|    Duracion: %d segundos\n", cancion->duracion);
    printf("***************************************************************\n");

    //Actualizar estadisticas
    cancion->reproducciones++;

    usuario->cancionesEscuchadas++;
    usuario->tiempoEscuchado+=cancion->duracion;
    if(!usuario->premium){
        usuario->cancionesDesdeAnuncio++;
    }

    agregarHistorial(usuario, cancion);
}
//Reproducir playlisy
void reproducirPlaylist(Usuario *usuario, Playlist *playlist, ColaAnuncios *cola){
    if(playlist==NULL){
        return;
    }

    if(playlist->canciones==NULL){
        printf("La playlist esta vacia\n");
        return;
    }

    NodoPlaylist *actual=playlist->canciones;

    int opcionReproducir;
    reproducirCancion(usuario, actual->cancion);
    do{
        printf("  1. Reproducir\n");
        printf("  2. Siguiente\n");
        printf("  3. Anterior\n");
        printf("  4. Mostrar actual\n");
        printf("5. Salir\n");
        
        printf("Opcion: ");
        while(scanf("%d",&opcionReproducir)!=1){
            getchar();
        }
        getchar();

        switch(opcionReproducir){
            case 1:{ //Reproducir cancion
                reproducirCancion(usuario, actual->cancion);
                if(usuario->cancionesDesdeAnuncio>=3){
                    reproducirAnuncio(cola, usuario);
                }
                break;
            }
            case 2:{ //Siguiente
                if(actual->sig!=NULL){
                    actual=actual->sig;
                    mostrarCancion(actual->cancion);
                }else{
                    printf("Ultima cancion\n");
                }
                break;
            }
            case 3:{ //Anterior
                NodoPlaylist *anterior=buscarAnterior(playlist, actual);
                if(anterior!=NULL){
                    actual=anterior;
                    mostrarCancion(actual->cancion);
                }else{
                    printf("Primera cancion\n");
                }
                break;
            }
            case 4:{ //Mostrar actual
                mostrarCancion(actual->cancion);
                break;
            }
            case 5:{ //Salir
                break;
            }
            default:{
                printf("Opcion invalida\n");
                break;
            }
        }
    }while(opcionReproducir!=5);
}
