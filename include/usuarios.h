#ifndef USUARIOS_H
#define USUARIOS_H

#include "playlist.h"
#include "historial.h"

//Declaracion anticipada para evitar dependencias circulares
typedef struct Usuario Usuario;
typedef struct Amigo Amigo;
typedef struct Premium Premium;

//Informacion del plan premium
struct Premium{
    float valor; //costo de mensualidad
    int validezDias; //dias de validez
};

//Nodo de la lista de amigos
struct Amigo{
    Usuario *usuario; 
    Amigo *sig;
};

//Nodo del ABB de usuarios
struct Usuario{

    // Datos personales
    char correo[100];
    char nombre[100];
    char pais[50];
    char username[50];
    char password[50];

    
    int premium; // 0 = Free: 1 = Premium
    Premium plan;

    //Campos que se agregaron para ayudar con los reportes
    int cancionesEscuchadas;
    int tiempoEscuchado;
    int cancionesDesdeAnuncio;
    int anunciosEscuchados;
    char fechaCompra[11];

    Playlist *playlists; // Lista de playlists del usuario
    Reproduccion *historial; // Historial de reproducciones (pila)
    Amigo *amigos; // Lista de amigos

    // Hijos del ABB
    Usuario *izq;
    Usuario *der;
};

//Crea un nuevo usuario en memoria dinamica
Usuario *crearUsuario(char correo[], char nombre[], char pais[], char username[], char password[]);

//Inserta un usuario en el ABB
Usuario *insertarUsuario(Usuario *raiz, Usuario *nuevo);

//Busca un usuario por correo electronico
Usuario *buscarUsuario(Usuario *raiz, char correo[]);

//Muestra los usuarios del arbol
void mostrarUsuarios(Usuario *raiz);

//Modifica los datos de un usuario
void modificarUsuario(Usuario *usuario, int opcion);

//Obtener el menor nodo de un subarbol
Usuario *obtenerMenor(Usuario *raiz);

//liberar un usuario por completo
void liberarUsuarioCompleto(Usuario *u);

//Elimina un usuario
Usuario *eliminarUsuario(Usuario *raiz, char correo[]);

//Liberar memoria para todos los usuarios
void liberarUsuarios(Usuario *raiz);

//Liberar memoria para amigos
void liberarAmigos(Amigo *lista);

//Busca si un amigo esta en la lista de amigos
int existeAmigo(Usuario *usuario, Usuario *amigo);

//Agrega un amigo
void agregarAmigo(Usuario *usuario, Usuario *amigo);

//Verificar si el plan premium sigue vigente
void verificarPremium(Usuario *usuario);

//Compra el plan Premium por 30 dias
void comprarPremium(Usuario *usuario);

//Devuelve la cancion mas escuchada de un usuario
Cancion *cancionFavorita(Usuario *usuario);

#endif