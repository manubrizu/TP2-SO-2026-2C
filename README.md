# TP2 Sistemas Operativos 2026 2C

Núcleo de un sistema operativo de 64 bits construido sobre el kernel utilizado en el TP de Arquitectura de Computadoras (x64BareBones con Pure64 y BMFS).

El proyecto incorpora administración de memoria, gestión de procesos, scheduler preemptivo con prioridades, semáforos, pipes, file descriptors y una shell con aplicaciones de usuario.

Se implementaron además mecanismos de terminación individual y por árbol de procesos, protección de operaciones críticas para el programa MVar y manejo de excepciones.

---

## 1. Compilación y ejecución

### 1.1 Entorno

La compilación se realiza utilizando la imagen Docker provista por la cátedra:

```bash
docker pull agodio/itba-so-multiarch:3.1
```

También se puede ingresar manualmente al contenedor:

```bash
docker run -v "${PWD}:/root" --security-opt seccomp:unconfined -ti agodio/itba-so-multiarch:3.1
```

El repositorio incluye `compile.sh`, que automatiza la compilación dentro de Docker.

### 1.2 Compilación

**Memory manager propio:**

```bash
./compile.sh
```

**Buddy system:**

```bash
./compile.sh buddy
```

El script inicia o reutiliza el contenedor Docker, limpia los archivos generados y compila el proyecto con el administrador de memoria seleccionado.

Alternativamente, dentro del contenedor:

| Comando | Descripción |
|---|---|
| `make` o `make all` | Compila utilizando el memory manager propio |
| `make buddy` | Compila utilizando el buddy system |
| `make clean` | Elimina los archivos generados |
| `make pvs` | Ejecuta PVS-Studio y genera `report.tasks` (se ejecuta fuera del contenedor) |
| `make mm-native` | Corre un test del memory manager en el host con ASan y UBSan (`make mm-native MM=buddy` para el buddy) |

El kernel y userland se compilan utilizando GCC con `-Wall`, sin warnings con ambos administradores de memoria.

### 1.3 Ejecución

Una vez compilado el proyecto:

```bash
./run.sh
```

El script inicia QEMU con 512 MB de memoria.

La ejecución se realiza fuera del contenedor, ya que QEMU utiliza la interfaz gráfica del equipo anfitrión.

### 1.4 Análisis estático con PVS-Studio

El proyecto fue analizado con PVS-Studio, excluyendo Bootloader y Toolchain por tratarse principalmente de código reutilizado del TP de Arquitectura.

Quedan cinco advertencias que consideramos falsos positivos. Se identifican por función porque los números de línea cambian al modificar el código:

| Ubicación | Código | Justificación |
|---|---|---|
| `pipe.c` (esperas de `pipeRead`, `pipeWrite` y `pipeWaitCounterpart`) y `process.c` (`waitPid`) | V1044 | Los bucles vuelven a verificar la condición después de bloquear y ceder la CPU. No representan espera activa mientras el proceso permanece bloqueado. |
| `naiveConsole.c` | V1009 | Código base de la cátedra. El buffer se sobrescribe en `uintToBase`. |

También se identificaron advertencias informativas:

- **V566:** uso de direcciones fijas convertidas a punteros, necesario en el kernel.
- **V776:** ciclos infinitos intencionales en el loader de userland y la shell.
- **V525:** bloques similares en la administración de file descriptors.
- **V576:** formatos de `printf` en los tests de la cátedra.

---

## 2. Instrucciones de replicación

### 2.1 Comandos de la shell

