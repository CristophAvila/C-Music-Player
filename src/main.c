#include <stdio.h>

#include "../include/utils.h"
#include "../include/usuarios.h"
#include "../include/artistas.h"

int main(){
    Usuario *raiz=NULL;
    int opcion;
    int submenu;

    do{
        opcion=mostrarMenuPrincipal();
        switch(opcion){
            case 1: //Usuarios
                do{
                    submenu=mostrarMenuUsuarios();
                    switch(submenu){
                        case 1:{ //Registrar usuario
                            //despues tenemos que validar los datos
                            int valido=0;
                            char correo[100];
                            while(valido==0){
                                obtenerInfo("Ingrese el correo: ", correo, 100);
                                valido=validarCorreo(correo);
                            }
                            
                            char nombre[100];
                            obtenerInfo("Ingrese el nombre: ", nombre, 100);
                            char pais[50];
                            obtenerInfo("Ingrese el pais de origen: ", pais, 50);
                            char username[50];
                            obtenerInfo("Ingrese el username: ", username, 50);
                            char password[50];
                            obtenerInfo("Ingrese el password: ", password, 50);

                            if(buscarUsuario(raiz, correo)!=NULL){
                                printf("Err. Existe un usuario con ese correo\n");
                            }else{
                                Usuario *nuevo=crearUsuario(correo, nombre, pais, username, password);
                                if(nuevo!=NULL){
                                    raiz=insertarUsuario(raiz, nuevo);
                                }
                            }
                            break;
                        };
                        case 2:{ //Buscar usuario
                            int valido=0;
                            char correo[100];
                            printf("---------------- BUSCAR USUARIO ----------------\n");
                            while(valido==0){
                                obtenerInfo("Ingrese el correo: ", correo, 100);
                                valido=validarCorreo(correo);
                            }

                            Usuario *usuario=buscarUsuario(raiz, correo);

                            if(usuario!=NULL){
                                printf("Correo   : %s\n", usuario->correo);
                                printf("Nombre   : %s\n", usuario->nombre);
                                printf("Pais     : %s\n", usuario->pais);
                                printf("Username : %s\n", usuario->username);
                            }else{
                                printf("Usuario no encontrado\n");
                            }
                            break;
                        };
                        case 3:{ //Modificar usuario
                            int valido=0;
                            char correo[100];
                            printf("---------------- MODIFICAR USUARIO ----------------\n");
                            while(valido==0){
                                obtenerInfo("Ingrese el correo: ", correo, 100);
                                valido=validarCorreo(correo);
                            }

                            Usuario *usuario=buscarUsuario(raiz, correo);
                
                            if(usuario!=NULL){
                                int opcionModificar=mostrarOpcionesModificar();
                                modificarUsuario(usuario, opcionModificar);
                            }else{
                                printf("Usuario no encontrado\n");
                            }
                            break;
                        };
                        case 4:{ //Eliminar usuario
                            int valido=0;
                            char correo[100];
                            printf("---------------- ELIMINAR USUARIO ----------------\n");
                            while(valido==0){
                                obtenerInfo("Ingrese el correo: ", correo, 100);
                                valido=validarCorreo(correo);
                            }
                            
                            Usuario *usuario=buscarUsuario(raiz, correo);
                            if(usuario!=NULL){ //existe el usuario a eliminar
                                raiz=eliminarUsuario(raiz, correo);
                                printf("Usuario eliminado correctamente\n");
                            }else{
                                printf("Usuario no encontrado\n");
                            }
                            break;
                        };
                        case 5:{ //Mostrar usuarios
                            printf("---------------- MOSTRAR USUARIOS ----------------\n");
                            mostrarUsuarios(raiz);
                            break;
                        };
                        case 6:{ //Regresar al menu principal
                            break;
                        };
                        default:{
                            printf("Opcion invalida\n");
                            break;
                        };
                    }
                }while(submenu!=6);
                break;

            case 2: //Artistas
                do{
                    submenu=mostrarMenuArtistas();
                    switch(submenu){
                        case 1:{ //Agregar artista
                            printf("Submenu= %d\n", submenu);
                            break;
                        };
                        case 2:{ //Buscar artista
                            printf("Submenu= %d\n", submenu);
                            break;
                        };
                        case 3:{ //Mostrar artista
                            printf("Submenu= %d\n", submenu);
                            break;
                        };
                        case 4:{ //Gestionar disco
                            printf("Submenu= %d\n", submenu);
                            break;
                        };
                        case 5:{ //Regresar al menu principal
                            break;
                        };
                        default:{
                            printf("Opcion invalida\n");
                            break;
                        };
                    }
                }while(submenu!=5);
                break;

            case 3: //Playlist
                do{
                    submenu=mostrarMenuPlaylists();
                    switch(submenu){
                        case 1:{ //Crear playlist
                            printf("Submenu= %d\n", submenu);
                            break;
                        };
                        case 2:{ //Agregar cancion
                            printf("Submenu= %d\n", submenu);
                            break;
                        };
                        case 3:{ //Eliminar cancion
                            printf("Submenu= %d\n", submenu);
                            break;
                        };
                        case 4:{ //Mostrar playlist
                            printf("Submenu= %d\n", submenu);
                            break;
                        };
                        case 5:{ //Regresar al menu principal
                            break;
                        };
                        default:{
                            printf("Opcion invalida\n");
                            break;
                        };
                    }
                }while(submenu!=5);
                break;

            case 4: //Salir
                printf("\nGracias por usar Spotify.\n");
                break;

            default:
                printf("\nOpcion invalida\n");
        }

    }while(opcion!=4);
    liberarUsuarios(raiz);
    //liberarArtistas(raizArtistas);
    return 0;
}