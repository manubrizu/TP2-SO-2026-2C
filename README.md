# TP2 Sistemas Operativos 2026 2C

Núcleo de un sistema operativo de 64 bits construido sobre el kernel del TP de Arquitectura de Computadoras (x64BareBones con Pure64 y BMFS). Agrega administración de memoria, procesos con scheduler preemptivo con prioridades, semáforos, pipes y una shell con varias aplicaciones de usuario.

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
| `make pvs` | Corre PVS-Studio dentro del contenedor y genera `report.tasks` |


### Ejecución

```bash
./run.sh
```

`run.sh` se ejecuta fuera del contenedor (QEMU necesita la interfaz gráfica del host) y arranca QEMU con 512 MB de memoria.

### Calidad de código

- Compilación con `-Wall` sin warnings, tanto con `make` como con `make buddy`.


### PVS-Studio

Se analizó el proyecto con PVS-Studio (excluyendo `Bootloader` y `Toolchain` por ser código de Arqui).

Quedan 5 mensajes que consideramos falsos positivos:

| Archivo | Código | Justificación |
|---|---|---|
| `pipe.c` (117, 144, 165) y `process.c` (210) | V1044 | No son esperas activas. El proceso se bloquea y cede la CPU, y al despertar vuelve a verificar la condición porque otro proceso pudo ganarle el recurso. PVS no puede ver que la condición la modifica otro proceso. |
| `naiveConsole.c` (7) | V1009 | Código base de la cátedra. El buffer se sobreescribe completo en `uintToBase`. |


Con el nivel de severidad más bajo aparecen además avisos informativos (`note`) que también consideramos no problemáticos:

- V566: direcciones fijas convertidas a puntero (`0x400000`, `0x500000`, `0xB8000`), necesarias en un kernel.
- V776: bucles infinitos intencionales (loader, shell, `mvar`).
- V525: bloques similares en la tabla de fds de `fd.c`.
- V576: formato de `printf` en los tests de la cátedra (`test_prio`, `test_sync`, `test_util`).

---

## 2. Instrucciones de replicación

### Comandos de la shell

| Comando | Parámetros | Descripción |
|---|---|---|
| `help` | - | Lista los comandos y tests disponibles |
| `clear` | - | Limpia la pantalla |
| `mem` | - | Muestra el estado de la memoria (total, ocupada, libre, bloques, overhead) |
| `ps` | - | Lista los procesos con pid, padre, prioridad, foreground, estado, SP y BP |
| `loop` | `[segundos]` | Imprime su pid cada N segundos (1 por defecto). Espera activa: consulta el tiempo y cede el CPU (`yield`) en cada vuelta, sin bloquearse. |
| `kill` | `<pid>` | Mata un proceso **y a todos sus descendientes**. No se puede matar a la shell ni a idle |
| `nice` | `<pid> <0-2>` | Cambia la prioridad de un proceso: 0 es la más baja, 1 la por defecto y 2 la más alta. No se puede cambiar la prioridad de la shell ni de idle |
| `block` | `<pid>` | Alterna un proceso entre bloqueado y listo. No se puede bloquear a la shell ni a idle |
| `cat` | - | Imprime el input tal como lo recibe |
| `wc` | - | Cuenta las líneas del input |
| `filter` | - | Imprime el input sin las vocales |
| `mvar` | `<escritores> <lectores>` | Problema de múltiples lectores y escritores sobre una variable compartida |
| `divzero`, `invalidopcode` | - | Provocan excepciones para probar su manejo |
| `test_pipe` | - | Prueba los pipes: lectura/escritura, EOF sin escritores, error sin lectores y redirección del stdout de un hijo |
| `pipe_writer` | `<nombre> <texto> [veces]` | Abre el pipe con nombre para escritura (espera a que haya un lector) y escribe `texto` seguido de un salto de línea `veces` veces (por defecto 5). Al terminar lo cierra y el lector recibe EOF |
| `pipe_reader` | `<nombre>` | Abre el pipe con nombre para lectura (espera a que haya un escritor) e imprime todo lo que recibe hasta EOF |

### Tests