| Comando | Parámetros | Descripción |
|---|---|---|
| `help` | — | Lista los comandos y tests disponibles |
| `clear` | — | Limpia la pantalla |
| `mem` | — | Muestra el estado de la memoria |
| `ps` | — | Lista los procesos, sus estados, prioridades, PID, PPID, foreground, SP y BP |
| `loop` | `[segundos]` | Imprime periódicamente el PID del proceso |
| `kill` | `<pid>` | Termina únicamente el proceso indicado. Si el proceso está dentro de una operación protegida de MVar, la terminación se difiere hasta que la complete |
| `killtree` | `<pid>` | Termina el proceso indicado y sus descendientes |
| `nice` | `<pid> <0-2>` | Modifica la prioridad de un proceso |
| `block` | `<pid>` | Alterna un proceso entre bloqueado manualmente y listo |
| `cat` | — | Imprime los caracteres recibidos por stdin |
| `wc` | — | Cuenta líneas recibidas por stdin |
| `filter` | — | Imprime el texto recibido sin vocales |
| `mvar` | `<escritores> <lectores>` | Ejecuta el problema de múltiples escritores y lectores sobre una variable compartida |
| `divzero` | — | Genera una excepción de división por cero |
| `invalidopcode` | — | Genera una excepción por instrucción inválida |
| `test_pipe` | — | Ejecuta pruebas de pipes |
| `pipe_writer` | `<nombre> <texto> [veces]` | Escribe texto en un pipe con nombre |
| `pipe_reader` | `<nombre>` | Lee de un pipe con nombre |
| `sems` | - | Lista los semáforos activos con su nombre, valor, cantidad de aperturas y cantidad de procesos esperando |

Los comandos `kill`, `killtree`, `nice` y `block` rechazan operaciones no permitidas sobre procesos del sistema como la shell e idle.

### 2.2 Tests de la cátedra

| Test | Parámetros | Descripción |
|---|---|---|
| `test_mm` | `<max_memory>` | Prueba el administrador de memoria mediante asignaciones y liberaciones |
| `test_proc` | `<max_processes>` | Prueba creación, bloqueo, desbloqueo y terminación de procesos |
| `test_prio` | `<max_value>` | Prueba el scheduler y las prioridades |
| `test_sync` | `<n> <use_sem>` | Prueba sincronización con y sin semáforos |

Para `test_mm` se recomienda un valor menor a la memoria libre que informa `mem` (por ejemplo `test_mm 100000000`).

`test_proc` se ejecuta en un bucle infinito y solo imprime algo si detecta un error. Se termina con `Ctrl+C`.

El test `test_sync` crea dos pares de procesos que incrementan y decrementan una variable compartida.

Con `use_sem = 1`, el resultado esperado es:

```text
Final value: 0
```

Con `use_sem = 0`, pueden producirse condiciones de carrera y el resultado puede variar.

### 2.3 Background, pipes y teclado

**Background:** se agrega `&` al final de un comando, separado o pegado al último argumento (`loop 2 &` o `loop 2&`).

```bash
loop 2 &
```

**Pipes:** se utiliza `|` para conectar la salida de un proceso con la entrada de otro.

```bash
cat | wc
```

Se admite un único pipe por línea de comandos.

