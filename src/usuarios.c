#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <time.h>

#include "../include/usuarios.h"
#include "../include/utils.h"
#include "../include/historial.h"
#include "../include/playlist.h"


//Crea un nuevo usuario en memoria dinamica
Usuario *crearUsuario(char correo[], char nombre[], char pais[], char username[], char password[]){
    Usuario *nuevo=malloc(sizeof(Usuario));
    if(nuevo==NULL){
        printf("Err. No hay espacio en memoria\n");
        return NULL;
    }

    //Copio los datos en nuevo
    strcpy(nuevo->correo, correo);
    strcpy(nuevo->nombre, nombre);
    strcpy(nuevo->pais, pais);
    strcpy(nuevo->username, username);
    strcpy(nuevo->password, password);

    nuevo->premium=0;

    nuevo->plan.valor=9.99;
    nuevo->plan.validezDias=0;

    nuevo->cancionesEscuchadas=0;
    nuevo->tiempoEscuchado=0;
    nuevo->cancionesDesdeAnuncio=0;
    nuevo->anunciosEscuchados=0;
    nuevo->fechaCompra[0]='\0';

    nuevo->playlists=NULL;
    nuevo->historial=NULL;
    nuevo->amigos=NULL;

    nuevo->izq=NULL;
    nuevo->der=NULL;

    return nuevo;
}

//Inserta un usuario en el ABB
Usuario *insertarUsuario(Usuario *raiz, Usuario *nuevo){
    if(raiz==NULL){ //no existe una raiz 
        return nuevo;
    }
    if(strcmp(nuevo->correo, raiz->correo)<0){
        raiz->izq=insertarUsuario(raiz->izq, nuevo);
    }else if(strcmp(nuevo->correo, raiz->correo)>0){
        raiz->der=insertarUsuario(raiz->der, nuevo);
    }else{
        
        printf("%s :Err. Ya existe un usuario con este correo.\n", nuevo->correo);
        free(nuevo);
    }
    return raiz;
}

//Busca un usuario por correo electronico
Usuario *buscarUsuario(Usuario *raiz, char correo[]){
    if(raiz==NULL){ //caso base
        return NULL;
    }
    if(strcmp(correo, raiz->correo)==0){
        return raiz;
    }
    if(strcmp(correo, raiz->correo)<0){
        return buscarUsuario(raiz->izq, correo);
    }

    return buscarUsuario(raiz->der, correo);
}

//Muestra los usuarios del arbol
void mostrarUsuarios(Usuario *raiz){
    if(raiz==NULL){
        return;
    }
    mostrarUsuarios(raiz->izq);
    
    printf("\n---------------------------------------------------------------\n");
    printf("Correo   : %s\n", raiz->correo);
    printf("Nombre   : %s\n", raiz->nombre);
    printf("Pais     : %s\n", raiz->pais);
    printf("Username : %s\n", raiz->username);

    if(raiz->premium){
        printf("Plan     : Premium\n");
    }else{
        printf("Plan     : Free\n");
    }
    printf("\n---------------------------------------------------------------\n");

    mostrarUsuarios(raiz->der);
}

//Modifica los datos de un usuario
void modificarUsuario(Usuario *usuario, int opcion){ //todavia falta hacer aqui
    
    //Se modifica el dato segun la opcion
    switch(opcion){
        case 1:{ //Nombre
            char info[100];
            printf("Nombre actual: %s\n", usuario->nombre);
            obtenerInfo("Ingrese el nuevo nombre: ", info, 100);
            strcpy(usuario->nombre, info);
            break;
        }
        case 2:{ //Pais
            char info[100];
            printf("Pais actual: %s\n", usuario->pais);
            obtenerInfo("Ingrese el nuevo pais: ", info, 50);
            strcpy(usuario->pais, info);
            break;
        }
        case 3:{ //Username
            char info[100];
            printf("Username actual: %s\n", usuario->username);
            obtenerInfo("Ingrese el nuevo username: ", info, 50);
            strcpy(usuario->username, info);
            break;
        }
        case 4:{//Password
            char info[100];
            printf("Password actual: %s\n", usuario->password);
            obtenerInfo("Ingrese el nuevo password: ", info, 50);
            strcpy(usuario->password, info);
            break;
        }
        case 5:{ //Regresa
            break;
        }
        default:{
            printf("Opcion invalida\n");
            break;
        }
    }
}

