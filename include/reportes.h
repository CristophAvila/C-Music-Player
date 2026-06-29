#ifndef REPORTES_H
#define REPORTES_H

#include "artistas.h"
//Declaracion anticipada para evitar dependencias circulares
typedef struct Usuario Usuario; //en vez de <#include "usuarios.h">


//Genera el Top 5 de canciones mas reproducidas.
void generarTop5Canciones(Artista *raiz);

//Genera el reporte de artistas preferidos por un usuario.
void generarArtistasFavoritos(Usuario *usuario);

//Genera el tiempo total de reproduccion.
void generarTiempoTotal(Usuario *usuario);

//Genera el reporte de anuncios mostrados a usuarios free.
void generarReporteAnuncios(Usuario *usuario);

//Funciones para generar los archivos .txt

void generarTop5Cancionestxt(Artista *raiz);
void generarArtistasFavoritostxt(Usuario *usuario);
void generarTiempoTotaltxt(Usuario *usuario);
void generarReporteAnunciostxt(Usuario *usuario);
#endif