#ifndef REPORTES_H
#define REPORTES_H

#include "usuarios.h"
#include "artistas.h"

//Genera el Top 5 de canciones mas reproducidas.
void generarTop5Canciones(Artista *raiz);

//Genera el reporte de artistas preferidos por un usuario.
void generarArtistasFavoritos(Usuario *usuario);

//Genera el tiempo total de reproduccion.
void generarTiempoTotal(Usuario *usuario);

//Genera el reporte de anuncios mostrados a usuarios free.
void generarReporteAnuncios(Usuario *usuario, int anunciosMostrados);

#endif