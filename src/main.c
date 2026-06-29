#include <stdio.h>
#include <string.h>

#include "../include/utils.h"
#include "../include/usuarios.h"
#include "../include/artistas.h"
#include "../include/reportes.h"
#include "../include/datos.h"
#include "../include/anuncios.h"

//(FALTA CODIGO) busca de esta forma para saber donde nos falta agregar
//falta agregar una funcion que de la cancion mas escuchada de un amigo y la recomiende (pude hacerse un campo en la estuctura de usuario)
//nuevamente chequear si la memoria se libera correctamente

int main(){
    Usuario *raizUsuario=NULL;
    Artista *raizArtista=NULL;
    ColaAnuncios cola;
    inicializarCola(&cola);
    cargarDatosInicialesAnuncios(&cola);

    cargarDatosInicialesArtistas(&raizArtista); //ingreso de datos iniciales de artistas 
    cargarDatosInicialesUsuarios(&raizUsuario, raizArtista); //ingreso de datos iniciales de usuarios

    int opcion; //opcion del menu
    int submenu; //opciones de los submenus

    //credenciales de administrador
    char adminUsername[18]; //username para administrador
    char adminPascode[12]; //un codigo para acceder al menu para administradores

    //Para no validar que este correo se usado por un usuario solamente cambiar para que el correo no sea algo normal
    strcpy(adminUsername, "ucuenca@admin.orp"); //por ahora este funciona
    strcpy(adminPascode, "Ucuenca2025");

    int admin; //variable para saber si es admin
    char usernameLogin[100]; //username 
    char passwordLogin[50]; //password

   int salir; //Variable de opcion para salir del programa
   do{
        printf("\nBIENBENIDO A SPOTIFY\n");
        printf(" 1. Log In\n");
        printf(" 2. Salir\n");
        while(scanf("%d", &salir)!=1){
            getchar();
        }
        getchar();
        switch(salir){
            case 1:{
                admin=validarAdmin(adminUsername, adminPascode, usernameLogin, passwordLogin);
                if(admin==1){ //si entra modo administrador
                    do{ 
                        opcion=mostrarMenuPrincipal();
                        switch(opcion){
                            case 1:{ //Usuarios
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

                                            if(buscarUsuario(raizUsuario, correo)!=NULL){
                                                printf("Err. Existe un usuario con ese correo\n");
                                            }else{
                                                Usuario *nuevo=crearUsuario(correo, nombre, pais, username, password);
                                                if(nuevo!=NULL){
                                                    raizUsuario=insertarUsuario(raizUsuario, nuevo);
                                                }
                                            }
                                            break;
                                        };
                                        case 2:{ //Buscar usuario
                                            if(raizUsuario==NULL){
                                                printf("No hay usuarios registrados\n");
                                                break;
                                            }
                                            int valido=0;
                                            char correo[100];
                                            printf("---------------- BUSCAR USUARIO ----------------\n");
                                            while(valido==0){
                                                obtenerInfo("Ingrese el correo: ", correo, 100);
                                                valido=validarCorreo(correo);
                                            }

                                            Usuario *usuario=buscarUsuario(raizUsuario, correo);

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
                                            if(raizUsuario==NULL){
                                                printf("No hay usuarios registrados\n");
                                                break;
                                            }
                                            int valido=0;
                                            char correo[100];
                                            char auxPassword[50];
                                            printf("---------------- MODIFICAR USUARIO ----------------\n");
                                            while(valido==0){
                                                obtenerInfo("Ingrese el correo: ", correo, 100);
                                                valido=validarCorreo(correo);
                                            }

                                            Usuario *usuario=buscarUsuario(raizUsuario, correo);
                                            if(usuario==NULL){
                                                printf("Usuario no encontrado\n");
                                                break;
                                            }

                                            //existe el usuario comprobar el password
                                            valido=0;
                                            int cont=0;
                                            while(valido==0 && cont<4){
                                                obtenerInfo("Ingrese el password: ", auxPassword, 50);
                                                if(strcmp(usuario->password, auxPassword)!=0){
                                                    printf("Se ingreso el password incorrectamente\n");
                                                    cont++;
                                                }else{
                                                    valido=1;
                                                }
                                                if(cont==4){
                                                    printf("Se ha ingresado el password incorrectmente varias veces\n");
                                                    break;
                                                }
                                            }
                                            
                                            if(valido==1){//existe el usuario y el password fue ingresado correctamente
                                                int opcionModificar=mostrarOpcionesModificar();
                                                modificarUsuario(usuario, opcionModificar);
                                            }
                                            break;
                                        };
                                        case 4:{ //Eliminar usuario
                                            if(raizUsuario==NULL){
                                                printf("No hay usuarios registrados\n");
                                                break;
                                            }
                                            int valido=0;
                                            char correo[100];
                                            char auxPassword[50];
                                            printf("---------------- ELIMINAR USUARIO ----------------\n");
                                            while(valido==0){
                                                obtenerInfo("Ingrese el correo: ", correo, 100);
                                                valido=validarCorreo(correo);
                                            }
                                            Usuario *usuario=buscarUsuario(raizUsuario, correo);
                                            if(usuario==NULL){
                                                printf("Usuario no encontrado\n");
                                                break;
                                            }

                                            //existe el usuario comprobar el password
                                            valido=0;
                                            int cont=0;
                                            while(valido==0 && cont<4){
                                                obtenerInfo("Ingrese el password: ", auxPassword, 50);
                                                if(strcmp(usuario->password, auxPassword)!=0){
                                                    printf("Se ingreso el password incorrectamente\n");
                                                    cont++;
                                                }else{
                                                    valido=1;
                                                }
                                                if(cont==4){
                                                    printf("Se ha ingresado el password incorrectmente varias veces\n");
                                                    break;
                                                }
                                            }
                                            
                                            if(valido==1){//existe el usuario a eliminar y el password fue ingresado correctamente
                                                raizUsuario=eliminarUsuario(raizUsuario, correo);
                                                printf("Usuario eliminado correctamente\n");
                                            }
                                            break;
                                        };
                                        case 5:{ //Mostrar usuarios
                                            if(raizUsuario==NULL){
                                                printf("No hay usuarios registrados\n");
                                                break;
                                            }
                                            printf("---------------- MOSTRAR USUARIOS ----------------\n");
                                            mostrarUsuarios(raizUsuario);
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
                            };
                            case 2:{ //Artistas
                                do{
                                    submenu=mostrarMenuArtistas();
                                    switch(submenu){
                                        case 1:{ //Agregar artista
                                            char nombre[100];
                                            obtenerInfo("Ingrese el nombre del artista: ", nombre, 100);
                                            if(buscarArtista(raizArtista, nombre)!=NULL){
                                                printf("El artista ya existe\n");
                                            }else{
                                                raizArtista=insertarArtista(raizArtista, nombre);
                                                printf("Artista ingresado\n");
                                            }
                                            break;
                                        };
                                        case 2:{ //Buscar artista
                                            if(raizArtista==NULL){
                                                printf("No hay artistas registrados\n");
                                                break;
                                            }
                                            char nombre[100];
                                            obtenerInfo("Ingrese el nombre del artista que desea buscar: ", nombre, 100);
                                            Artista *temp=buscarArtista(raizArtista, nombre);
                                            if(temp!=NULL){
                                                printf("Artista encontrado: %s\n", temp->nombre);
                                            }else{
                                                printf("EL artista %s no esta registrado\n", nombre);
                                            }
                                            break;
                                        };
                                        case 3:{ //Mostrar artista
                                            if(raizArtista==NULL){
                                                printf("No hay artistas registrados\n");
                                                break;
                                            }
                                            mostrarArtistas(raizArtista);
                                            break;
                                        };
                                        case 4:{ //Gestionar disco
                                            if(raizArtista==NULL){
                                                printf("No hay artistas registrados\n");
                                                break;
                                            }
                                            int gestion;
                                            do{
                                                gestion=mostrarMenuGestionarDisco();
                                                switch(gestion){
                                                    case 1:{ //Agregar disco
                                                        char nombreArtista[100];
                                                        obtenerInfo("Ingrese el nombre del artista: ", nombreArtista, 100);
                                                        Artista *artista=buscarArtista(raizArtista, nombreArtista);
                                                        if(artista==NULL){
                                                            printf("EL artista %s no esta registrado\n", nombreArtista);
                                                        }else{
                                                            char nombreDisco[100];
                                                            char fecha[20];
                                                            obtenerInfo("Ingrese el nombre del disco o album: ", nombreDisco, 100);
                                                            int valido=0;
                                                            while(valido==0){
                                                                obtenerInfo("Ingrese la fecha(dd/mm/aaaa): ", fecha, 20);
                                                                valido=validarFecha(fecha);
                                                            }
                                                            if(buscarDisco(artista, nombreDisco)!=NULL){
                                                                printf("El disco ya existe\n");
                                                            }else{
                                                                Disco *nuevo=crearDisco(nombreDisco, fecha);
                                                                agregarDiscoArtista(artista, nuevo);
                                                            }        
                                                        }
                                                        break;
                                                    }
                                                    case 2:{ //Agregar cancion
                                                        char nombreArtista[100];
                                                        obtenerInfo("Ingrese el nombre del artista: ", nombreArtista, 100);
                                                        Artista *artista=buscarArtista(raizArtista, nombreArtista);
                                                        if(artista==NULL){
                                                            printf("EL artista no encontrado\n");
                                                            break;
                                                        }
                                                        char nombreDisco[100];
                                                        obtenerInfo("Ingrese el nombre del disco: ", nombreDisco, 100);
                                                        Disco *disco=buscarDisco(artista, nombreDisco);
                                                        if(disco==NULL){
                                                            printf("EL disco o album no encontrado\n");
                                                            break;
                                                        }else{
                                                            char nombreCancion[100];
                                                            char origen[200];
                                                            int duracion;
                                                            obtenerInfo("Igrese el nombre de la cancion: ", nombreCancion, 100);
                                                            do{
                                                                printf("Duracion en segundos: ");
                                                                while(scanf("%d", &duracion)!=1){
                                                                    while(getchar()!='\n');
                                                                    printf("Ingrese un numero valido: ");
                                                                }
                                                                getchar();
                                                                if(duracion<=0){
                                                                    printf("Err. Duracion no puede ser negativa\n");
                                                                }
                                                            }while(duracion<=0);
                                                            obtenerInfo("Origen (MP3 o URL): ", origen, 200);
                                                            if(buscarCancion(disco, nombreCancion)!=NULL){
                                                                printf("La cancion ya existe\n");
                                                            }else{
                                                                Cancion *nueva=crearCancion(nombreCancion, duracion, origen, artista);
                                                                agregarCancion(artista, disco, nueva);
                                                                printf("Cancion agregada correctamente\n");
                                                            }
                                                        }
                                                        break;
                                                    }
                                                    case 3:{ //Regresar
                                                        break;
                                                    }
                                                    default:{
                                                        printf("Opcion invalida\n");
                                                        break;
                                                    }
                                                }
                                            }while(gestion!=3);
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
                            }
                            case 3:{ //Playlist
                                do{
                                    submenu=mostrarMenuPlaylists();
                                    switch(submenu){
                                        case 1:{ //Crear playlist
                                            int valido=0;
                                            char correo[100];
                                            while(valido==0){
                                                obtenerInfo("Correo de usuario: ", correo, 100);
                                                valido=validarCorreo(correo);
                                            }
                                            Usuario *usuario=buscarUsuario(raizUsuario, correo);
                                            if(usuario==NULL){
                                                printf("Usuario no encontrado\n");
                                                break;
                                            }

                                            char nombre[100];
                                            obtenerInfo("Ingrese el nombre de la playlist: ", nombre, 100);
                                            if(buscarPlaylist(usuario->playlists, nombre)!=NULL){
                                                printf("La playlist ya existe\n");
                                            }else{
                                                Playlist *nueva=crearPlaylist(nombre);
                                                nueva->sig=usuario->playlists;
                                                usuario->playlists=nueva;
                                                printf("Playlist creada correctamente\n");
                                            }
                                            break;
                                        };
                                        case 2:{ //Agregar cancion
                                            int valido=0;
                                            char correo[100];
                                            while(valido==0){
                                                obtenerInfo("Correo de usuario: ", correo, 100);
                                                valido=validarCorreo(correo);
                                            }
                                            Usuario *usuario=buscarUsuario(raizUsuario, correo);
                                            if(usuario==NULL){
                                                printf("Usuario no encontrado\n");
                                                break;
                                            }
                                            char nombrePlaylist[100];
                                            obtenerInfo("Playlist: ", nombrePlaylist, 100);
                                            Playlist *playlist=buscarPlaylist(usuario->playlists, nombrePlaylist);
                                            if(playlist==NULL){
                                                printf("Playlist no encontrada\n");
                                                break;
                                            }
                                            char nombreArtista[100];
                                            obtenerInfo("Nombre del artista: ", nombreArtista, 100);
                                            Artista *artista=buscarArtista(raizArtista, nombreArtista);
                                            if(artista==NULL){
                                                printf("Artista no encontrado\n");
                                                break;
                                            }
                                            char nombreDisco[100];
                                            obtenerInfo("Nombre del disco: ", nombreDisco, 100);
                                            Disco *disco=buscarDisco(artista, nombreDisco);
                                            if(disco==NULL){
                                                printf("Disco no encontrado\n");
                                                break;
                                            }
                                            char nombreCancion[100];
                                            obtenerInfo("Nombre de la cancion: ", nombreCancion, 100);
                                            Cancion *cancion=buscarCancion(disco, nombreCancion);
                                            if(cancion==NULL){
                                                printf("Cancion no encontrada\n");
                                                break;
                                            }
                                            if(existeCancionPlaylist(playlist, cancion)){
                                                printf("La cancion ya existe en la playlist\n");
                                            }else{
                                                agregarCancionPlaylist(playlist, cancion);
                                                printf("Cancion agregada\n");
                                            }
                                            break;
                                        };
                                        case 3:{ //Eliminar cancion
                                            int valido=0;
                                            char correo[100];
                                            while(valido==0){
                                                obtenerInfo("Correo de usuario: ", correo, 100);
                                                valido=validarCorreo(correo);
                                            }
                                            Usuario *usuario=buscarUsuario(raizUsuario, correo);
                                            if(usuario==NULL){
                                                printf("Usuario no encontrado\n");
                                                break;
                                            }
                                            char nombrePlaylist[100];
                                            obtenerInfo("Playlist: ", nombrePlaylist, 100);
                                            Playlist *playlist=buscarPlaylist(usuario->playlists, nombrePlaylist);
                                            if(playlist==NULL){
                                                printf("Playlist no encontrada\n");
                                                break;
                                            }
                                            char nombreCancion[100];
                                            obtenerInfo("Ingrese el nombre de la cancion: ", nombreCancion, 100);
                                            eliminarCancionPlaylist(playlist, nombreCancion);
                                            break;
                                        };
                                        case 4:{ //Mostrar playlist
                                            int valido=0;
                                            char correo[100];
                                            while(valido==0){
                                                obtenerInfo("Correo de usuario: ", correo, 100);
                                                valido=validarCorreo(correo);
                                            }
                                            Usuario *usuario=buscarUsuario(raizUsuario, correo);
                                            if(usuario==NULL){
                                                printf("Usuario no encontrado\n");
                                                break;
                                            }
                                            char nombrePlaylist[100];
                                            obtenerInfo("Playlist: ", nombrePlaylist, 100);
                                            Playlist *playlist=buscarPlaylist(usuario->playlists, nombrePlaylist);
                                            if(playlist==NULL){
                                                printf("Playlist no encontrada\n");
                                                break;
                                            }else{
                                                mostrarPlaylist(playlist);
                                            }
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
                            };
                            case 4:{ //Reproducir
                                if(raizUsuario==NULL){
                                    printf("No hay usuarios registrados\n");
                                    break;
                                }

                                int valido=0;
                                char correo[100];
                                while(valido==0){
                                    obtenerInfo("Correo de usuario: ", correo, 100);
                                    valido=validarCorreo(correo);
                                }
                                Usuario *usuario=buscarUsuario(raizUsuario, correo);
                                if(usuario==NULL){
                                    printf("Usuario no encontrado\n");
                                    break;
                                }

                                if(usuario->playlists==NULL){
                                    printf("No tiene una playlist para reproducir\n");
                                    break;
                                }
                                char nombrePlaylist[100];
                                obtenerInfo("Playlist: ", nombrePlaylist, 100);

                                Playlist *playlist=buscarPlaylist(usuario->playlists, nombrePlaylist);
                                if(playlist==NULL){
                                    printf("Playlist no encontrada\n");
                                    break;
                                }

                                reproducirPlaylist(usuario, playlist, &cola);

                                break;
                            };
                            case 5:{ //Salir
                                printf("\nLoggin out.\n");
                                break;
                            };
                            default:{
                                printf("\nOpcion invalida\n");
                                break;
                            };
                        }

                    }while(opcion!=5);
                }
                if(admin==0){ //si entra como usuario
                    Usuario *usuario=buscarUsuario(raizUsuario, usernameLogin); //obtengo el usuario que hizo loggin
                    if(usuario!=NULL){
                        //existe el usuario comprobar el password
                        int valido=0;
                        int cont=0;
                        while(valido==0 && cont<4){
                            obtenerInfo("Ingrese el password: ", passwordLogin, 50);
                            if(strcmp(usuario->password, passwordLogin)!=0){
                                printf("Se ingreso el password incorrectamente\n");
                                cont++;
                            }else{
                                valido=1;
                            }
                            if(cont==4){
                                printf("Se ha ingresado el password incorrectmente varias veces\n");
                                break;
                            }
                        }
                        
                        if(valido==1){//existe el usuario y el password fue ingresado correctamente
                            //cuando entra el usuario y no es premium preguntar si desea comprar
                            verificarPremium(usuario);
                            if(!usuario->premium){
                                printf("\nDesea comprar el plan Premium\n");
                                printf(" 1. SI\n");
                                printf(" 2. NO\n");
                                int plan;
                                printf("\nSeleccione una opcion: ");
                                while(scanf("%d", &plan)!=1){
                                    getchar();
                                }
                                getchar();
                                if(plan==1){
                                    comprarPremium(usuario);
                                }
                            }
                            do{ //codigo para cuando es un usuario
                                submenu=mostrarMenuPrincipalUsuario();
                                switch(submenu){
                                    case 1:{ // Modificar Perfil
                                        printf("---------------- MODIFICAR PERFIL ----------------\n");
                                        printf("Nombre   : %s\n", usuario->nombre);
                                        printf("Pais     : %s\n", usuario->pais);
                                        printf("Username : %s\n", usuario->username);
                                        printf("Password : ************\n\n");

                                        if(!usuario->premium){
                                            printf("usuario NO PREMIUM\n\n");
                                        }else{
                                            printf("Usuario premium\n");
                                        }

                                        int opcionModificar=mostrarOpcionesModificar();
                                        modificarUsuario(usuario, opcionModificar);
                                        break;
                                    }
                                    case 2:{ // Eliminar Perfil
                                        int valido=0;
                                        char auxPassword[50];
                                        printf("---------------- ELIMINAR PERFIL ----------------\n");

                                        //comprobar el password
                                        int cont=0;
                                        while(valido==0 && cont<4){
                                            obtenerInfo("Ingrese el password: ", auxPassword, 50);
                                            if(strcmp(usuario->password, auxPassword)!=0){
                                                printf("Se ingreso el password incorrectamente\n");
                                                cont++;
                                            }else{
                                                valido=1;
                                            }
                                            if(cont==4){
                                                printf("Se ha ingresado el password incorrectmente varias veces\n");
                                                break;
                                            }
                                        }
                                        
                                        if(valido==1){//el password fue ingresado correctamente
                                            raizUsuario=eliminarUsuario(raizUsuario, usernameLogin);
                                            printf("Usuario eliminado correctamente\n");
                                            submenu=7; //si eliminas el perfil sales
                                        }
                                        break;
                                    }
                                    case 3:{ // Buscar Usuario
                                        int valido=0;
                                        char correo[100];
                                        if(usuario->amigos!=NULL){
                                            printf("\n-------------------- MIS AMIGOS --------------------\n");
                                            Amigo *actual=usuario->amigos;
                                            int cont=1;
                                            while(actual!=NULL){
                                                Cancion *favorita = cancionFavorita(actual->usuario);
                                                printf("%d.\n", cont);
                                                printf("   Nombre   : %s\n", actual->usuario->nombre);
                                                printf("   Username : %s\n", actual->usuario->username);
                                                printf("   Correo   : %s\n\n", actual->usuario->correo);
                                                if(favorita!=NULL){
                                                    printf("\nCancion recomendada: %s\n\n", favorita->nombre);
                                                }else{
                                                    printf("No hay recomendaciones\n\n");
                                                }
                                                actual=actual->sig;
                                                cont++;
                                            }
                                        }
                                        printf("---------------- BUSCAR USUARIO ----------------\n");
                                        while(valido==0){
                                            obtenerInfo("Ingrese el correo: ", correo, 100);
                                            valido=validarCorreo(correo);
                                        }

                                        Usuario *amigo=buscarUsuario(raizUsuario, correo);

                                        if(amigo!=NULL){
                                            printf("Correo   : %s\n", amigo->correo);
                                            printf("Nombre   : %s\n", amigo->nombre);
                                            printf("Pais     : %s\n", amigo->pais);
                                            printf("Username : %s\n", amigo->username);
                                            char decisionAmistad[10];
                                            int bandera=0; //bandera para salir de do while
                                            do{
                                                printf("\nDesea agregar como amigos\n");
                                                obtenerInfo("'S' o 's' para Si y 'N' o 'n' para No: ", decisionAmistad, 10);
                                                convertirMinusculas(decisionAmistad);

                                                if(strlen(decisionAmistad)==1 && (decisionAmistad[0]=='s' || decisionAmistad[0]=='n')){
                                                    if(decisionAmistad[0]=='s'){
                                                        agregarAmigo(usuario, amigo);
                                                    }
                                                    bandera=1;
                                                }
                                            }while(bandera!=1);
                                        }else{
                                            printf("Usuario no encontrado\n");
                                        }
                                        break;
                                    }
                                    case 4:{ // Playlist
                                        int playlistMenu;
                                        do{
                                            playlistMenu=mostrarMenuPlaylists();
                                            switch(playlistMenu){
                                                case 1:{ //Crear playlist
                                                    char nombre[100];
                                                    obtenerInfo("Ingrese el nombre de la playlist: ", nombre, 100);
                                                    if(buscarPlaylist(usuario->playlists, nombre)!=NULL){
                                                        printf("La playlist ya existe\n");
                                                    }else{
                                                        Playlist *nueva=crearPlaylist(nombre);
                                                        nueva->sig=usuario->playlists;
                                                        usuario->playlists=nueva;
                                                        printf("Playlist creada correctamente\n");
                                                    }
                                                    break;
                                                };
                                                case 2:{ //Agregar cancion
                                                    if(usuario->playlists==NULL){
                                                        printf("No tienes una playlist para reproducir\n");
                                                        break;
                                                    }
                                                    char nombrePlaylist[100];
                                                    obtenerInfo("Playlist: ", nombrePlaylist, 100);
                                                    Playlist *playlist=buscarPlaylist(usuario->playlists, nombrePlaylist);
                                                    if(playlist==NULL){
                                                        printf("Playlist no encontrada\n");
                                                        break;
                                                    }
                                                    char nombreArtista[100];
                                                    obtenerInfo("Nombre del artista: ", nombreArtista, 100);
                                                    Artista *artista=buscarArtista(raizArtista, nombreArtista);
                                                    if(artista==NULL){
                                                        printf("Artista no encontrado\n");
                                                        break;
                                                    }
                                                    char nombreDisco[100];
                                                    obtenerInfo("Nombre del disco: ", nombreDisco, 100);
                                                    Disco *disco=buscarDisco(artista, nombreDisco);
                                                    if(disco==NULL){
                                                        printf("Disco no encontrado\n");
                                                        break;
                                                    }
                                                    char nombreCancion[100];
                                                    obtenerInfo("Nombre de la cancion: ", nombreCancion, 100);
                                                    Cancion *cancion=buscarCancion(disco, nombreCancion);
                                                    if(cancion==NULL){
                                                        printf("Cancion no encontrada\n");
                                                        break;
                                                    }
                                                    if(existeCancionPlaylist(playlist, cancion)){
                                                        printf("La cancion ya existe en la playlist\n");
                                                    }else{
                                                        agregarCancionPlaylist(playlist, cancion);
                                                        printf("Cancion agregada\n");
                                                    }
                                                    break;
                                                };
                                                case 3:{ //Eliminar cancion
                                                    if(usuario->playlists==NULL){
                                                        printf("No tienes una playlist para reproducir\n");
                                                        break;
                                                    }
                                                    char nombrePlaylist[100];
                                                    obtenerInfo("Playlist: ", nombrePlaylist, 100);
                                                    Playlist *playlist=buscarPlaylist(usuario->playlists, nombrePlaylist);
                                                    if(playlist==NULL){
                                                        printf("Playlist no encontrada\n");
                                                        break;
                                                    }
                                                    char nombreCancion[100];
                                                    obtenerInfo("Ingrese el nombre de la cancion: ", nombreCancion, 100);
                                                    eliminarCancionPlaylist(playlist, nombreCancion);
                                                    break;
                                                };
                                                case 4:{ //Mostrar playlist
                                                    if(usuario->playlists==NULL){
                                                        printf("No tienes una playlist para reproducir\n");
                                                        break;
                                                    }
                                                    if(usuario->playlists!=NULL){
                                                        printf("\n-------------------- MIS PLAYLIST --------------------\n");
                                                        Playlist *actual=usuario->playlists;
                                                        int cont=1;
                                                        while(actual!=NULL){
                                                            printf("%d.\n", cont);
                                                            printf("   Nombre   : %s\n", actual->nombre);
                                                        
                                                            actual=actual->sig;
                                                            cont++;
                                                        }
                                                    }
                                                    printf("-----------------------------------------------------\n");
                                                    char nombrePlaylist[100];
                                                    obtenerInfo("Nombre de Playlist: ", nombrePlaylist, 100);
                                                    Playlist *playlist=buscarPlaylist(usuario->playlists, nombrePlaylist);
                                                    if(playlist==NULL){
                                                        printf("Playlist no existe\n");
                                                        break;
                                                    }else{
                                                        mostrarPlaylist(playlist);
                                                    }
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
                                        }while(playlistMenu!=5);
                                        break;
                                    }
                                    case 5:{ // Reproducir
                                        if(usuario->playlists==NULL){
                                            printf("No tienes una playlist para reproducir\n");
                                            break;
                                        }
                                        if(usuario->playlists!=NULL){
                                            printf("\n-------------------- MIS PLAYLIST --------------------\n");
                                            Playlist *actual=usuario->playlists;
                                            int cont=1;
                                            while(actual!=NULL){
                                                printf("%d.\n", cont);
                                                printf("   Nombre   : %s\n", actual->nombre);
                                            
                                                actual=actual->sig;
                                                cont++;
                                            }
                                        }
                                        printf("-----------------------------------------------------\n");
                                        char nombrePlaylist[100];
                                        obtenerInfo("Nombre de Playlist: ", nombrePlaylist, 100);

                                        Playlist *playlist=buscarPlaylist(usuario->playlists, nombrePlaylist);
                                        if(playlist==NULL){
                                            printf("Playlist no existe\n");
                                            break;
                                        }

                                        reproducirPlaylist(usuario, playlist, &cola);
                                        break;
                                    }
                                    case 6:{ // Reportes
                                        int menuReportes;
                                        do{
                                            menuReportes=mostrarMenuReportes();
                                            switch(menuReportes){
                                                case 1:{ //Top 5 canciones
                                                    generarTop5Canciones(raizArtista);
                                                    break;
                                                }
                                                case 2:{ //Artistas favoritos
                                                    generarArtistasFavoritos(usuario);
                                                    break;
                                                }
                                                case 3:{ //Tiempo total reproducido
                                                    generarTiempoTotal(usuario);
                                                    break;
                                                }
                                                case 4:{ //Reporte de anuncios
                                                    generarReporteAnuncios(usuario);
                                                    break;
                                                }
                                                case 5:{ //Historial
                                                    if(usuario->historial!=NULL){
                                                        printf("\n-------------------- HISTORIAL --------------------\n");
                                                        peekHistorial(usuario->historial);
                                                    }else{
                                                        printf("No se registrado un historial\n");
                                                    }
                                                    break;
                                                }
                                                case 6:{ //Regresar
                                                    generarTop5Cancionestxt(raizArtista);
                                                    generarArtistasFavoritostxt(usuario);
                                                    generarTiempoTotaltxt(usuario);
                                                    generarReporteAnunciostxt(usuario);
                                                    break;
                                                }
                                                default:{
                                                    break;
                                                }
                                            }
                                        }while(menuReportes!=6);
                                        printf("Reportes\n");
                                        break;
                                    }
                                    case 7:{ // Log Out
                                        break;
                                    }
                                    default:{
                                        printf("Opcion invalida\n");
                                        break;
                                    }
                                }
                            }while(submenu!=7);
                        }
                    }else{
                        printf("No existe un usuario con ese correo\n");
                        int decision=0;
                        while(decision!=1 && decision!=2){
                            printf("Desea registrarse\n");
                            printf(" 1. SI\n");
                            printf(" 2. NO\n");
                            while(scanf("%d", &decision)!=1){
                                getchar();
                            }
                            getchar();
                            if(decision!=1 && decision!=2){
                                printf("Ingrese una opcion correcta\n");
                            }
                        }
                        if(decision==1){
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

                            if(buscarUsuario(raizUsuario, correo)!=NULL){
                                printf("Err. Existe un usuario con ese correo\n");
                            }else{
                                Usuario *nuevo=crearUsuario(correo, nombre, pais, username, password);
                                if(nuevo!=NULL){
                                    raizUsuario=insertarUsuario(raizUsuario, nuevo);
                                }
                            }
                            printf("Usuario registrado\n");
                        }
                
                    }
                }
                break;
            }
            case 2:{
                printf("\nGracias por usar Spotify.\n");
                break;
            }
            default:{
                printf("\nOpcion invalida\n");
                break;
            }
        }
   }while(salir!=2);
    
    liberarUsuarios(raizUsuario);
    liberarArtistas(raizArtista);
    liberarAnuncios(&cola);
    printf("Memoria liberada correctamente\n");
    return 0;
}