//Obtener el menor nodo de un subarbol
Usuario *obtenerMenor(Usuario *raiz){
    while(raiz!=NULL && raiz->izq!=NULL){
        raiz=raiz->izq;
    }

    return raiz;
}

//liberar un usuario por completo
void liberarUsuarioCompleto(Usuario *u){
    if(u==NULL){
        return;
    }

    liberarAmigos(u->amigos);
    liberarHistorial(u->historial);
    liberarPlaylist(u->playlists);
    free(u);
}

//Elimina un usuario
Usuario *eliminarUsuario(Usuario *raiz, char correo[]){
    if(raiz==NULL){
        return NULL;
    }
    //comparo el correo para saber si es menor, mayor o igual al correo en el nodo raiz
    int comparacion=strcmp(correo, raiz->correo); 

    if(comparacion<0){
        raiz->izq=eliminarUsuario(raiz->izq, correo);
    }else if(comparacion>0){
        raiz->der=eliminarUsuario(raiz->der, correo);
    }else{
        // Caso 1: sin hijos
        if(raiz->izq==NULL && raiz->der==NULL){
            
            liberarUsuarioCompleto(raiz);
            return NULL;
        }

        // Caso 2: un hijo 
        if(raiz->izq == NULL){
            Usuario *temp=raiz->der;

            liberarUsuarioCompleto(raiz);
            return temp;
        }

        if(raiz->der==NULL){
            Usuario *temp=raiz->izq;

            liberarUsuarioCompleto(raiz);
            return temp;
        }

        // Caso 3: dos hijos
        Usuario *sucesor=obtenerMenor(raiz->der);
        strcpy(raiz->correo, sucesor->correo);
        strcpy(raiz->nombre, sucesor->nombre);
        strcpy(raiz->pais, sucesor->pais);
        strcpy(raiz->username, sucesor->username);
        strcpy(raiz->password, sucesor->password);

        //Librero datos guardados en raiz
        liberarAmigos(raiz->amigos);
        liberarHistorial(raiz->historial);
        liberarPlaylist(raiz->playlists);

        //asigno los datos de sucesor a raiz
        raiz->amigos = sucesor->amigos;
        raiz->historial = sucesor->historial;
        raiz->playlists = sucesor->playlists;

        //Elimino las referencias de sucesor a las listas
        sucesor->amigos = NULL;
        sucesor->historial = NULL;
        sucesor->playlists = NULL;
        raiz->premium=sucesor->premium;
        raiz->plan=sucesor->plan;
        
        raiz->der = eliminarUsuario(raiz->der, sucesor->correo);
    }

    return raiz;
}

//Liberar memoria para todos los usuarios
void liberarUsuarios(Usuario *raiz){
    if(raiz == NULL){
        return;
    }

    liberarUsuarios(raiz->izq);
    liberarUsuarios(raiz->der);

    liberarUsuarioCompleto(raiz);
}

//Liberar memoria para amigos
void liberarAmigos(Amigo *lista){
    Amigo *aux;
    while(lista!=NULL){
        aux = lista;
        lista = lista->sig;

        free(aux);
    }
}

//Busca si un amigo esta en la lista de amigos
int existeAmigo(Usuario *usuario, Usuario *amigo){
    if(usuario==NULL || amigo==NULL){
        return 0;
    }

    Amigo *actual=usuario->amigos;
    while(actual!=NULL){
        if(actual->usuario==amigo){
            return 1; //El amigo ya existe
        }
        actual=actual->sig;
    }
    
    return 0; //No existe
}

//Agrega un amigo
void agregarAmigo(Usuario *usuario, Usuario *amigo){
    if(usuario==NULL || amigo==NULL){
        return;
    }

    if(usuario==amigo){
        printf("No puedes agregarte a ti mismo\n");
        return;
    }

    if(existeAmigo(usuario, amigo)){
        printf("Ese usuario ya es tu amigo\n");
        return;
    }

    Amigo *nuevo=malloc(sizeof(Amigo));
    nuevo->usuario=amigo;
    nuevo->sig=usuario->amigos;
    usuario->amigos=nuevo;
    printf("Amigo agregado correctamente\n");
}

