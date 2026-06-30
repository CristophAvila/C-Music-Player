#ifndef UTILS_H
#define UTILS_H

#include "usuarios.h"

//Limpia la pantalla.
void limpiarPantalla();

//Muestra la informacion del usuario conectado
void mostrarUsuarioConectado(Usuario *usuario);

//Imprime un titulo centrado
void imprimirTitulo(char titulo[]);

//Muestra el menu principal.
int mostrarMenuPrincipal();

// Muestra el menu de usuarios.
int mostrarMenuUsuarios();

//Muestra el menu de artistas.
int mostrarMenuArtistas();

//Muestra el menu de gestionar disco
int mostrarMenuGestionarDisco();

//Muestra el menu de playlists.
int mostrarMenuPlaylists();

//Muestra que dato quiere modificar
int mostrarOpcionesModificar();

//Verifica si una fecha tiene un formato valido dd/mm/aaaa.
int validarFecha(char fecha[]);

//Verifica si un correo electronico posee un formato basico valido.
int validarCorreo(char correo[]);

//Convierte una cadena a mayusculas.
void convertirMayusculas(char cadena[]);

//Convierte una cadena a minusculas.
void convertirMinusculas(char cadena[]);

//Compara dos cadenas
int comparacionCadenas(char cadena[], char aux[]);

//obtener informacion del usuario
void obtenerInfo(char mensaje[], char info[], int tamano);

//Valida si es administrador
int validarAdmin(char adminUsername[], char adminPascode[], char username[100], char password[50]);

//Muestra el menu principal para el usuario.
int mostrarMenuPrincipalUsuario();

//Muestra el menu de reportes
int mostrarMenuReportes();

//Logo de Spotify en ansii art
void logoSpotify();
#endif