| Test | Parámetros | Qué prueba |
|---|---|---|
| `test_mm` | `<max_memory>` | Estrés del memory manager. `max_memory` en bytes. Si supera el máximo permitido (la mitad de la memoria libre menos 1 MB), imprime el máximo y no se ejecuta |
| `test_proc` | `<max_processes>` | Creación, bloqueo y muerte de procesos. Hay como máximo 64 procesos en total, contando la shell, idle y los que ya estén corriendo |
| `test_prio` | `<max_value>` | Prioridades del scheduler |
| `test_sync` | `<n> <use_sem>` | Crea 2 pares de procesos (cantidad fija en el test de la cátedra) que incrementan y decrementan `n` veces una variable global. Con `use_sem` = 1 usa semáforos y el valor final es 0; con 0 el resultado varía entre ejecuciones |

### Background, pipes y teclas especiales

- Background: agregar `&` al final del comando (`loop 2 &`).
- Pipe: `cmd1 | cmd2`. Se admite un solo pipe por comando. La salida de `cmd1` pasa a ser la entrada de `cmd2`.
- Interrumpir el proceso en foreground: `Ctrl+C`. En el prompt de la shell no hace nada.
- Enviar EOF: `Ctrl+D`. Cierra el input del proceso en foreground (por ejemplo, hace que `wc` muestre el resultado).

### Ejemplos de uso (fuera de los tests)

Un ejemplo corto por requerimiento:

- **Memoria:** `mem`, después `loop 1 &` dos veces y de nuevo `mem`: aumenta la memoria ocupada, porque cada proceso reserva su PCB y su pila de 8 KB. Matar los dos `loop` con `kill <pid>` y correr `mem` otra vez: la memoria vuelve al valor inicial.
- **Procesos:** `loop 2 &`, `ps`, `block <pid>`, `ps`, `kill <pid>`.
- **Prioridades:** `loop 1 &` dos veces, `ps`, `nice <pid> 0`, `ps` (cambia la prioridad en la tabla).
- **Semáforos:** `mvar 2 2`. Cada letra que escribe un escritor la lee exactamente un lector (se ve como `R1:A R2:B ...`): nunca se pierde ni se lee dos veces un valor, porque escritores y lectores se sincronizan con los semáforos `mvar_empty` y `mvar_full`. Matar un escritor con `kill <pid>`: los demás siguen funcionando.
- **Pipes:** `cat | wc`, escribir unas líneas y terminar con `Ctrl+D` (`wc` muestra la cantidad).
- **Pipes con nombre (procesos no relacionados):** `pipe_writer canal hola 3 &` y después `pipe_reader canal`. El escritor queda esperando en background hasta que aparece un lector; el lector imprime `hola` tres veces y termina cuando el escritor cierra el pipe.
- **Background y foreground:** `loop 3 &` deja la shell libre para seguir escribiendo comandos y se lo termina con `kill <pid>`. `loop 3` sin `&` toma el foreground y se corta con `Ctrl+C`.

---

## 3. Decisiones de diseño

### 3.1 Modelo de procesos

- Todo corre en ring 0, cada proceso con su propia pila de 8 KB reservada del heap del kernel.
- Sin sistema de archivos. Los procesos se crean a partir de punteros a función dentro del único binario de userland, y la shell es el primer proceso.
- Estados: `RUNNING`, `READY`, `BLOCKED`, `ZOMBIE`. El proceso idle es el pid 0 y la shell el pid 1.
- Un proceso terminado queda `ZOMBIE` hasta que su padre lo recoge con `waitpid`. Los huérfanos se liberan solos.
- Al crear un proceso, `argc` y `argv` se copian al heap del kernel (el arreglo y cada string). Se le pasan a la función de entrada y se liberan junto con el PCB y la pila cuando el padre recoge al zombie.
- `kill` y `Ctrl+C` matan al proceso y a todos sus descendientes.

### 3.2 Context switch y scheduler

