#include <stdio.h>

#include "../include/datos.h"
#include "../include/anuncios.h"

//Carga datos iniciales para los artista
void cargarDatosInicialesArtistas(Artista **raiz){
    Artista *artista;
    Disco *disco;
    Cancion *cancion;

    //=====================  IMAGINE DRAGONS  =====================
    *raiz=insertarArtista(*raiz, "Imagine Dragons");
    artista=buscarArtista(*raiz, "Imagine Dragons");

    //se crea un disco y se agrega canciones a ese disco o album
    disco=crearDisco("Evolve", "2017");
    agregarDiscoArtista(artista, disco);
    cancion=crearCancion("Believer", 204, "believer.mp3", artista);
    agregarCancion(artista, disco, cancion);
    cancion=crearCancion("Thunder", 187, "thunder.mp3", artista);
    agregarCancion(artista, disco, cancion);
    cancion = crearCancion("Whatever It Takes", 201, "whatever.mp3", artista);
    agregarCancion(artista, disco, cancion);

    //se crea un disco y se agrega canciones a ese disco o album
    disco=crearDisco("Night Visions", "2012");
    agregarDiscoArtista(artista, disco);
    cancion=crearCancion("Radioactive", 186, "radioactive.mp3", artista);
    agregarCancion(artista, disco, cancion);
    cancion=crearCancion("Demons", 177, "demons.mp3", artista);
    agregarCancion(artista, disco, cancion);


    //=====================  COLDPLAY  =====================
    *raiz=insertarArtista(*raiz, "Coldplay");
    artista=buscarArtista(*raiz, "Coldplay");

    //se crea un disco y se agrega canciones a ese disco o album
    disco=crearDisco("Parachutes", "2000");
    agregarDiscoArtista(artista, disco);
    cancion=crearCancion("Yellow", 266, "yellow.mp3", artista);
    agregarCancion(artista, disco, cancion);
    cancion=crearCancion("Trouble", 272, "trouble.mp3", artista);
    agregarCancion(artista, disco, cancion);

    //se crea un disco y se agrega canciones a ese disco o album
    disco=crearDisco("A Head Full of Dreams", "2015");
    agregarDiscoArtista(artista, disco);
    cancion=crearCancion("Adventure of a Lifetime", 250, "adventure.mp3", artista);
    agregarCancion(artista, disco, cancion);
    cancion=crearCancion("Hymn for the Weekend", 258, "hymn.mp3", artista);
    agregarCancion(artista, disco, cancion);


    //=====================  ADELE  =====================
    *raiz=insertarArtista(*raiz, "Adele");
    artista=buscarArtista(*raiz, "Adele");

    //se crea un disco y se agrega canciones a ese disco o album
    disco=crearDisco("25", "2015");
    agregarDiscoArtista(artista, disco);
    cancion=crearCancion("Hello", 295, "hello.mp3", artista);
    agregarCancion(artista, disco, cancion);
    cancion=crearCancion("Send My Love", 223, "sendmylove.mp3", artista);
    agregarCancion(artista, disco, cancion);

    //se crea un disco y se agrega canciones a ese disco o album
    disco=crearDisco("30", "2021");
    agregarDiscoArtista(artista, disco);
    cancion=crearCancion("Easy On Me", 224, "easyonme.mp3", artista);
    agregarCancion(artista, disco, cancion);


    //=====================  ED SHEERAN  =====================
    *raiz=insertarArtista(*raiz, "Ed Sheeran");
    artista=buscarArtista(*raiz, "Ed Sheeran");

    //se crea un disco y se agrega canciones a ese disco o album
    disco=crearDisco("Divide", "2017");
    agregarDiscoArtista(artista, disco);
    cancion=crearCancion("Shape of You", 234, "shapeofyou.mp3", artista);
    agregarCancion(artista, disco, cancion);
    cancion=crearCancion("Perfect", 263, "perfect.mp3", artista);
    agregarCancion(artista, disco, cancion);
    cancion=crearCancion("Castle on the Hill", 261, "castle.mp3", artista);
    agregarCancion(artista, disco, cancion);


    //=====================  QUEEN  =====================
    *raiz = insertarArtista(*raiz, "Queen");
    artista = buscarArtista(*raiz, "Queen");

    //se crea un disco y se agrega canciones a ese disco o album
    disco=crearDisco("Greatest Hits", "1981");
    agregarDiscoArtista(artista, disco);
    cancion=crearCancion("Bohemian Rhapsody", 354, "bohemian.mp3", artista);
    agregarCancion(artista, disco, cancion);
    cancion=crearCancion("Don't Stop Me Now", 210, "dontstop.mp3", artista);
    agregarCancion(artista, disco, cancion);
    cancion=crearCancion("We Will Rock You", 122, "rockyou.mp3", artista);
    agregarCancion(artista, disco, cancion);
    cancion=crearCancion("We Are The Champions", 180, "champions.mp3", artista);
    agregarCancion(artista, disco, cancion);


    //=====================  BRUNO MARS  =====================
    *raiz=insertarArtista(*raiz, "Bruno Mars");
    artista = buscarArtista(*raiz, "Bruno Mars");

    //se crea un disco y se agrega canciones a ese disco o album
    disco=crearDisco("Doo-Wops & Hooligans", "2010");
    agregarDiscoArtista(artista, disco);
    cancion=crearCancion("Just The Way You Are", 220, "justthewayyouare.mp3", artista);
    agregarCancion(artista, disco, cancion);
    cancion=crearCancion("Grenade", 223, "grenade.mp3", artista);
    agregarCancion(artista, disco, cancion);
    cancion=crearCancion("The Lazy Song", 189, "thelazysong.mp3", artista);
    agregarCancion(artista, disco, cancion);

    //se crea un disco y se agrega canciones a ese disco o album
    disco=crearDisco("24K Magic", "2016");
    agregarDiscoArtista(artista, disco);
    cancion=crearCancion("24K Magic", 227, "24kmagic.mp3", artista);
    agregarCancion(artista, disco, cancion);
    cancion=crearCancion("That's What I Like", 206, "thatswhatilike.mp3", artista);
    agregarCancion(artista, disco, cancion);


    //=====================  MICHAEL JACKSON  =====================
    *raiz=insertarArtista(*raiz, "Michael Jackson");
    artista=buscarArtista(*raiz, "Michael Jackson");

    //se crea un disco y se agrega canciones a ese disco o album
    disco=crearDisco("Thriller", "1982");
    agregarDiscoArtista(artista, disco);
    cancion=crearCancion("Thriller", 357, "thriller.mp3", artista);
    agregarCancion(artista, disco, cancion);
    cancion=crearCancion("Beat It", 258, "beatit.mp3", artista);
    agregarCancion(artista, disco, cancion);
    cancion=crearCancion("Billie Jean", 294, "billiejean.mp3", artista);
    agregarCancion(artista, disco, cancion);

    //se crea un disco y se agrega canciones a ese disco o album
    disco=crearDisco("Bad", "1987");
    agregarDiscoArtista(artista, disco);
    cancion=crearCancion("Bad", 247, "bad.mp3", artista);
    agregarCancion(artista, disco, cancion);
    cancion=crearCancion("Smooth Criminal", 257, "smoothcriminal.mp3", artista);
    agregarCancion(artista, disco, cancion);

}

