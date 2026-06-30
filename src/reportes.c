#include <stdio.h> 
#include <stdlib.h>
#include <unistd.h>

#include "../include/reportes.h"
#include "../include/usuarios.h"

//Estructura auxiliar para almacenar artista favoritos
typedef struct Favorito{
    Artista *artista; 
    int reproducciones; //cantidad de reproducciones del artista
    struct Favorito *sig;
}Favorito;

//Estructura auxiliar para almacenar el top 5 de canciones
typedef struct{
    Cancion *cancion;
}TopCancion;

//Funciones que solo se utilizan en este modulo (static)
Favorito *buscarFavorito(Favorito *lista, Artista *artista){ //Busca un artista dentro de la lista de favoritos 
    while(lista!=NULL){
        if(lista->artista==artista){
            return lista;
        }
        lista=lista->sig;
    }
    return NULL;
}
void agregarFavorito(Favorito **lista, Artista *artista){ //Agrega un nuevo artista a la lista de favoritos
    Favorito *nuevo=malloc(sizeof(Favorito));

    nuevo->artista=artista;
    nuevo->reproducciones=1;

    nuevo->sig=*lista;
    *lista=nuevo;
}
void liberarFavoritos(Favorito *lista){ //Libera la memoria utilizada por la lista auxiliar
    Favorito *aux;
    while(lista!=NULL){
        aux=lista;
        lista=lista->sig;
        free(aux);
    }
}
void ordenarFavoritos(Favorito *lista){ //Ordena la lista de artistas favoritos de mayor a menor segun la cantidad de reproducciones
    if(lista==NULL){
        return;
    }

    int cambio;

    Favorito *i;
    Favorito *j;
    Artista *artistaTemp;
    int reproduccionesTemp;

    do{
        cambio=0;
        i=lista;
        while(i->sig!=NULL){
            j=i->sig;
            if(i->reproducciones < j->reproducciones){

                artistaTemp=i->artista;
                reproduccionesTemp=i->reproducciones;

                i->artista=j->artista;
                i->reproducciones=j->reproducciones;

                j->artista=artistaTemp;
                j->reproducciones=reproduccionesTemp;

                cambio=1;
            }
            i=i->sig;
        }
    }while(cambio);
}
void insertarTop5(TopCancion top[], Cancion *cancion){ //Inserta una cancion dentro del Top 5 mientrar mantiene el arreglo ordenado de mayor a menor reproducciones
    int i;
    for(i=0;i<5;i++){
        if(top[i].cancion==NULL ||
           cancion->reproducciones >
           top[i].cancion->reproducciones){

            int j;
            for(j=4;j>i;j--){
                top[j]=top[j-1];
            }
            top[i].cancion=cancion;
            break;
        }
    }
}
void recorrerCancionesArtista(Artista *artista, TopCancion top[]){ //Recorre todas las canciones de un artista e intenta agregarlas al Top 5
    Disco *disco=artista->listaDiscos;
    while(disco!=NULL){
        Cancion *cancion=disco->listaCanciones;
        while(cancion!=NULL){
            insertarTop5(top, cancion);
            cancion=cancion->sig;
        }
        disco=disco->sig;
    }
}
void recorrerArtistasTop5(Artista *raiz, TopCancion top[]){ //Recorre todo el ABB de artistas para obtener las canciones mas reproducidas
    if(raiz==NULL){
        return;
    }
    recorrerArtistasTop5(raiz->izq, top);
    recorrerCancionesArtista(raiz, top);
    recorrerArtistasTop5(raiz->der, top);
}

//FUNCIONES PRINCIPALES

//Genera el Top 5 de canciones mas reproducidas.
void generarTop5Canciones(Artista *raiz){
    if(raiz==NULL){
        printf("No existen artistas registrados\n");
        return;
    }

    TopCancion top[5];
    int i;
    for(i=0;i<5;i++){
        top[i].cancion=NULL;
    }
    recorrerArtistasTop5(raiz, top);

    printf("\n================== TOP 5 CANCIONES EN SPOTIFY =================\n");
    for(i=0;i<5;i++){
        if(top[i].cancion!=NULL){
            printf("%d. %s\n", i+1, top[i].cancion->nombre);
            printf("   Artista: %s\n", top[i].cancion->artista->nombre);
            printf("   Reproducciones: %d\n\n", top[i].cancion->reproducciones);
        }
    }
    printf("===============================================================\n");
}