- Round Robin con 3 niveles de prioridad: 0 (la más baja), 1 (por defecto) y 2 (la más alta). El quantum es `prioridad + 1` ticks. No hay inanición: se recorren todos los procesos listos y la prioridad solo cambia cuánto dura cada turno.
- La interrupción del timer guarda el estado, pide el próximo proceso al scheduler, cambia `rsp` y retoma con `iretq`.
- Los cambios voluntarios (`yield`, bloqueos, `waitpid`) usan un vector propio (`int 0x81`) para no sumar ticks falsos ni mandar un EOI de más.
- Si no hay procesos listos corre idle (`hlt`).
- Idle no compite en la ronda: el scheduler solo lo elige cuando no hay ningún otro proceso listo. Por eso no se le puede cambiar la prioridad: no tendría efecto, salvo alargar su quantum y demorar a un proceso que se despierta mientras idle está corriendo.
- Syscalls por `int 0x80`: el número va en `rax` y los argumentos en `rdi`, `rsi`, `rdx`, `rcx` y `r8`. El resultado vuelve en `rax`.
- El dispatcher usa una tabla de punteros a función indexada por el número de syscall; cada syscall tiene una función con la misma firma que hace los casts y validaciones. Una syscall inexistente devuelve -1.

### 3.3 Memory managers

- **Free list (propio):** lista ordenada por dirección, first fit, con coalescing al liberar. Ignora `free` de NULL, de punteros fuera del heap, desalineados o ya liberados.
- **Buddy:** la región se redondea a una potencia de 2 y el bloque mínimo es de 16 bytes. Para cada tamaño hay una lista doblemente enlazada de bloques libres y dos bitmaps (`alloc` y `split`). Al pedir memoria se parte un bloque más grande hasta llegar al tamaño necesario, y al liberar se fusiona con su buddy si también está libre.
- Se elige en compilación (`make` o `make buddy`).
- **Memoria de los procesos (`malloc`/`free` de userland):** pasa por una capa del kernel (`userMemory`) que está arriba del memory manager y funciona igual con los dos. Cada pedido reserva 32 bytes extra al principio para un nodo con el dueño, un número mágico y los enlaces de una lista doblemente enlazada por proceso. Al morir un proceso (por `exit`, `kill`, Ctrl+C o una excepción) se liberan todos sus bloques pendientes, sin esperar a que el padre haga `waitpid`. `free` rechaza punteros inválidos, ya liberados o de otro proceso. Lo que reserva el kernel para sí mismo (PCB, stacks, `argv`) no pasa por esta capa.
- El heap del kernel empieza en la dirección fija `0x600000` y mide 256 MB, por lo que entra en los 512 MB con los que se lanza QEMU.
- **Máximo de `test_mm`:** el test calcula su máximo como la mitad de la memoria libre menos 1 MB. La mitad cubre el peor caso del buddy, donde cada pedido se redondea a la potencia de 2 siguiente y puede ocupar casi el doble. El MB de reserva deja lugar para crear procesos (PCB y stack) y para el `malloc` de `ps`. Es un límite conservador que vale para los dos memory managers.

### 3.4 Semáforos

- Tabla estática de 64 semáforos con nombre. Cada uno tiene contador, cola FIFO de procesos bloqueados y lock con `xchg`.
- `wait` bloquea sin espera activa y `post` le pasa el permiso directamente al primero de la cola.
- Si un proceso muere, se lo saca de las colas y se cierran sus aperturas.
- El semáforo se destruye cuando se cierra la última apertura.
- Procesos no relacionados comparten un semáforo abriéndolo con el mismo nombre (`sem_open`).

### 3.5 Pipes y file descriptors

- Cada proceso tiene una tabla de 8 file descriptors. Por defecto 0 es la entrada y 1 la salida de la terminal, y los hijos heredan los fds 0, 1 y 2 del padre (no el resto, para que no queden extremos de pipe abiertos que impidan el EOF).
- Un pipe es un buffer circular de 1024 bytes con contadores de lectores y escritores. Hay como máximo 32 pipes.
- `read` bloquea (sin espera activa) mientras el pipe está vacío y quedan escritores. Si está vacío y no quedan escritores devuelve 0 (EOF).
- `write` bloquea mientras el pipe está lleno y falla (valor negativo) si no quedan lectores.
- Cuando un proceso muere se cierran sus fds, así que el otro extremo recibe EOF o error.
- Los programas leen y escriben siempre por fd, sin distinguir si es terminal o pipe.
- También existen pipes con nombre (`pipe_writer` y `pipe_reader`) para comunicar procesos no relacionados.
- Pipes con nombre: abrir un extremo bloquea hasta que se abra el opuesto (como un FIFO de Unix). El pipe se libera cuando se cierran todos sus extremos.

