# TP2 Sistemas Operativos 2026 2C

Núcleo de un sistema operativo de 64 bits construido sobre el kernel del TP de Arquitectura de Computadoras (x64BareBones con Pure64 y BMFS). Agrega administración de memoria, procesos con scheduler preemptivo con prioridades, semáforos, pipes y una shell con varias aplicaciones de usuario.

> Marcá con `TODO` lo que todavía no está terminado y sacá este bloque antes de la entrega.

---

## 1. Compilación y ejecución

### Entorno

La compilación se hace dentro de la imagen provista por la cátedra:

```bash
docker pull agodio/itba-so-multiarch:3.1
```

```bash
docker run -v "${PWD}:/root" --security-opt seccomp:unconfined -ti agodio/itba-so-multiarch:3.1
```

### Comandos de make

| Comando | Qué hace |
|---|---|
| `make` / `make all` | Compila con el memory manager propio (free list) |
| `make buddy` | Compila con el buddy system |
| `make clean` | Borra los archivos generados |

`TODO`: confirmar que los nombres de reglas coinciden con el Makefile final.

### Ejecución

```bash
./run.sh
```

`TODO`: aclarar que `run.sh` corre fuera del contenedor y con cuánta memoria arranca QEMU (el heap del kernel depende del `-m` de QEMU).

### Calidad de código

- Compilación con `-Wall` sin warnings: `TODO` verificar con `make` limpio.
- Análisis con PVS-Studio: `TODO` pegar el resultado y justificar los falsos positivos, si los hay.

---

## 2. Instrucciones de replicación

### Comandos de la shell

| Comando | Parámetros | Descripción |
|---|---|---|
| `help` | - | Lista los comandos y tests disponibles |
| `clear` | - | Limpia la pantalla |
| `mem` | - | Muestra el estado de la memoria (total, ocupada, libre, bloques, overhead) |
| `ps` | - | Lista los procesos con pid, padre, prioridad, foreground, estado, SP y BP |
| `loop` | `[segundos]` | Imprime su pid cada N segundos (espera activa) |
| `kill` | `<pid>` | Mata un proceso |
| `nice` | `<pid> <0-2>` | Cambia la prioridad de un proceso |
| `block` | `<pid>` | Alterna un proceso entre bloqueado y listo |
| `cat` | - | `TODO` |
| `wc` | - | `TODO` Cuenta las líneas del input |
| `filter` | - | `TODO` Filtra las vocales del input |
| `mvar` | `<escritores> <lectores>` | Problema de múltiples lectores y escritores sobre una variable compartida |
| `divzero`, `invalidopcode` | - | Provocan excepciones para probar su manejo |

### Tests

| Test | Parámetros | Qué prueba |
|---|---|---|
| `test_mm` | `<max_memory>` | Estrés del memory manager |
| `test_proc` | `<max_processes>` | Creación, bloqueo y muerte de procesos |
| `test_prio` | `<max_value>` | Prioridades del scheduler |
| `test_sync` | `<n> <use_sem>` | Sincronización con y sin semáforos |

### Background, pipes y teclas especiales

- Background: agregar `&` al final del comando (`loop 2 &`).
- Pipe: `TODO` (`cmd1 | cmd2`).
- Interrumpir el proceso en foreground: `TODO` (Ctrl+C).
- Enviar EOF: `TODO` (Ctrl+D).

### Ejemplos de uso (fuera de los tests)

Un ejemplo corto por requerimiento:

- **Memoria:** `mem`, correr `test_mm 1000000 &`, volver a correr `mem`.
- **Procesos:** `loop 2 &`, `ps`, `block <pid>`, `ps`, `kill <pid>`.
- **Prioridades:** `TODO` ejemplo con `nice`.
- **Semáforos:** `test_sync 100 0` (valor final distinto de 0) y `test_sync 100 1` (siempre 0).
- **mvar:** `mvar 2 2`, después matar un escritor o un lector con `kill`.
- **Pipes:** `TODO`.

---

## 3. Decisiones de diseño

### 3.1 Modelo de procesos

- Todo corre en ring 0, cada proceso con su propia pila de 8 KB reservada del heap del kernel.
- Sin sistema de archivos. Los procesos se crean a partir de punteros a función dentro del único binario de userland, y la shell es el primer proceso.
- Estados: `RUNNING`, `READY`, `BLOCKED`, `ZOMBIE`. El proceso idle es el pid 0 y la shell el pid 1.
- Un proceso terminado queda `ZOMBIE` hasta que su padre lo recoge con `waitpid`. Los huérfanos se liberan solos.
- `TODO` describir `argv` (se copian al heap del kernel al crear el proceso).

### 3.2 Context switch y scheduler

- Round Robin con 3 niveles de prioridad. El quantum es `prioridad + 1` ticks.
- La interrupción del timer guarda el estado, pide el próximo proceso al scheduler, cambia `rsp` y retoma con `iretq`.
- Los cambios voluntarios (`yield`, bloqueos, `waitpid`) usan un vector propio (`int 0x81`) para no sumar ticks falsos ni mandar un EOI de más.
- Si no hay procesos listos corre idle (`hlt`).
- Syscalls por `int 0x80`: `TODO` aclarar el convenio de registros.

### 3.3 Memory managers

