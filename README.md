# Spotify UCUENCA

## Descripción

Spotify UCUENCA es un software desarrollado en lenguaje C que simula funcionalidades básicas y avanzadas de una plataforma de reproducción musical similar a Spotify.

El sistema permite gestionar usuarios, artistas, discos, canciones, playlists, historial de reproducción, anuncios y reportes estadísticos mediante estructuras de datos dinámicas.

---

## Integrantes

- Nombre Integrante 1
- Nombre Integrante 2

---

## Estructuras de Datos Utilizadas

### Árbol Binario de Búsqueda (ABB)

Utilizado para:

- Gestión de usuarios.
- Gestión de artistas.

### Listas Ligadas

Utilizadas para:

- Playlists.
- Canciones.
- Discos.
- Amigos.

### Pilas

Utilizadas para:

- Historial de reproducción.

### Colas

Utilizadas para:

- Gestión de anuncios.

---

## Funcionalidades

### Usuarios

- Registrar usuario.
- Buscar usuario.
- Modificar usuario.
- Eliminar usuario.
- Mostrar usuarios.

### Artistas

- Registrar artista.
- Gestionar discos.
- Gestionar canciones.
- Buscar artistas.

### Playlists

- Crear playlists.
- Agregar canciones.
- Eliminar canciones.
- Mostrar playlists.

### Reproducción

- Reproducción de canciones.
- Historial de reproducciones.
- Inserción automática de anuncios para usuarios Free.

### Premium

- Compra de plan Premium.
- Renovación de plan Premium.

### Recomendaciones

- Gestión de amigos.
- Recomendación de canciones escuchadas por amigos.

### Reportes

- Top 5 canciones más escuchadas.
- Artistas favoritos por usuario.
- Tiempo total de reproducción.
- Cantidad de anuncios mostrados.

---

## Estructura del Proyecto

```text
Spotify/
│
├── src/
├── include/
├── data/
├── reportes/
└── README.md
```

---

## Compilación

Ejemplo utilizando GCC:

```bash
gcc src/*.c -o spotify
```

---

## Ejecución

```bash
./spotify
```

En Windows:

```bash
spotify.exe
```

---

## Archivos de Datos

### usuarios.txt

Contiene los usuarios registrados.

### canciones.txt

Contiene las canciones disponibles.

### anuncios.txt

Contiene los anuncios del sistema.

---

## Consideraciones

- Proyecto desarrollado para la asignatura Programación II.
- Se emplean estructuras dinámicas según los requerimientos del trabajo final.
- El sistema fue diseñado utilizando programación modular mediante archivos `.h` y `.c`.

```

```
