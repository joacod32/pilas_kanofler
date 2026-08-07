#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TARIFA_HORA 10

typedef struct {
    int num;
    char placa[20];
    int hrEntrada;
    int hrSalida;
} tipoCoche;

typedef struct Pila {
    tipoCoche dato;
    struct Pila *sig;
} tipoPila;

typedef tipoPila *tipoPilaPtr;

int vacia(tipoPilaPtr tope) {
    return tope == NULL;
}

int insertar(tipoPilaPtr *tope, tipoCoche coche) {
    tipoPilaPtr nuevo = (tipoPilaPtr)malloc(sizeof(tipoPila));

    if (nuevo == NULL) {
        return 0;
    }

    nuevo->dato = coche;
    nuevo->sig = *tope;
    *tope = nuevo;
    return 1;
}

int eliminar(tipoPilaPtr *tope, tipoCoche *coche) {
    tipoPilaPtr temp;

    if (vacia(*tope)) {
        return 0;
    }

    temp = *tope;
    *coche = temp->dato;
    *tope = temp->sig;
    free(temp);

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

void registrarEntrada(tipoPilaPtr *estacionamiento, int *siguienteTicket) {
    tipoCoche coche;

    coche.num = (*siguienteTicket)++;
    printf("Placa: ");
    scanf("%19s", coche.placa);
    coche.hrEntrada = leerEntero("Hora de entrada (0-23): ", 0, 23);
    coche.hrSalida = -1;

    if (!insertar(estacionamiento, coche)) {
        printf("No hay memoria para registrar el coche.\n");
        return;
    }

    printf("\nTicket\n");
    printf("Numero de coche: %d\n", coche.num);
    printf("Placa: %s\n", coche.placa);
    printf("Hora de entrada: %d:00\n\n", coche.hrEntrada);
}

int retirarPorTicket(tipoPilaPtr *estacionamiento, int ticket, tipoCoche *retirado) {
    tipoPilaPtr auxiliar = NULL;
    tipoCoche actual;
    int encontrado = 0;

    while (!vacia(*estacionamiento)) {
        eliminar(estacionamiento, &actual);
        if (actual.num == ticket) {
            *retirado = actual;
            encontrado = 1;
            break;
        }
        insertar(&auxiliar, actual);
    }

    while (!vacia(auxiliar)) {
        eliminar(&auxiliar, &actual);
        insertar(estacionamiento, actual);
    }

    return encontrado;
}

void registrarSalida(tipoPilaPtr *estacionamiento, int *ingresosDia) {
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

void consultarCoche(tipoPilaPtr estacionamiento) {
    int ticket;
    tipoPilaPtr actual;

    if (vacia(estacionamiento)) {
        printf("No hay coches en el estacionamiento.\n");
        return;
    }

    ticket = leerEntero("Numero de ticket: ", 1, 1000000);

    for (actual = estacionamiento; actual != NULL; actual = actual->sig) {
        if (actual->dato.num == ticket) {
            printf("Coche encontrado: ticket %d, placa %s, entrada %d:00\n",
                   actual->dato.num, actual->dato.placa, actual->dato.hrEntrada);
            return;
        }
    }

    printf("No existe un coche con ese ticket.\n");
}

void listarCoches(tipoPilaPtr estacionamiento) {
    tipoPilaPtr actual;

    if (vacia(estacionamiento)) {
        printf("No hay coches en el estacionamiento.\n");
        return;
    }

    printf("\nCoches en el estacionamiento (tope a base):\n");
    for (actual = estacionamiento; actual != NULL; actual = actual->sig) {
        printf("Ticket: %d | Placa: %s | Entrada: %d:00\n",
               actual->dato.num, actual->dato.placa, actual->dato.hrEntrada);
    }
    printf("\n");
}

void guardarPendientes(tipoPilaPtr estacionamiento, const char *nombreArchivo) {
    FILE *archivo;
    tipoPilaPtr actual;

    if (vacia(estacionamiento)) {
        return;
    }

    archivo = fopen(nombreArchivo, "w");
    if (archivo == NULL) {
        printf("No se pudo guardar el archivo.\n");
        return;
    }

    fprintf(archivo, "Ticket,Placa,HoraEntrada\n");
    for (actual = estacionamiento; actual != NULL; actual = actual->sig) {
        fprintf(archivo, "%d,%s,%d\n",
                actual->dato.num, actual->dato.placa, actual->dato.hrEntrada);
    }

    fclose(archivo);
    printf("Coches pendientes guardados en %s\n", nombreArchivo);
}

void liberarPila(tipoPilaPtr *tope) {
    tipoCoche descartado;

    while (!vacia(*tope)) {
        eliminar(tope, &descartado);
    }
}

void mostrarMenu(void) {
    printf("\n--- Estacionamiento con pila dinamica ---\n");
    printf("1. Entrada de coche\n");
    printf("2. Salida de coche\n");
    printf("3. Consulta de un coche\n");
    printf("4. Listado de coches\n");
    printf("5. Entradas de dinero por dia\n");
    printf("6. Salir\n");
}

int main(void) {
    tipoPilaPtr estacionamiento = NULL;
    int opcion;
    int siguienteTicket = 1;
    int ingresosDia = 0;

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
                guardarPendientes(estacionamiento, "coches_pendientes_dinamico.csv");
                liberarPila(&estacionamiento);
                printf("Fin del programa.\n");
                break;
        }
    } while (opcion != 6);

    return 0;
}