### 3.6 Drivers y shell

- Se reutilizan los drivers de teclado y video del TP de Arquitectura.
- Lectura de teclado bloqueante. Solo el proceso en foreground lee.
- Parseo: si el comando termina en `&` se lanza en background. Si contiene `|` se divide en dos comandos conectados por un pipe (solo se admite uno).
- La shell lanza los procesos con su stdin y stdout ya configurados. Al terminar un proceso en background imprime `[pid] terminado`.
- `Ctrl+C` mata al proceso en foreground y a sus descendientes, y `Ctrl+D` le envía EOF. Ninguno afecta a la shell.
- El driver de teclado no hace eco. Lo hace cada programa (la shell al leer una línea, `cat` al imprimir lo que lee).
- En `cmd1 | cmd2` sin `&` los dos procesos van en foreground y del teclado lee `cmd1`. Cuando termina el proceso en foreground, el teclado vuelve a su padre.
- `Ctrl+D` en el prompt no hace nada, y la shell descarta los EOF que dejó en el buffer un programa anterior.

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
- Máximo de 32 pipes (con buffer de 1024 bytes cada uno) y 8 file descriptors por proceso.
- Solo se admite un pipe por comando (`cmd1 | cmd2`). No hay cadenas de tres o más procesos.
- Solo el proceso en foreground puede leer del teclado. Los demás reciben EOF.
- El driver de teclado no hace eco. Cada programa se encarga de mostrar lo que lee, por lo que `wc` no muestra nada hasta recibir `Ctrl+D`.
- `mvar` admite hasta 26 escritores y 26 lectores.
- Todos los procesos corren en ring 0 y comparten el espacio de direcciones, así que no hay protección de memoria entre procesos ni respecto del kernel.
- Cada proceso tiene una pila fija de 8 KB.
- El heap del kernel es de 256 MB y está en una dirección fija, por lo que requiere lanzar QEMU con al menos 512 MB (`-m 512`).
- Cada `malloc` ocupa 32 bytes más que lo pedido (el nodo de registro). Con el buddy, si el pedido es justo una potencia de 2, esos 32 bytes hacen que se reserve el doble (por ejemplo, `malloc(4096)` ocupa 8192).
- La memoria de un `malloc` pertenece al proceso que la pidió: si se le pasa el puntero a otro proceso y el dueño muere, el puntero queda inválido.
- `mem` cuenta los 32 bytes de cada nodo de registro como memoria ocupada en lugar de overhead.
- El máximo de `test_mm` se calcula con la memoria libre al momento de arrancar, no la reserva. Varios `test_mm` simultáneos en background pueden agotar el heap entre todos (sobre todo con el buddy), y en ese caso no se pueden crear procesos nuevos, ni siquiera `kill`. Un `test_mm` en foreground siempre se puede cortar con `Ctrl+C`, porque no necesita memoria.
- Las variables globales de userland son compartidas: dos `test_sync` o dos `mvar` simultáneos se pisan (mismas variables y mismos nombres de semáforo).
- No se detecta el stack overflow (no hay página de guarda): un proceso que pase los 8 KB pisa sin aviso otros bloques del heap.
- Solo se manejan las excepciones `#DE` y `#UD`. Cualquier otra (por ejemplo `#GP` o `#PF`) reinicia QEMU.
- El kernel (PCB, stacks) y los `malloc` de los procesos usan el mismo heap: si los procesos lo agotan, no se pueden crear procesos nuevos.
- Los tests de la cátedra con parámetros inválidos terminan sin imprimir nada (comportamiento original de los tests).
- Si ocurre una excepción en la shell o en idle (no pasa con los comandos actuales, pero podría pasar por un bug o porque otro proceso pise su memoria), el kernel muestra los registros y detiene el sistema, porque esos procesos no se pueden matar.

---

## 5. Problemas encontrados y cómo se solucionaron

