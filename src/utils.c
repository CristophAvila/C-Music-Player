#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "../include/utils.h"
#include "../include/usuarios.h"

//Limpia la pantalla.
void limpiarPantalla(){
    #ifdef _WIN32
        system("cls"); //si es windows
    #else
        system("clear"); //si es macOs
    #endif
}

//Muestra la informacion del usuario conectado
void mostrarUsuarioConectado(Usuario *usuario){
    if(usuario==NULL){
        return;
    }
    printf("\n===============================================================\n\n");
    printf(" Usuario : %s\n", usuario->username);


    if(usuario->premium){
        printf(" Plan    : Premium\n");
    }else{
        printf(" Plan    : Free\n");
    }
}

//Imprime un titulo centrado
void imprimirTitulo(char titulo[]){
    printf("\n===============================================================\n");
    printf("%35s\n", titulo);
    printf("===============================================================\n");
}

//Muestra el menu principal.
int mostrarMenuPrincipal(){
    imprimirTitulo("SPOTIFY ADMINISTRADOR");

    printf(" 1. Usuarios\n");
    printf(" 2. Artistas\n");
    printf(" 3. Playlists\n");
    printf(" 4. Reproducir\n");
    printf(" 5. Log Out\n");

    printf("\nSeleccione una opcion: ");
    int i;
    while(scanf("%d", &i)!=1){
        getchar();
    }
    getchar();
    return i;
}

// Muestra el menu de usuarios.
int mostrarMenuUsuarios(){
    imprimirTitulo("MENU USUARIOS");

    printf(" 1. Registrar usuario\n");
    printf(" 2. Buscar usuario\n");
    printf(" 3. Modificar usuario\n");
    printf(" 4. Eliminar usuario\n");
    printf(" 5. Mostrar usuarios\n");

    printf(" 6. Regresar\n");

    printf("\nSeleccione una opcion: ");
    int i;
    while(scanf("%d", &i)!=1){
        getchar();
    }
    getchar();
    return i;
}

//Muestra el menu de artistas.
int mostrarMenuArtistas(){
    imprimirTitulo("MENU ARTISTAS");

    printf(" 1. Agregar artista\n");
    printf(" 2. Buscar artista\n");
    printf(" 3. Mostrar artistas\n");
    printf(" 4. Gestionar discos\n");

    printf(" 5. Regresar\n");

    printf("\nSeleccione una opcion: ");
    int i;
    while(scanf("%d", &i)!=1){
        getchar();
    }
    getchar();
    return i;
}

//Muestra el menu de gestionar disco
int mostrarMenuGestionarDisco(){
    imprimirTitulo("GESTIONAR DISCO");

    printf(" 1. Agregar disco\n");
    printf(" 2. Agregar cancion\n");

    printf(" 3. Regresar\n");

    printf("\nSeleccione una opcion: ");
    int i;
    while(scanf("%d", &i)!=1){
        getchar();
    }
    getchar();
    return i;
}

//Muestra el menu de playlists.
int mostrarMenuPlaylists(){
    imprimirTitulo("PLAYLIST");

    printf(" 1. Crear playlist\n");
    printf(" 2. Agregar cancion\n");
    printf(" 3. Eliminar cancion\n");
    printf(" 4. Mostrar playlist\n");

    printf(" 5. Regresar\n");

    printf("\nSeleccione una opcion: ");
    int i;
    while(scanf("%d", &i)!=1){
        getchar();
    }
    getchar();
    return i;
}

//Muestra que dato quiere modificar
int mostrarOpcionesModificar(){
    imprimirTitulo("DATOS A MODIFICAR");

    printf(" 1. Nombre\n");
    printf(" 2. Pais\n");
    printf(" 3. Username\n");
    printf(" 4. Password\n");

    printf(" 5. Regresar\n");

    printf("\nSeleccione una opcion: ");
    int i;
    while(scanf("%d", &i)!=1){
        getchar();
    }
    getchar();
    return i;
}

//Verifica si una fecha tiene un formato valido dd/mm/aaaa.
int validarFecha(char fecha[]){
    if(strlen(fecha)!=10){
        printf("Err. La fecha no tiene el tamano correcto dd/mm/aaaa\n");
        return 0;
    }
    if(fecha[2]!='/' || fecha[5]!='/'){
        printf("Err. La decha no tiene el formato correcto dd/mm/aaaa\n");
        return 0;
    }
    int i;
    for(i=0;i<10;i++){
        if(i==2 || i==5){
            continue;
        }
        if(!isdigit(fecha[i])){
            printf("Err. La fecha debe estar en digitos\n");
            return 0;
        }
    }
    return 1;
}