//Genera el reporte de artistas preferidos por un usuario.
void generarArtistasFavoritos(Usuario *usuario){
    if(usuario==NULL){
        printf("Usuario no encontrado\n");
        return;
    }

    if(usuario->historial==NULL){
        printf("El usuario no tiene historial.\n");
        return;
    }

    Favorito *lista=NULL;
    Reproduccion *actual=usuario->historial;
    while(actual!=NULL){
        Artista *artista=actual->cancion->artista;
        Favorito *aux=buscarFavorito(lista, artista);
        if(aux==NULL){
            agregarFavorito(&lista, artista);
        }else{
            aux->reproducciones++;
        }
        actual=actual->sig;
    }

    ordenarFavoritos(lista); //Ordenar de mayor a menor
    
    printf("\n====================== ARTISTAS FAVORITOS =====================\n");
    printf("Usuario: %s\n\n", usuario->username);

    Favorito *aux=lista;

    int puesto=1;

    while(aux!=NULL){
        printf("%d. %s\n", puesto, aux->artista->nombre);
        printf("   Reproducciones: %d\n\n", aux->reproducciones);

        puesto++;
        aux=aux->sig;
    }
    printf("===============================================================\n");
    liberarFavoritos(lista);
}

//Genera el tiempo total de reproduccion.
void generarTiempoTotal(Usuario *usuario){
    if(usuario==NULL){
        printf("Usuario no encontrado\n");
        return;
    }

    int segundos=usuario->tiempoEscuchado;

    int horas=segundos/3600;
    segundos%=3600;

    int minutos=segundos/60;
    segundos%=60;

    printf("\n=========================== REPORTE ===========================\n");
    printf("Usuario             : %s\n", usuario->username);
    printf("Canciones escuchadas: %d\n", usuario->cancionesEscuchadas);
    printf("\n------------------------- TIEMPO TOTAL ------------------------\n");
    printf("    Horas   : %d\n", horas);
    printf("    Minutos : %d\n", minutos);
    printf("    Segundos: %d\n", segundos);
    printf("===============================================================\n");
}

//Genera el reporte de anuncios mostrados a usuarios free.
void generarReporteAnuncios(Usuario *usuario){
    if(usuario==NULL){
        printf("Usuario no encontrado\n");
        return;
    }

    if(usuario->premium){
        printf("Usuario : %s\n", usuario->username);
        printf("Usuario Premium\n");
        printf("No recibe anuncios.\n");
        return;
    }
    printf("\n===================== REPORTE DE ANUNCIOS =====================\n");
    printf("Usuario : %s\n", usuario->nombre);
    printf("Anuncios mostrados : %d\n", usuario->anunciosEscuchados);

    printf("===============================================================\n");
}


//Funciones para generar los archivos .txt