| Problema | Solución |
|---|---|
| Pantalla negra en QEMU al compilar fuera de la imagen de la cátedra: el linker agregaba `.note.gnu.build-id` en la dirección 0 y el binario de userland salía inflado y desplazado | Se agregó `-Wl,--build-id=none` al linkeo de userland |
| `yield` y bloqueos sumaban ticks falsos al reloj | Vector propio `int 0x81` para el cambio de contexto voluntario |
| Matar, bloquear o cambiar la prioridad de la shell o de idle dejaba el sistema sin respuesta o con un comportamiento inesperado | Se rechaza `kill`, `block` y `nice` sobre el pid de la shell en el dispatcher y sobre idle en `process.c` |
| Al matar un proceso (`kill` o Ctrl+C), la memoria que había pedido con `malloc` no se liberaba: cortar `test_mm 1000000` perdía ~1 MB cada vez | Capa `userMemory`: cada `malloc` queda registrado a nombre del proceso y se libera todo lo pendiente cuando el proceso muere |
| `block` sobre un proceso bloqueado por un semáforo, pipe o teclado lo despertaba antes de tiempo | Flag `manuallyBlocked` en el PCB: `block` solo bloquea procesos listos y `unblock` solo desbloquea los bloqueados manualmente |
| El carácter `\|` se dibujaba cortado en pantalla | Se corrigió el glifo en la fuente del kernel (`font.c`) |
| `test_mm` con más memoria que la disponible se quedaba reintentando `malloc` para siempre con casi todo el heap tomado, y no se podían crear procesos (ni `ps` ni `kill`) | `test_mm` calcula un máximo según la memoria libre y no se ejecuta si el pedido lo supera |
| `Ctrl+C` mataba al proceso en foreground, pero sus hijos seguían corriendo | Se mata a todo el árbol del proceso en foreground |
| `kill` dejaba vivos a los descendientes | `kill` mata todo el subárbol, dejando al proceso actual para el final |
| Un `Ctrl+D` que el programa en foreground no consumía le llegaba después a la shell como EOF | La shell descarta los EOF viejos del buffer de teclado |

---

## 6. Citas de código y uso de IA

### Código de terceros

- Tests de la cátedra: `test_mm`, `test_proc`, `test_prio`, `test_sync` y utilidades (`test_util`). Se modificó el cableado en `syscall.c` (se agregó `my_mem_free`) y en `test_mm` se agregó la validación del máximo de memoria; el resto del código está sin modificar. 
- Kernel base: x64BareBones, Pure64 y BMFS.
- Buddy system (`Kernel/memory/buddy.c`): la idea y la estructura (listas de bloques libres por tamaño y bitmaps `alloc` y `split`) se tomaron del buddy allocator de xv6 [xv6](https://github.com/mit-pdos/xv6-riscv-fall19/blob/alloc/kernel/buddy.c). Se adaptó a la interfaz `MemoryManagerADT` del TP, se usaron listas doblemente enlazadas y se agregó el conteo de memoria usada y overhead para `mem`.
- Free list (`Kernel/memory/mm.c`): el esquema (lista de bloques libres ordenada por dirección, first fit, split y coalescing de bloques contiguos) se basó en el `heap_4` de FreeRTOS descrito en [Memory management](https://www.freertos.org/Documentation/02-Kernel/02-Kernel-features/09-Memory-management/01-Memory-management). La implementación es propia y está adaptada a la interfaz `MemoryManagerADT` del TP.

### Uso de inteligencia artificial

Durante el desarrollo se utilizaron **Claude** y **Gemini** como herramientas de apoyo.

Se utilizaron principalmente para:

- discutir alternativas de diseño
- explicar el funcionamiento de partes del código (teclado, pipes, semáforos, scheduler)
- analizar errores de compilación, de ejecución y de configuración del entorno (Docker, QEMU)
- configurar PVS-Studio e interpretar sus advertencias
- proponer casos de prueba y pasos para verificarlos
- revisar el README y la redacción de la documentación.

Las respuestas generadas por estas herramientas fueron revisadas, probadas y adaptadas antes de incorporarse al proyecto. Las decisiones finales de diseño, implementación e integración fueron realizadas por el equipo.

## Autores
66927 Brizuela, Manuel mabrizuela@itba.edu.ar <br />
66836 Costanza, Felipe Andrés fcostanza@itba.edu.ar <br />
66842 Fernandez Binetti, Martina María mfernandezbinetti@itba.edu.ar <br />