//Verifica si un correo electronico posee un formato basico valido.
int validarCorreo(char correo[]){
    char *arroba = strchr(correo, '@');
    char *punto = strrchr(correo, '.');

    if(arroba == NULL){
        printf("Err. Correo no valido\n");
        return 0;
    }
    if(punto == NULL){
        printf("Err. Correo no valido\n");
        return 0;
    }
    if(arroba > punto){
        printf("Err. Correo no valido\n");
        return 0;
    }
    return 1;
}

//Convierte una cadena a mayusculas.
void convertirMayusculas(char cadena[]){
    int i;
    for(i=0;cadena[i]!='\0';i++){
        cadena[i] = toupper(cadena[i]);
    }
}

//Convierte una cadena a minusculas.
void convertirMinusculas(char cadena[]){
    int i;
    for(i=0;cadena[i]!='\0';i++){
        cadena[i] = tolower(cadena[i]);
    }
}

//Compara dos cadenas
int comparacionCadenas(char cadena[], char aux[]){
   char auxCadena[100];
   char auxAux[100];

   strcpy(auxCadena, cadena);
   strcpy(auxAux, aux);
   convertirMinusculas(auxCadena);
   convertirMinusculas(auxAux);
   return strcmp(auxCadena, auxAux);

}

//obtener informacion del usuario
void obtenerInfo(char mensaje[], char info[], int tamano){
    int valido=0;
    while(valido==0){
        printf("%s", mensaje);
        fgets(info, tamano, stdin);
        info[strcspn(info, "\n")]='\0';
        if(strlen(info)==0){
            printf("Err. No se ha ingresado datos\n");
        }else{
            valido=1;
        }
    }
    
}

//Valida si es administrador
int validarAdmin(char adminUsername[], char adminPascode[], char username[100], char password[50]){
    printf("                      _              _      \n");
    printf("                     | |   ___  __ _(_)_ _  \n");
    printf("  ================== | |__/ _ \\/ _` | | ' \\ ==================   \n");
    printf("                     |____\\___/\\__, |_|_||_|\n");
    printf("                               |___/         \n");
    printf("===============================================================\n");
    obtenerInfo("\nCorreo Electronico: ", username, 100);

    int validarAdmin=0;
    if(strcmp(adminUsername, username)==0){
        obtenerInfo("Password: ", password, 50);
        if(strcmp(adminPascode, password)==0){
            validarAdmin=1;
        }
    }
    return validarAdmin;
}


//Muestra el menu principal para el usuario.
int mostrarMenuPrincipalUsuario(){
    imprimirTitulo("SPOTIFY");
    
    printf(" 1. Modificar Perfil\n"); //modifico perfil
    printf(" 2. Eliminar Perfil\n"); //eliminar cuenta
    printf(" 3. Buscar Usuario\n"); //para agreagar como amigo
    printf(" 4. Playlist\n"); 
    printf(" 5. Reproducir\n");
    printf(" 6. Reportes\n");
    printf(" 7. Log Out\n");

    printf("\nSeleccione una opcion: ");
    int i;
    while(scanf("%d", &i)!=1){
        getchar();
    }
    getchar();
    return i;
}

//Muestra el menu de reportes
int mostrarMenuReportes(){
    imprimirTitulo("REPORTES");
    
    printf(" 1. Top 5 canciones\n");
    printf(" 2. Artistas favoritos\n");
    printf(" 3. Tiempo total reproducido\n");
    printf(" 4. Reporte de anuncios\n"); 
    printf(" 5. Historial\n");
    printf(" 6. Regresar\n");

    printf("\nSeleccione una opcion: ");
    int i;
    while(scanf("%d", &i)!=1){
        getchar();
    }
    getchar();
    return i;
}

//Logo de spotify en ansii art
void logoSpotify(){
    printf("\n\n===============================================================\n");
    printf("  /$$$$$$                        /$$     /$$  /$$$$$$                \n");
    printf(" /$$__  $$                      | $$    |__/ /$$__  $$               \n");
    printf("| $$  \\__/  /$$$$$$   /$$$$$$  /$$$$$$   /$$| $$  \\__//$$   /$$      \n");
    printf("|  $$$$$$  /$$__  $$ /$$__  $$|_  $$_/  | $$| $$$$   | $$  | $$      \n");
    printf(" \\____  $$| $$  \\ $$| $$  \\ $$  | $$    | $$| $$_/   | $$  | $$      \n");
    printf(" /$$  \\ $$| $$  | $$| $$  | $$  | $$ /$$| $$| $$     | $$  | $$      \n");
    printf("|  $$$$$$/| $$$$$$$/|  $$$$$$/  |  $$$$/| $$| $$     |  $$$$$$$      \n");
    printf(" \\______/ | $$____/  \\______/    \\___/  |__/|__/      \\____  $$      \n");
    printf("          | $$                                        /$$  | $$      \n");
    printf("          | $$                                       |  $$$$$$/      \n");
    printf("          |__/                                        \\______/       \n");
    printf("===============================================================\n");
}
