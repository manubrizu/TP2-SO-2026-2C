# TPE Arquitectura de Computadoras 2026 1C

3 de junio de 2026

## Clonar el repositorio

```bash
git clone git@github.com:milichayer/ARQUI-2026-1Q.git
cd tpe-arqui-2026
```

## Entorno de compilación

El proyecto se compila dentro de Docker.

La primera vez, desde la raíz del proyecto:

```bash
docker build -t tpearqui .
docker run -dit --name TPEArqui -v "$PWD":/root tpearqui
```

Dentro del contenedor:

```bash
cd /root
./compile.sh
```

Luego, desde la máquina host:

```bash
./run.sh
```

## Imagen generada

La imagen booteable se genera en:

```text
Image/x64BareBonesImage.img
```

## Funcionalidades implementadas

* Kernel booteable mediante Pure64.
* Separación entre Kernel Space y User Space.
* API de syscalls mediante `int 80h`.
* Driver de teclado por interrupciones.
* Driver de video gráfico.
* Terminal tipo shell.
* Comandos de shell.
* Reloj digital.
* Cambio de tamaño de fuente.
* Captura de registros con `F1` y visualización mediante `regs`.
* Manejo de excepciones:
  * División por cero.
  * Invalid Opcode.
* Juego Pacman.
* Kernel Cracker.

## Comandos disponibles

| Comando         | Descripción                                               |
| --------------- | --------------------------------------------------------- |
| `help`          | Muestra los comandos disponibles.                         |
| `clear`         | Limpia la pantalla.                                       |
| `about`         | Muestra información del sistema, integrantes y legajos.   |
| `time`          | Muestra el reloj digital.                                 |
| `fontplus`      | Aumenta el tamaño del texto.                              |
| `fontminus`     | Disminuye el tamaño del texto.                            |
| `regs`          | Muestra la última captura de registros guardada con `F1`. |
| `pacman`        | Abre el juego Pacman.                                     |
| `cracker`       | Abre el módulo Kernel Cracker.                            |
| `divzero`       | Prueba la excepción de división por cero.                 |
| `invalidopcode` | Prueba la excepción de instrucción inválida.              |

## Pacman

El juego se ejecuta desde la shell con:

```text
pacman
```

### Controles de Pacman

```text
W - arriba
A - izquierda
S - abajo
D - derecha
q - salir
```

### Modo 1v1

En modo dos jugadores, Pacman se mueve con `WASD` y el fantasma se mueve con:

```text
I - arriba
J - izquierda
K - abajo
L - derecha
```

## Autores

66927 Brizuela, Manuel - [mabrizuela@itba.edu.ar](mailto:mabrizuela@itba.edu.ar) <br />
66861 Chayer, Milagros - [mchayer@itba.edu.ar](mailto:mchayer@itba.edu.ar) <br />
66868 Massera, Valentina - [vmassera@itba.edu.ar](mailto:vmassera@itba.edu.ar) <br />



