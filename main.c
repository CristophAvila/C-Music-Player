#include <stdio.h>

#include "../include/utils.h"

int main(){

    int opcion;
    int submenu;

    do{
        opcion=mostrarMenuPrincipal();
        
        switch(opcion){

            case 1:
                submenu=mostrarMenuUsuarios();
                printf("Submenu= %d\n", submenu);
                break;

            case 2:
                submenu=mostrarMenuArtistas();
                printf("Submenu= %d\n", submenu);
                break;

            case 3:
                submenu=mostrarMenuPlaylists();
                printf("Submenu= %d\n", submenu);
                break;

            case 4:
                printf("\nGracias por usar Spotify.\n");
                break;

            default:
                printf("\nOpcion invalida.\n");
        }

    }while(opcion!=4);

    return 0;
}