//Carga datos iniciales para los usuarios de prueba
void cargarDatosInicialesUsuarios(Usuario **raizUsuarios, Artista *raizArtistas){
    Usuario *andy, *cris, *juan, *diego;

    Artista *artista;
    Disco *disco;
    Cancion *cancion;
    Playlist *playlist;

    //===================== ANDY =====================
    andy=crearUsuario("andy@ucuenca.edu.ec", "Andy Chillogalli", "Ecuador", "andy20", "andy123");
    *raizUsuarios=insertarUsuario(*raizUsuarios, andy);

    //Playlist favorita
    playlist=crearPlaylist("Favoritas");
    andy->playlists=playlist;

    //Believer
    artista=buscarArtista(raizArtistas,"Imagine Dragons");
    disco=buscarDisco(artista,"Evolve");
    cancion=buscarCancion(disco,"Believer");
    agregarCancionPlaylist(playlist,cancion);

    cancion->reproducciones+=20;
    andy->cancionesEscuchadas+=20;
    andy->tiempoEscuchado+=20*cancion->duracion;
    agregarHistorial(andy,cancion);

    //Thunder
    cancion=buscarCancion(disco,"Thunder");
    agregarCancionPlaylist(playlist,cancion);

    cancion->reproducciones+=15;
    andy->cancionesEscuchadas+=15;
    andy->tiempoEscuchado+=15*cancion->duracion;
    agregarHistorial(andy,cancion);

    //Radioactive
    disco=buscarDisco(artista,"Night Visions");
    cancion=buscarCancion(disco,"Radioactive");

    agregarCancionPlaylist(playlist,cancion);

    cancion->reproducciones+=12;
    andy->cancionesEscuchadas+=12;
    andy->tiempoEscuchado+=12*cancion->duracion;
    agregarHistorial(andy,cancion);



    //===================== CRISTOFER =====================
    cris=crearUsuario("chistofer@ucuenca.edu.ec", "Chistofer Avila", "Ecuador", "cris1", "cris123");
    *raizUsuarios=insertarUsuario(*raizUsuarios, cris);

    playlist=crearPlaylist("Rock");
    cris->playlists=playlist;

    //Bohemian Rhapsody
    artista=buscarArtista(raizArtistas,"Queen");
    disco=buscarDisco(artista,"Greatest Hits");
    cancion=buscarCancion(disco,"Bohemian Rhapsody");

    agregarCancionPlaylist(playlist,cancion);

    cancion->reproducciones+=30;
    cris->cancionesEscuchadas+=30;
    cris->tiempoEscuchado+=30*cancion->duracion;
    agregarHistorial(cris,cancion);

    //We Will Rock You
    cancion=buscarCancion(disco,"We Will Rock You");

    agregarCancionPlaylist(playlist,cancion);

    cancion->reproducciones+=18;
    cris->cancionesEscuchadas+=18;
    cris->tiempoEscuchado+=18*cancion->duracion;
    agregarHistorial(cris,cancion);

    //Beat It
    artista=buscarArtista(raizArtistas,"Michael Jackson");
    disco=buscarDisco(artista,"Thriller");
    cancion=buscarCancion(disco,"Beat It");

    agregarCancionPlaylist(playlist,cancion);

    cancion->reproducciones+=25;
    cris->cancionesEscuchadas+=25;
    cris->tiempoEscuchado+=25*cancion->duracion;
    agregarHistorial(cris,cancion);



    //===================== JUAN =====================
    juan=crearUsuario("juan@ucuenca.edu.ec", "Juan Perez", "Ecuador", "juanPerez", "juan123");
    *raizUsuarios=insertarUsuario(*raizUsuarios, juan);


    //===================== DIEGO =====================
    diego=crearUsuario("diego@ucuenca.edu.ec", "Diego Torres", "Ecuador", "DieGO", "diego123");
    *raizUsuarios=insertarUsuario(*raizUsuarios, diego);



    //===================== AMIGOS =====================
    agregarAmigo(andy,cris);
    agregarAmigo(cris,andy);

    agregarAmigo(andy,juan);
    agregarAmigo(juan,andy);

    agregarAmigo(cris,diego);
    agregarAmigo(diego,cris);



    printf("---------------------------------------------------------------\n");
    printf(" Datos iniciales cargados correctamente.\n");
    printf(" Artistas : 7\n");
    printf(" Discos   : 12\n");
    printf(" Canciones: 29\n");
    printf(" Usuarios : 4\n");
    printf("---------------------------------------------------------------\n");
}

//Inicializar los anuncios
void cargarDatosInicialesAnuncios(ColaAnuncios *cola){
    encolarAnuncio(cola,
        "Compra Spotify Premium y escucha musica sin interrupciones.",
        "Spotify");

    encolarAnuncio(cola,
        "Disfruta Coca-Cola bien fria.",
        "Coca-Cola");

    encolarAnuncio(cola,
        "Viaja con LATAM a los mejores destinos.",
        "LATAM");

    encolarAnuncio(cola,
        "Prueba las nuevas papas Pringles.",
        "Pringles");

    encolarAnuncio(cola,
        "Aprende ingles con Duolingo.",
        "Duolingo");
}
