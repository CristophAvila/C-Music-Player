#ifndef DATOS_H
#define DATOS_H

#include "artistas.h"
#include "usuarios.h"
#include "anuncios.h"


//Carga datos iniciales para los artista
void cargarDatosInicialesArtistas(Artista **raiz);

//Carga datos iniciales para los usuarios de prueba
void cargarDatosInicialesUsuarios(Usuario **raiz, Artista *raizArtistas);

//Inicializar los anuncios
void cargarDatosInicialesAnuncios(ColaAnuncios *cola);

#endif