La barra `|` se escribe con la tecla a la izquierda del `1` (`` ` `` en teclado inglés, `º` en español).

**Ctrl+C:** solicita la terminación de los procesos del trabajo en foreground, sin afectar a la shell.

**Ctrl+D:** envía EOF al proceso en foreground, permitiendo finalizar lecturas de stdin.

### 2.4 Ejemplos de ejecución

Los ejemplos usan solamente comandos propios, sin los tests de la cátedra.

**Memoria:**

```bash
mem
loop 1 &
mem
```

El segundo `mem` permite observar el consumo adicional producido por la creación del proceso.

**Procesos:**

```bash
loop 2 &
ps
```

Identificar el PID y ejecutar:

```bash
block <pid>
ps
block <pid>
kill <pid>
```

**Prioridades:**

```bash
loop 1 &
loop 1 &
ps
nice <pid> 2
ps
```

**Terminación por árbol:**

```bash
loop 2 &
ps
killtree <pid>
ps
```

El proceso indicado desaparece junto con todos sus descendientes. `loop` no tiene hijos, por lo que en este caso el efecto es el mismo que el de `kill`.

**Semáforos (MVar):**

```bash
mvar 2 2
ps
```

Se crean dos escritores y dos lectores sincronizados con los semáforos `mvar_empty` y `mvar_full`. La salida muestra las letras consumidas por cada lector (`R1:A R2:B ...`). Para terminar un proceso:

```bash
kill <pid de un escritor o lector>
```

**Pipes:**

```bash
cat | wc
```

Escribir varias líneas y finalizar con `Ctrl+D`. También:

```bash
cat | filter
```

**Pipes con nombre:**

```bash
pipe_writer canal hola 3 &
pipe_reader canal
```

---

## 3. Decisiones de diseño

### 3.1 Modelo de procesos

Todos los procesos se ejecutan en ring 0 y comparten el mismo espacio de direcciones.

Cada proceso dispone de una pila propia de 8 KB, asignada desde el heap del kernel.

Los procesos se crean utilizando punteros a funciones contenidas en el binario de userland.

Los estados posibles son:

- `RUNNING`: proceso actualmente en ejecución.
- `READY`: proceso preparado para ejecutarse.
- `BLOCKED`: proceso esperando una condición.
- `ZOMBIE`: proceso terminado cuyo resultado todavía puede ser recolectado.

El proceso idle tiene PID 0 y la shell PID 1.

Todos los comandos son procesos independientes, no existen comandos internos de la shell. Esto es necesario para que funcionen los pipes y el background.

Cuando un proceso termina, permanece temporalmente en estado `ZOMBIE` hasta que su padre recoge su resultado. Los procesos huérfanos son liberados posteriormente por el mecanismo de recolección correspondiente.

Al crear un proceso, sus argumentos (`argc` y `argv`) se copian a memoria del kernel para evitar que dependan de los buffers del proceso creador.

### 3.2 Terminación de procesos

Se implementaron dos mecanismos diferentes.

**Terminación individual (`kill`)**

```bash
kill <pid>
```

Termina exclusivamente el proceso indicado.

Los hijos no son terminados automáticamente. Si el padre muere, los hijos sobrevivientes pasan a ser procesos huérfanos y conservan el estado en que estaban.

**Terminación por árbol (`killtree`)**

```bash
killtree <pid>
```

Termina el proceso indicado y todos los descendientes existentes en su árbol de procesos.

La implementación identifica los descendientes y utiliza `killMarked()` para aplicar la terminación a cada uno.

La operación se implementó como funcionalidad adicional, manteniendo el comportamiento individual de `kill`.

**Terminación desde Ctrl+C**

Ctrl+C solicita la terminación de los procesos que pertenecen al trabajo en foreground, incluyendo a sus descendientes.

Esta lógica se maneja separadamente de los comandos `kill` y `killtree`.

### 3.3 Terminación diferida de operaciones críticas

Para evitar que la terminación solicitada de un proceso deje incompleta una operación de MVar, se incorporaron dos campos al PCB:

```c
uint8_t killProtected;
uint8_t pendingKill;
```

`killProtected` indica que el proceso está dentro de una operación protegida.

`pendingKill` registra que se solicitó su terminación mientras esa protección estaba activa.

Si se solicita un `kill` sobre un proceso protegido, la terminación se difiere. El comando devuelve éxito, pero el proceso sigue apareciendo en `ps` hasta completar la operación.

Al finalizar correctamente la operación protegida, se desactiva `killProtected`. Si existía una terminación pendiente, se ejecuta mediante `killProcessImmediate()`.

Esto permite distinguir tres comportamientos:

- `killProcess()`: terminación individual, respetando la protección.
- `killProcessTree()`: terminación por árbol, respetando la protección individual de los procesos afectados.
- `killProcessImmediate()`: terminación inmediata, utilizada en situaciones que no pueden diferirse, como excepciones fatales.

La protección no impide que un proceso sea planificado o desalojado por el scheduler. Solamente modifica cuándo se hace efectiva una solicitud de terminación.

### 3.4 Context switch y scheduler

Se implementó Round Robin con quantum proporcional a la prioridad. Hay tres niveles:

| Prioridad | Nivel | Quantum |
|---|---|---|
| 0 | Baja | 1 tick |
| 1 | Normal | 2 ticks |
| 2 | Alta | 3 ticks |

El scheduler recorre los procesos listos de manera circular, en una única cola.

La prioridad determina la duración del quantum, pero no excluye a los procesos de prioridad inferior de la planificación. No hay colas separadas por nivel ni desalojo por prioridad, y ningún proceso sufre starvation.

La interrupción del timer guarda el contexto del proceso saliente y consulta al scheduler para decidir cuál debe ejecutarse.

El cambio se realiza restaurando el stack pointer del proceso entrante y retomando su ejecución mediante `iretq`.

Para los cambios voluntarios de contexto se utiliza una interrupción propia:

```text
int 0x81
```

De esta manera, `yield` y las operaciones bloqueantes no necesitan simular una interrupción de timer ni enviar un EOI innecesario.

Cuando no hay procesos listos, se ejecuta idle, que utiliza `hlt`.

### 3.5 Syscalls

Las llamadas al sistema utilizan:

```text
int 0x80
```

El número de syscall se transmite en `rax` y los argumentos en `rdi`, `rsi`, `rdx`, `rcx` y `r8`. El resultado vuelve en `rax`.

El kernel utiliza un dispatcher basado en una tabla de punteros a funciones.

Entre las syscalls agregadas se encuentran:

| Número | Syscall | Función |
|---|---|---|
| 13 | `SYS_KILL` | Terminación individual |
| 29 | `SYS_KILL_TREE` | Terminación por árbol |
| 30 | `SYS_SEM_WAIT_PROTECTED` | Espera protegida de semáforo |
| 31 | `SYS_SEM_POST_PROTECTED` | Post protegido de semáforo |

Las funciones de userland cuentan con wrappers en `syscalls.asm`.

Las syscalls inválidas devuelven un valor de error.

### 3.6 Memory managers

El kernel permite utilizar dos administradores de memoria.

**Free list**

Administrador propio basado en:

- Lista de bloques libres ordenada por direcciones.
- Política first fit.
- División de bloques durante la asignación.
- Coalescing de bloques contiguos durante la liberación.

**Buddy system**

Administrador basado en:

- Bloques cuyo tamaño es potencia de dos.
- Tamaño mínimo de bloque de 16 bytes.
- Listas doblemente enlazadas por tamaño.
- Bitmaps `alloc` y `split`.
- División y fusión de bloques buddy.

Ambos implementan la interfaz `MemoryManagerADT`.

**Memoria de userland**

Las operaciones `malloc` y `free` utilizan una capa del kernel que registra las asignaciones por proceso.

Cada asignación incorpora metadatos que identifican al dueño y permiten enlazarla en una lista.

Cuando un proceso termina, se liberan automáticamente las asignaciones pendientes asociadas a ese proceso.

Esta liberación ocurre sin depender de que el padre haya recolectado el zombie.

El heap del kernel comienza en `0x600000` y tiene un tamaño de 256 MB.

**Reserva de memoria para el kernel**

Las asignaciones de userland no pueden consumir los últimos 4 MB del heap (`KERNEL_RESERVE` en `userMemory.c`).

Luego de cada asignación de usuario se consulta el estado del memory manager. Si la memoria libre quedó por debajo de la reserva, o si ya no existe un bloque contiguo del tamaño de una pila (8 KB), la asignación se deshace y `malloc` devuelve `NULL`.

El chequeo se realiza después de asignar para contemplar el tamaño real consumido, que en el buddy system se redondea a una potencia de dos.

Las asignaciones internas del kernel (PCB, pila y argumentos) no pasan por esta capa y pueden utilizar la reserva. De esta forma, aunque un proceso agote la memoria disponible, la shell puede seguir creando procesos y es posible terminarlo con `kill` o Ctrl+C. Al terminar, su memoria se libera automáticamente.

### 3.7 Semáforos

Se implementó una tabla estática de hasta 64 semáforos con nombre.

Cada semáforo contiene:

- Contador.
- Cola FIFO de procesos esperando.
- Lock para proteger las estructuras internas.
- Registro de aperturas por proceso.

`semWait()` intenta adquirir un permiso. Si no hay permisos disponibles, el proceso queda bloqueado y cede la CPU.

`semPost()` entrega el permiso directamente al primer proceso de la cola, si existe uno esperando. En ese caso, no deja un permiso adicional disponible para otro proceso que llegue posteriormente.

No se fuerza un `yield` después de realizar `semPost()`.

Cuando un proceso termina mientras está esperando, se elimina de la cola. Si había recibido un permiso mediante un despertar pero todavía no completó la operación de espera, ese permiso puede transferirse al siguiente proceso.

Los semáforos comunes no tienen dueño del permiso adquirido y no implementan una devolución automática de todos los permisos cuando muere un proceso.

#### Operaciones protegidas

Se agregaron dos operaciones optativas:

```c
semWaitProtected(name)
semPostProtected(name)
```

`semWaitProtected()` llama a la operación de espera convencional y, cuando esta termina correctamente, marca al proceso como protegido.

`semPostProtected()` realiza el post y, si tiene éxito, desactiva la protección. Si el proceso tenía una terminación pendiente, la ejecuta.

Estas operaciones se utilizan específicamente en MVar.

No modifican el comportamiento de los semáforos convencionales utilizados por los tests de la cátedra.

### 3.8 Pipes y file descriptors

Cada proceso mantiene una tabla de hasta ocho file descriptors.

Por defecto:

- FD 0: stdin.
- FD 1: stdout.
- FD 2: stderr.

Los hijos heredan los descriptores estándar del padre.

El FD 2 apunta a la terminal, pero los programas no lo utilizan y los pipes solo redirigen stdin y stdout.

Cada pipe utiliza un buffer circular de 1024 bytes y mantiene contadores de lectores y escritores.

Se admite un máximo de 32 pipes.

**Lectura:** si el buffer está vacío y existen escritores, el proceso lector se bloquea. Si no quedan escritores y el buffer está vacío, devuelve EOF.

**Escritura:** si el buffer está lleno, el escritor espera. Si no quedan lectores, se devuelve un error o la cantidad de bytes escritos antes de detectar la situación.

Al terminar un proceso, se cierran sus file descriptors y se actualizan las referencias correspondientes.

También se implementaron pipes con nombre que permiten comunicar procesos no relacionados.

### 3.9 Drivers y shell

Se reutilizaron componentes del TP de Arquitectura, adaptados al nuevo kernel.

La lectura de teclado es bloqueante. Solo el proceso en foreground puede leer del teclado, los demás reciben EOF.

La shell admite:

- Comandos con argumentos.
- Ejecución foreground y background.
- Redirección mediante un pipe.
- Gestión de procesos.
- Ctrl+C para solicitar terminación.
- Ctrl+D para enviar EOF.

El driver de teclado no realiza el eco directamente. La visualización de los caracteres corresponde al programa que los recibe.

La shell también recolecta procesos finalizados en background y muestra mensajes de terminación.

### 3.10 MVar

Se implementó el problema de múltiples escritores y lectores sobre una única variable compartida.

Se utilizan dos semáforos:

```text
mvar_empty = 1
mvar_full  = 0
```

**Escritor:**

```text
Espera aleatoria
    ↓
waitProtected(EMPTY)
    ↓
Escribe una letra
    ↓
postProtected(FULL)
```

**Lector:**

```text
Espera aleatoria
    ↓
waitProtected(FULL)
    ↓
Lee y muestra el valor
    ↓
postProtected(EMPTY)
```

La variable compartida almacena un único carácter.

Cada escritor produce una letra según su identificador. Los lectores se identifican mediante `R1`, `R2`, etc.

#### Esperas aleatorias

Para implementar las esperas se utiliza el generador `GetUniform()` provisto por la cátedra y la syscall `sys_get_msec()`.

El tiempo se selecciona entre 100 y 1000 milisegundos:

```c
static void randWait(void) {
    uint64_t waitTime = MIN_WAIT_MS + GetUniform(MAX_WAIT_MS - MIN_WAIT_MS + 1);
    uint64_t start = sys_get_msec();

    while (sys_get_msec() - start < waitTime) {
    }
}
```

Es una espera activa basada en tiempo. Durante ella, el proceso sigue siendo preemptible por el scheduler.

#### Protección frente a terminación

La protección evita que una solicitud normal de terminación interrumpa la operación después de adquirir un permiso y antes del post correspondiente.

Por ejemplo:

```text
waitProtected(EMPTY)
    ↓
Se solicita kill
    ↓
pendingKill = 1
    ↓
Escribe la letra
    ↓
postProtected(FULL)
    ↓
Se ejecuta la terminación pendiente
```

De esta forma se evita que una solicitud de `kill` deje una operación de MVar incompleta en el caso normal.

La protección no es una implementación de `SEM_UNDO` ni supone que los semáforos contadores tengan dueño.

Tampoco impide la planificación de otros procesos mientras se ejecuta la operación.

El proceso principal de MVar crea los escritores y lectores y termina inmediatamente, dejando a sus hijos ejecutándose.

---

## 4. Pruebas realizadas

Las pruebas se ejecutaron con ambos administradores de memoria (`make` y `make buddy`).

### 4.1 Sincronización

Se ejecutó:

```bash
test_sync 100000 1
```

Tanto en foreground como en background.

En las pruebas realizadas se obtuvo:

```text
Final value: 0
```

### 4.2 MVar

Se ejecutó:

```bash
mvar 2 2
```

Se verificó que:

- Se crean dos escritores y dos lectores.
- Los lectores consumen las letras producidas.
- El programa creador termina sin interrumpir a sus hijos.
- La shell continúa disponible.

### 4.3 Terminación de un escritor

Se inició MVar y se terminó uno de los escritores utilizando `kill`.

El escritor restante siguió produciendo valores y los lectores continuaron consumiéndolos.

### 4.4 Terminación de un lector

Se inició MVar con dos lectores y se terminó uno de ellos.

El lector restante continuó consumiendo valores de los escritores.

### 4.5 Terminación individual

Se ejecutó `test_prio` en background y se terminó el proceso padre mediante `kill`.

Se verificó que los hijos continuaron ejecutándose y pasaron a tener PPID `-1`.

Esto confirmó que `kill` no realiza terminación recursiva.

### 4.6 Terminación por árbol

Se ejecutó `test_prio` en background y posteriormente:

```bash
killtree <pid>
```

Se verificó que desaparecieron el proceso padre y sus descendientes.

### 4.7 Terminación diferida

Se realizaron pruebas temporales donde un escritor de MVar solicitaba su propia terminación inmediatamente después de adquirir el permiso protegido.

Se probaron ambas rutas:

```c
sys_kill(sys_getpid());
```

```c
sys_kill_tree(sys_getpid());
```

En los escenarios probados, el escritor continuó ejecutando hasta completar el post, luego terminó y los procesos restantes continuaron funcionando.

El código temporal utilizado para estas pruebas se retiró antes de dejar la versión definitiva.

Estas pruebas comprueban escenarios concretos de ejecución, pero no constituyen una verificación formal de todas las intercalaciones posibles.

### 4.8 Test nativo del memory manager

Se ejecutó un test del memory manager compilado en el host con AddressSanitizer y UndefinedBehaviorSanitizer:

```bash
make mm-native
make mm-native MM=buddy
```

Verifica alineación, liberaciones inválidas y dobles, fusión de bloques y un stress aleatorio de 200000 operaciones comprobando el contenido de cada bloque. Ambos administradores terminan con `OK` y vuelven a su estado inicial al liberar todo.

---

## 5. Limitaciones

### Procesos y memoria

- Todos los procesos se ejecutan en ring 0 y comparten el espacio de direcciones.
- No existe aislamiento de memoria entre procesos.
- Cada proceso posee una pila fija de 8 KB.
- No se implementó detección de stack overflow mediante páginas de guarda.
- El máximo de procesos simultáneos es 64, incluyendo idle y shell.
- El heap del kernel tiene tamaño fijo de 256 MB.
- La memoria asignada por `malloc` pertenece al proceso que la solicitó.
- Dos instancias simultáneas de determinados tests pueden interferir al utilizar variables globales compartidas.
- El tamaño de la reserva del kernel es fijo (4 MB) y no es configurable en tiempo de ejecución.
- Con la memoria de usuario agotada, los programas que utilizan `malloc` (por ejemplo `ps`) fallan hasta que se libere memoria.
- La reserva limita el total consumido por userland, pero no impone un límite por proceso.
- Si `test_mm` recibe un valor mayor a la memoria libre, muestra una advertencia y continúa. En ese caso puede quedar esperando memoria indefinidamente. Se termina con Ctrl+C o `kill` y su memoria se libera automáticamente.
- Dos instancias simultáneas de `test_mm` con valores grandes pueden quedar ambas esperando memoria que la otra retiene.

### Semáforos y sincronización

- Se admiten hasta 64 semáforos con nombre.
- Los semáforos convencionales no son robustos y no devuelven automáticamente permisos adquiridos al morir un proceso.
- La protección de MVar se aplica solamente a las operaciones que utilizan las variantes protegidas.
- Una excepción fatal puede terminar inmediatamente un proceso aunque esté protegido.
- Una falla de `semPostProtected()` no garantiza recuperar automáticamente el estado de la operación.
- La implementación no ofrece una garantía general de recuperación ante cualquier fallo durante una sección crítica.

### Pipes y shell

- Se admiten hasta 32 pipes.
- Cada pipe tiene un buffer de 1024 bytes.
- Cada proceso tiene hasta ocho file descriptors.
- Solo se admite un pipe por línea de comandos.
- La terminal es compartida y las salidas en background pueden mezclarse con el texto ingresado.
- Solamente el proceso con acceso al foreground puede leer desde el teclado.
- Los nombres de pipes y semáforos tienen como máximo 31 caracteres.

### MVar

- Se admiten hasta 26 escritores y 26 lectores.
- La espera aleatoria se implementa mediante consulta activa del reloj.
- Las instancias simultáneas de MVar comparten la misma variable global y los mismos nombres de semáforos, por lo que no están aisladas entre sí.
- La protección de terminación está pensada para las operaciones concretas del programa, no para actuar como mecanismo general de transacciones.

### Excepciones

Se manejan las excepciones:

- División por cero (`#DE`).
- Instrucción inválida (`#UD`).

Una excepción en un proceso del sistema como shell o idle provoca la detención del sistema.

No se implementó manejo recuperable de todas las excepciones de CPU.

---

## 6. Problemas encontrados y soluciones

| Problema | Solución |
|---|---|
| Pantalla negra al compilar fuera de la imagen de la cátedra | Se corrigió el enlazado de userland utilizando `-Wl,--build-id=none` |
| Los cambios voluntarios de contexto afectaban el manejo del timer | Se incorporó `int 0x81` para cambios voluntarios |
| Era posible intentar matar o bloquear procesos esenciales | Se agregaron validaciones sobre shell e idle |
| Al morir un proceso quedaban asignaciones de memoria pendientes | Se incorporó seguimiento de asignaciones por proceso y liberación automática |
| Se podían desbloquear procesos que esperaban recursos por causas diferentes | Se agregó `manuallyBlocked` para distinguir bloqueos manuales |
| Un glifo de la terminal se visualizaba incorrectamente | Se corrigió su representación en la fuente |
| `test_mm` podía intentar utilizar una cantidad excesiva de memoria | Se agregó una advertencia cuando el valor supera la memoria libre. La reserva de memoria del kernel garantiza que el sistema siga respondiendo |
| Ctrl+C podía dejar descendientes del trabajo en foreground ejecutándose | Se incorporó terminación de los procesos del trabajo en foreground |
| No existía una operación separada para terminar árboles de procesos | Se agregó `killtree`, manteniendo `kill` como terminación individual |
| Una solicitud de `kill` podía interrumpir una operación de MVar después de adquirir un permiso | Se implementaron operaciones protegidas y terminación diferida mediante `pendingKill` |
| Era necesario introducir esperas aleatorias basadas en tiempo | Se utilizó `GetUniform()` junto con `sys_get_msec()` |
| Las modificaciones de ramas diferentes produjeron conflictos en las definiciones de syscalls | Se unificaron las declaraciones y asignaron IDs distintos para `killtree` y semáforos protegidos |
| La integración de ramas modificó la lógica de terminación | Se revisaron y separaron las funciones `killProcess`, `killProcessTree` y `killProcessImmediate` |
| Un proceso podía consumir todo el heap e impedir la creación de nuevos procesos, incluido `kill` | Se reservaron 4 MB del heap para uso exclusivo del kernel |

---

## 7. Código de terceros y uso de inteligencia artificial

### 7.1 Código de terceros

**Tests de la cátedra**

Se utilizaron los tests `test_mm`, `test_proc`, `test_prio`, `test_sync` y sus utilidades.

Se adaptaron a las interfaces del kernel mediante `Userland/tests/syscall.c`, con los siguientes ajustes específicos:

- `test_mm`: muestra una advertencia cuando el valor pedido supera la memoria libre.
- `test_proc`: limita a 64 la cantidad de procesos, para evitar desbordar la pila del proceso con argumentos grandes.
- `test_proc`: si falla al crear, matar, bloquear o desbloquear uno de sus hijos, mata y espera a los que siguen vivos antes de terminar. Así no quedan procesos huérfanos ocupando la tabla de procesos ni hace falta terminarlos manualmente desde la shell.

**Kernel base**

Se reutilizaron componentes de x64BareBones, Pure64 y BMFS.

**Buddy system**

La estructura general de listas por tamaño y bitmaps se basó en el buddy allocator de xv6:

https://github.com/mit-pdos/xv6-riscv-fall19/blob/alloc/kernel/buddy.c

La implementación fue adaptada a la interfaz del trabajo práctico.

**Free list**

La organización mediante first fit, división y coalescing se basó conceptualmente en la estrategia `heap_4` de FreeRTOS:

https://www.freertos.org/Documentation/02-Kernel/02-Kernel-features/09-Memory-management/01-Memory-management

### 7.2 Uso de inteligencia artificial

Durante el desarrollo se utilizaron **ChatGPT, Claude y Gemini** como herramientas de apoyo.

Las herramientas se utilizaron para:

- Analizar alternativas de diseño.
- Comprender el funcionamiento del scheduler, semáforos, pipes e interrupciones.
- Revisar la sincronización de procesos.
- Analizar errores de compilación y ejecución.
- Interpretar advertencias del análisis estático.
- Proponer casos de prueba.
- Revisar la integración de funcionalidades desarrolladas en distintas ramas.
- Colaborar con la organización y redacción de la documentación.

Las propuestas de estas herramientas fueron evaluadas, revisadas y probadas antes de su incorporación.

Las decisiones finales de diseño e integración corresponden al equipo.

---

## Autores
66927 Brizuela, Manuel mabrizuela@itba.edu.ar <br />
66836 Costanza, Felipe Andrés fcostanza@itba.edu.ar <br />
66842 Fernandez Binetti, Martina María mfernandezbinetti@itba.edu.ar <br />