- **Free list (propio):** lista ordenada por dirección, first fit, con coalescing al liberar. Ignora `free` de NULL, de punteros fuera del heap, desalineados o ya liberados.
- **Buddy:** `TODO` describir y **citar la fuente** (preguntar al integrante que lo escribió).
- Se elige en compilación (`make` o `make buddy`).
- **Memoria de los procesos (`malloc`/`free` de userland):** pasa por una capa del kernel (`userMemory`) que está arriba del memory manager y funciona igual con los dos. Cada pedido reserva 32 bytes extra al principio para un nodo con el dueño, un número mágico y los enlaces de una lista doblemente enlazada por proceso. Al morir un proceso (por `exit`, `kill`, Ctrl+C o una excepción) se liberan todos sus bloques pendientes, sin esperar a que el padre haga `waitpid`. `free` rechaza punteros inválidos, ya liberados o de otro proceso. Lo que reserva el kernel para sí mismo (PCB, stacks, `argv`) no pasa por esta capa.
- `TODO`: documentar que el heap está en una dirección fija y su tamaño depende de la memoria de QEMU.

### 3.4 Semáforos

- Tabla estática de 64 semáforos con nombre. Cada uno tiene contador, cola FIFO de procesos bloqueados y lock con `xchg`.
- `wait` bloquea sin espera activa y `post` le pasa el permiso directamente al primero de la cola.
- Si un proceso muere, se lo saca de las colas y se cierran sus aperturas.
- El semáforo se destruye cuando se cierra la última apertura.

### 3.5 Pipes y file descriptors

`TODO` completar cuando estén listos: tabla de fds por proceso, pipes unidireccionales bloqueantes, EOF y errores por valor de retorno, transparencia entre pipe y terminal.

### 3.6 Drivers y shell

- Se reutilizan los drivers de teclado y video del TP de Arquitectura.
- Lectura de teclado bloqueante. Solo el proceso en foreground lee.
- `TODO`: parseo de comandos, `&`, `|`, Ctrl+C y Ctrl+D.

### 3.7 mvar

- Dos semáforos: `mvar_empty` (empieza en 1) y `mvar_full` (empieza en 0).
- Escritor: espera aleatoria, `wait(empty)`, escribe su letra, `post(full)`. Lector: espera aleatoria, `wait(full)`, lee, imprime y `post(empty)`.
- El proceso `mvar` termina enseguida y deja a los hijos corriendo en background.
- La terminal no tiene colores, así que cada lector se identifica con un número (`R1`, `R2`, ...).

---

## 4. Limitaciones

- Matar un proceso que tiene un permiso de semáforo tomado puede dejar a los demás bloqueados.
- La salida de procesos en background se mezcla con lo que se tipea (una sola terminal).
- Máximo de 64 procesos y 64 semáforos.
- `mvar` admite hasta 26 escritores y 26 lectores.
- Cada `malloc` ocupa 32 bytes más que lo pedido (el nodo de registro). Con el buddy, si el pedido es justo una potencia de 2, esos 32 bytes hacen que se reserve el doble (por ejemplo, `malloc(4096)` ocupa 8192).
- La memoria de un `malloc` pertenece al proceso que la pidió: si se le pasa el puntero a otro proceso y el dueño muere, el puntero queda inválido.
- `TODO` (pendiente): `mem` todavía cuenta los 32 bytes de cada nodo como memoria ocupada en lugar de overhead.
- `TODO` agregar el resto de las limitaciones.

---

## 5. Problemas encontrados y cómo se solucionaron

| Problema | Solución |
|---|---|
| Pantalla negra en QEMU al compilar fuera de la imagen de la cátedra: el linker agregaba `.note.gnu.build-id` en la dirección 0 y el binario de userland salía inflado y desplazado | Se agregó `-Wl,--build-id=none` al linkeo de userland |
| `yield` y bloqueos sumaban ticks falsos al reloj | Vector propio `int 0x81` para el cambio de contexto voluntario |
| Matar o bloquear la shell dejaba el sistema sin respuesta | Se rechaza `kill` y `block` sobre el pid de la shell en el dispatcher |
| Al matar un proceso (`kill` o Ctrl+C), la memoria que había pedido con `malloc` no se liberaba: cortar `test_mm 1000000` perdía ~1 MB cada vez | Capa `userMemory`: cada `malloc` queda registrado a nombre del proceso y se libera todo lo pendiente cuando el proceso muere |
| `TODO` | `TODO` |

---

## 6. Citas de código y uso de IA

### Código de terceros

- Tests de la cátedra: `test_mm`, `test_proc`, `test_prio`, `test_sync` y utilidades (`test_util`), sin modificar salvo el cableado en `syscall.c`.
- Kernel base: x64BareBones, Pure64 y BMFS.
- `TODO` buddy system: fuente.
- `TODO` otras fuentes consultadas.

### Uso de inteligencia artificial

Durante el desarrollo se utilizaron **ChatGPT** y **Gemini** como herramientas de apoyo.

Se utilizaron principalmente para:

- discutir alternativas de diseño
- revisar fragmentos de código
- analizar errores de compilación y ejecución
- comprender mecanismos POSIX y conceptos de sincronización
- proponer casos de prueba
- revisar estilo y legibilidad
- documentar el funcionamiento del proyecto.

Las respuestas generadas por estas herramientas fueron revisadas, probadas y adaptadas antes de incorporarse al proyecto. Las decisiones finales de diseño, implementación e integración fueron realizadas por el equipo.

## Autores
66927 Brizuela, Manuel mabrizuela@itba.edu.ar <br />
66836 Costanza, Felipe Andrés fcostanza@itba.edu.ar <br />
66842 Fernandez Binetti, Martina María mfernandezbinetti@itba.edu.ar <br />