//Verificar si el plan premium sigue vigente
void verificarPremium(Usuario *usuario){
    if(usuario==NULL || !usuario->premium){
        return;
    }

    int dia, mes, anio;
    sscanf(usuario->fechaCompra, "%d/%d/%d", &dia, &mes, &anio); //obtener la fecha de comora almacenada en el usuario
   
    struct tm compra={0}; //convertir la fecha de compra a formato time_t
    compra.tm_mday=dia;
    compra.tm_mon=mes-1;
    compra.tm_year=anio-1900;

    time_t fechaCompra=mktime(&compra);
    time_t fechaActual=time(NULL);

    int dias=(int)(difftime(fechaActual, fechaCompra)/(60*60*24)); //calcular los dias transcurridos desde la compra
    if(dias>=30){ //si han pasado 30 dias
        usuario->premium=0; //plan premium expira
        usuario->fechaCompra[0]='\0'; //Elimina la fecha de compra si el plan expira

        printf("\n===============================================================\n");
        printf("              Su suscripcion Premium ha expirado\n");
        printf("                Ahora pertenece al plan Free\n");
        printf("===============================================================\n");
    }else{
        printf("\n===============================================================\n");
        printf("                     Bienvenido %s\n", usuario->username);
        printf("                    Premium activo.\n");
        printf("                   Dias restantes: %d\n", 30-dias);
        printf("===============================================================\n");
    }
}

//Compra el plan Premium por 30 dias
void comprarPremium(Usuario *usuario){
    if(usuario==NULL){
        return;
    }

    if(usuario->premium){
        printf("Usted ya posee un plan Premium.\n");
        return;
    }

    //Obtener la fecha actual del sistema
    time_t hoy=time(NULL);
    struct tm *fecha=localtime(&hoy);
    sprintf(usuario->fechaCompra, "%02d/%02d/%04d", fecha->tm_mday, fecha->tm_mon+1, fecha->tm_year+1900); //guardar la fecha de compra del usuario
    usuario->premium=1; //activa el plan premium

    printf("\n===============================================================\n");
    printf("                 ¡Compra realizada con exito!\n");
    printf("               Plan Premium activado por 30 dias.\n");
    printf("                   Fecha de compra: %s\n", usuario->fechaCompra);
    printf("                      Valor de compra: $%.2f\n", usuario->plan.valor);
    printf("===============================================================\n");
}

//Estructura aux para contar cuantas veces aparece cada cancion en el historial
typedef struct ContadorCancion{
    Cancion *cancion; //cancion almacenada
    int reproducciones; //cantidad de veces en el historial
    struct ContadorCancion *sig;
}ContadorCancion;

// tres funciones estaticas
ContadorCancion *buscarContador(ContadorCancion *lista, Cancion *cancion){ //Busca una cancion dentro de la lista de contadores
    while(lista!=NULL){
        if(lista->cancion==cancion){
            return lista;
        }
        lista=lista->sig; //la cancion ya existe en la lista
    }
    return NULL; //la cancion no ha sido registrada
}
void agregarContador(ContadorCancion **lista, Cancion *cancion){ //agrega una cancion a la lista aux
    ContadorCancion *nuevo=malloc(sizeof(ContadorCancion));
    nuevo->cancion=cancion;
    nuevo->reproducciones=1; //si se agrega por primera vez ya tiene una reproduccion
    nuevo->sig=*lista; //inserta al inicio de la lista
    *lista=nuevo;
}
void liberarContadores(ContadorCancion *lista){ //libera toda la memoria del heap que se utilizo 
    ContadorCancion *aux;
    while(lista!=NULL){
        aux=lista;
        lista=lista->sig;
        free(aux);
    }
}

//Devuelve la cancion mas escuchada de un usuario
Cancion *cancionFavorita(Usuario *usuario){
    if(usuario==NULL || usuario->historial==NULL){
        return NULL;
    }

    ContadorCancion *lista=NULL;
    Reproduccion *actual=usuario->historial;
    while(actual!=NULL){
        ContadorCancion *aux=buscarContador(lista, actual->cancion);
        if(aux==NULL){
            agregarContador(&lista, actual->cancion);
        }else{
            aux->reproducciones++;
        }
        actual=actual->sig;
    }

    ContadorCancion *mayor=lista;
    ContadorCancion *aux=lista;

    while(aux!=NULL){
        if(aux->reproducciones > mayor->reproducciones){
            mayor=aux;
        }
        aux=aux->sig;
    }
    Cancion *favorita=mayor->cancion;
    liberarContadores(lista); 
    return favorita;
}
