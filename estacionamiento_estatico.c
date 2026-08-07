#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM 50
#define TARIFA_HORA 10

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

void inicializar(tipoPila *pila) {
    pila->tope = -1;
}

int vacia(tipoPila pila) {
    return pila.tope == -1;
}

int llena(tipoPila pila) {
    return pila.tope == TAM - 1;
}

int push(tipoPila *pila, tipoCoche coche) {
    if (llena(*pila)) {
        return 0;
    }
    pila->elementos[++pila->tope] = coche;
    return 1;
}

int pop(tipoPila *pila, tipoCoche *coche) {
    if (vacia(*pila)) {
        return 0;
    }
    *coche = pila->elementos[pila->tope--];
    return 1;
}

int leerEntero(const char *mensaje, int minimo, int maximo) {
    int valor;

    do {
        printf("%s", mensaje);
        if (scanf("%d", &valor) != 1) {
            while (getchar() != '\n') {
            }
            valor = minimo - 1;
        }
    } while (valor < minimo || valor > maximo);

    return valor;
}

int calcularHoras(int entrada, int salida) {
    if (salida < entrada) {
        salida += 24;
    }
    return salida - entrada;
}

void registrarEntrada(tipoPila *estacionamiento, int *siguienteTicket) {
    tipoCoche coche;

    if (llena(*estacionamiento)) {
        printf("El estacionamiento esta lleno.\n");
        return;
    }

    coche.num = (*siguienteTicket)++;
    printf("Placa: ");
    scanf("%19s", coche.placa);
    coche.hrEntrada = leerEntero("Hora de entrada (0-23): ", 0, 23);
    coche.hrSalida = -1;

    push(estacionamiento, coche);

    printf("\nTicket\n");
    printf("Numero de coche: %d\n", coche.num);
    printf("Placa: %s\n", coche.placa);
    printf("Hora de entrada: %d:00\n\n", coche.hrEntrada);
}

int retirarPorTicket(tipoPila *estacionamiento, int ticket, tipoCoche *retirado) {
    tipoPila auxiliar;
    tipoCoche actual;
    int encontrado = 0;

    inicializar(&auxiliar);

    while (!vacia(*estacionamiento)) {
        pop(estacionamiento, &actual);
        if (actual.num == ticket) {
            *retirado = actual;
            encontrado = 1;
            break;
        }
        push(&auxiliar, actual);
    }

    while (!vacia(auxiliar)) {
        pop(&auxiliar, &actual);
        push(estacionamiento, actual);
    }

    return encontrado;
}

void registrarSalida(tipoPila *estacionamiento, int *ingresosDia) {
    int ticket;
    int horas;
    int costo;
    tipoCoche coche;

    if (vacia(*estacionamiento)) {
        printf("No hay coches en el estacionamiento.\n");
        return;
    }

    ticket = leerEntero("Numero de ticket: ", 1, 1000000);

    if (!retirarPorTicket(estacionamiento, ticket, &coche)) {
        printf("No existe un coche con ese ticket.\n");
        return;
    }

    coche.hrSalida = leerEntero("Hora de salida (0-23): ", 0, 23);
    horas = calcularHoras(coche.hrEntrada, coche.hrSalida);
    costo = horas * TARIFA_HORA;
    *ingresosDia += costo;

    printf("\nSalida\n");
    printf("Ticket: %d\n", coche.num);
    printf("Placa: %s\n", coche.placa);
    printf("Entrada: %d:00\n", coche.hrEntrada);
    printf("Salida: %d:00\n", coche.hrSalida);
    printf("Horas completas: %d\n", horas);
    printf("Total a pagar: $%d\n\n", costo);
}

void consultarCoche(tipoPila estacionamiento) {
    int ticket;
    int i;

    if (vacia(estacionamiento)) {
        printf("No hay coches en el estacionamiento.\n");
        return;
    }

    ticket = leerEntero("Numero de ticket: ", 1, 1000000);

    for (i = estacionamiento.tope; i >= 0; i--) {
        tipoCoche coche = estacionamiento.elementos[i];
        if (coche.num == ticket) {
            printf("Coche encontrado: ticket %d, placa %s, entrada %d:00\n",
                   coche.num, coche.placa, coche.hrEntrada);
            return;
        }
    }

    printf("No existe un coche con ese ticket.\n");
}

void listarCoches(tipoPila estacionamiento) {
    int i;

    if (vacia(estacionamiento)) {
        printf("No hay coches en el estacionamiento.\n");
        return;
    }

    printf("\nCoches en el estacionamiento (tope a base):\n");
    for (i = estacionamiento.tope; i >= 0; i--) {
        tipoCoche coche = estacionamiento.elementos[i];
        printf("Ticket: %d | Placa: %s | Entrada: %d:00\n",
               coche.num, coche.placa, coche.hrEntrada);
    }
    printf("\n");
}

void guardarPendientes(tipoPila estacionamiento, const char *nombreArchivo) {
    FILE *archivo;
    int i;

    if (vacia(estacionamiento)) {
        return;
    }

    archivo = fopen(nombreArchivo, "w");
    if (archivo == NULL) {
        printf("No se pudo guardar el archivo.\n");
        return;
    }

    fprintf(archivo, "Ticket,Placa,HoraEntrada\n");
    for (i = estacionamiento.tope; i >= 0; i--) {
        tipoCoche coche = estacionamiento.elementos[i];
        fprintf(archivo, "%d,%s,%d\n", coche.num, coche.placa, coche.hrEntrada);
    }

    fclose(archivo);
    printf("Coches pendientes guardados en %s\n", nombreArchivo);
}

void mostrarMenu(void) {
    printf("\n--- Estacionamiento con pila estatica ---\n");
    printf("1. Entrada de coche\n");
    printf("2. Salida de coche\n");
    printf("3. Consulta de un coche\n");
    printf("4. Listado de coches\n");
    printf("5. Entradas de dinero por dia\n");
    printf("6. Salir\n");
}

int main(void) {
    tipoPila estacionamiento;
    int opcion;
    int siguienteTicket = 1;
    int ingresosDia = 0;

    inicializar(&estacionamiento);

    do {
        mostrarMenu();
        opcion = leerEntero("Opcion: ", 1, 6);

        switch (opcion) {
            case 1:
                registrarEntrada(&estacionamiento, &siguienteTicket);
                break;
            case 2:
                registrarSalida(&estacionamiento, &ingresosDia);
                break;
            case 3:
                consultarCoche(estacionamiento);
                break;
            case 4:
                listarCoches(estacionamiento);
                break;
            case 5:
                printf("Entradas del dia: $%d\n", ingresosDia);
                break;
            case 6:
                guardarPendientes(estacionamiento, "coches_pendientes_estatico.csv");
                printf("Fin del programa.\n");
                break;
        }
    } while (opcion != 6);

    return 0;
}