void generarTop5Cancionestxt(Artista *raiz){
    FILE *archivo=fopen("data/reportesUsuario/Top5Canciones.txt", "w"); // crea el reporte
    if (archivo==NULL) {
        printf("Err. al crear el reporte T5C\n");
        return;
    }

    if(raiz==NULL){
        fprintf(archivo, "No existen artistas registrados\n");
        fclose(archivo);
        return;
    }

    TopCancion top[5];
    int i;
    for(i=0;i<5;i++){
        top[i].cancion=NULL;
    }
    recorrerArtistasTop5(raiz, top);

    printf("\n========== TOP 5 CANCIONES EN SPOTIFY ==========\n");
    for(i=0;i<5;i++){
        if(top[i].cancion!=NULL){
            fprintf(archivo, "%d. %s\n", i+1, top[i].cancion->nombre);
            fprintf(archivo, "   Artista: %s\n", top[i].cancion->artista->nombre);
            fprintf(archivo, "   Reproducciones: %d\n\n", top[i].cancion->reproducciones);
        }
    }
    fprintf(archivo, "================================================\n");

    fclose(archivo);
}
void generarArtistasFavoritostxt(Usuario *usuario){
    FILE *archivo=fopen("data/reportesUsuario/ArtistasFavoritos.txt", "w"); // crea el reporte
    if (archivo==NULL){
        printf("Err. al crear el reporte AF\n");
        return;
    }

    if(usuario==NULL){
        fprintf(archivo, "Usuario no encontrado\n");
        fclose(archivo);
        return;
    }

    if(usuario->historial==NULL){
        fprintf(archivo, "El usuario no tiene historial.\n");
        fclose(archivo);
        return;
    }

    Favorito *lista=NULL;
    Reproduccion *actual=usuario->historial;
    while(actual!=NULL){
        Artista *artista=actual->cancion->artista;
        Favorito *aux=buscarFavorito(lista, artista);
        if(aux==NULL){
            agregarFavorito(&lista, artista);
        }else{
            aux->reproducciones++;
        }
        actual=actual->sig;
    }

    ordenarFavoritos(lista); //Ordenar de mayor a menor

    fprintf(archivo, "\n========= ARTISTAS FAVORITOS =========\n");
    fprintf(archivo, "Usuario: %s\n\n", usuario->username);

    Favorito *aux=lista;

    int puesto=1;

    while(aux!=NULL){
        fprintf(archivo, "%d. %s\n", puesto, aux->artista->nombre);
        fprintf(archivo, "   Reproducciones: %d\n\n", aux->reproducciones);

        puesto++;
        aux=aux->sig;
    }
    fprintf(archivo, "======================================\n");
    liberarFavoritos(lista);

    fclose(archivo);
}
void generarTiempoTotaltxt(Usuario *usuario){
    FILE *archivo=fopen("data/reportesUsuario/TiempoTotal.txt", "w"); // crea el reporte
    if (archivo==NULL){
        printf("Err. al crear el reporte TT\n");
        return;
    }

    if(usuario==NULL){
        fprintf(archivo, "Usuario no encontrado\n");
        fclose(archivo);
        return;
    }

    int segundos=usuario->tiempoEscuchado;

    int horas=segundos/3600;
    segundos%=3600;

    int minutos=segundos/60;
    segundos%=60;

    fprintf(archivo, "\n============= REPORTE =============\n");
    fprintf(archivo, "Usuario             : %s\n", usuario->username);
    fprintf(archivo, "Canciones escuchadas: %d\n", usuario->cancionesEscuchadas);
    fprintf(archivo, "\n---------- TIEMPO TOTAL ----------\n");
    fprintf(archivo, "    Horas   : %d\n", horas);
    fprintf(archivo, "    Minutos : %d\n", minutos);
    fprintf(archivo, "    Segundos: %d\n", segundos);
    fprintf(archivo, "===================================\n");

    fclose(archivo);
}
void generarReporteAnunciostxt(Usuario *usuario){
    FILE *archivo=fopen("data/reportesUsuario/ReporteAnuncios.txt", "w"); // crea el reporte
    if (archivo==NULL){
        printf("Err. al crear el reporte RA\n");
        char ruta[1024];
        getcwd(ruta, sizeof(ruta));
        printf("Directorio actual: %s\n", ruta);
        return;
    }

    if(usuario==NULL){
        fprintf(archivo, "Usuario no encontrado\n");
        fclose(archivo);
        return;
    }

    if(usuario->premium){
        fprintf(archivo, "Usuario : %s\n", usuario->username);
        fprintf(archivo, "Usuario Premium\n");
        fprintf(archivo, "No recibe anuncios.\n");
        fclose(archivo);
        return;
    }

    fprintf(archivo, "\n======= REPORTE DE ANUNCIOS =======\n");
    fprintf(archivo, "Usuario : %s\n", usuario->nombre);
    fprintf(archivo, "Anuncios mostrados : %d\n", usuario->anunciosEscuchados);
    fprintf(archivo, "====================================\n");

    fclose(archivo);
}