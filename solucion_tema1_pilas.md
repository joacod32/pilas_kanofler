# Solucion - Tema 1: Pilas

Fuente revisada: `C:\Users\Isaac\Downloads\Tema1-Pilas.pdf`.

## Ejercicio: Infija a postfija

| Infija | Postfija |
| --- | --- |
| `A+B` | `AB+` |
| `A+B-C` | `AB+C-` |
| `(A+B)*(C-D)` | `AB+CD-*` |
| `A$B*C-D+E/F/(G+H)` | `AB$C*D-EF/GH+/+` |
| `((A+B)*C-(D-E))$(F+G)` | `AB+C*DE--FG+$` |
| `A-B/(C*D$E)` | `ABCDE$*/-` |

## Ejercicio: Infija a prefija

| Infija | Prefija |
| --- | --- |
| `A+B` | `+AB` |
| `A+B-C` | `-+ABC` |
| `(A+B)*(C-D)` | `*+AB-CD` |
| `A$B*C-D+E/F/(G+H)` | `+-*$ABCD//EF+GH` |
| `((A+B)*C-(D-E))$(F+G)` | `$-*+ABC-DE+FG` |
| `A-B/(C*D$E)` | `-A/B*C$DE` |

## Evaluacion del ejemplo postfijo

Expresion: `2 3 + 4 2 - *`

1. `2 3 +` produce `5`.
2. `4 2 -` produce `2`.
3. `5 2 *` produce `10`.

Resultado final: `10`.

## Ejercicio: Estacionamiento con pila estatica

Archivo resuelto: `estacionamiento_estatico.c`.

El programa usa la estructura pedida:

```c
typedef struct {
    int num;
    char placa[20];
    int hrEntrada;
    int hrSalida;
} tipoCoche;

typedef struct {
    int tope;
    tipoCoche elementos[TAM];
} tipoPila;
```

Incluye menu para entrada, salida, consulta, listado, entradas de dinero por dia y salida del sistema. Cobra `$10` por hora completa; si la hora de salida es menor que la de entrada, considera que el coche sale al dia siguiente. Si quedan coches al salir, los guarda en `coches_pendientes_estatico.csv`.

Compilar:

```bash
gcc estacionamiento_estatico.c -o estacionamiento_estatico
```

## Ejercicio: Estacionamiento con pila dinamica

Archivo resuelto: `estacionamiento_dinamico.c`.

El programa usa nodos enlazados:

```c
typedef struct Pila {
    tipoCoche dato;
    struct Pila *sig;
} tipoPila;
```

Tiene las mismas funcionalidades que la version estatica. En las salidas, si el coche no esta en el tope, usa una pila auxiliar para retirar temporalmente los coches superiores y luego restaurarlos. Si quedan coches al salir, los guarda en `coches_pendientes_dinamico.csv`.

Compilar:

```bash
gcc estacionamiento_dinamico.c -o estacionamiento_dinamico
```
