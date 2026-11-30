#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX 50

typedef struct {
    char nombre[50];
    char correo[50];
    int tarjeta;
    int dias_pasados;
} Usuario;

typedef struct NodoHistorial {
    int tarjeta;
    char fecha[20];
    struct NodoHistorial *siguiente;
} NodoHistorial;

Usuario *lista_usuarios = NULL;
int cantidad_usuarios = 0;
NodoHistorial *inicio = NULL;
Usuario pila[MAX];
int cima = -1;
int numero_boleto = 1;

int pila_llena();
int pila_vacia();
void agregar_historial(int tarjeta);
void pasar_tarjeta();
void pago_boleto();
void registrar_usuario();
void ver_usuarios();
void mostrar_historial();
void deshacer_registro();

int pila_llena() {
    return cima >= MAX - 1;
}

int pila_vacia() {
    return cima < 0;
}

void agregar_historial(int tarjeta) {
    NodoHistorial *nuevo = (NodoHistorial*)malloc(sizeof(NodoHistorial));
    nuevo->tarjeta = tarjeta;
    
time_t ahora = time(NULL);
strftime(nuevo->fecha, sizeof(nuevo->fecha), "%d/%m/%Y", localtime(&ahora));
    
nuevo->siguiente = NULL;
    
if (inicio == NULL) {
inicio = nuevo;
    } else {
        NodoHistorial *temp = inicio;
        while (temp->siguiente != NULL) {
            temp = temp->siguiente;
        }
        temp->siguiente = nuevo;
    }
printf("historial registrado.\n\n");
}

void pasar_tarjeta() {
    int tarjeta;
printf("NUMERO DE TARJETA : ");
scanf("%d", &tarjeta);
    
while (tarjeta < 10000 || tarjeta > 99999) {
printf("error: debe ser de 5 numeros. Intenta de nuevo: ");
scanf("%d", &tarjeta);
}
    
printf("tarjeta leida.\n\n");
    
printf("---------------------------------\n");
printf("    ESTACION INDIOS VERDES\n");
printf("NUMERO DE TARJETA: %d\n", tarjeta);
printf("NUMERO DE BOLETO:  #%d\n", numero_boleto++);
printf("TREN:  1\n");
printf("---------------------------------\n\n");
    
    agregar_historial(tarjeta);
}

void pago_boleto() {
    int num_boleto, destino;
    float precio, pago, cambio, falta;
    
printf("---------------------\n");
printf("   PAGO DE BOLETO\n");
printf("---------------------\n");
    
printf("NUMERO DE BOLETO: ");
scanf("%d", &num_boleto);
    
if (num_boleto < 1 || num_boleto >= numero_boleto) {
printf("\nNO ESTA EN EXISTENCIA\n");
printf("1. intentar de nuevo\n");
printf("0. salir\n");
printf("ELIGE UNA OPCION: ");
int op;
scanf("%d", &op);
if (op == 1) {
pago_boleto();
} else {
printf("Saliendo...\n\n");
}
    return;
}
    
printf("\nDESTINOS:\n");
printf("1 - ajolote    $30\n");
printf("2 - mamut      $40\n");
printf("3 - quetzal    $50\n");
printf("0 - salir\n");
    
printf("\nELIGE DESTINO: ");
scanf("%d", &destino);
    
if (destino == 0) {
printf("Saliendo.\n\n");
    return;
}
    
while (destino < 1 || destino > 3) {
printf("opcion no valida. elige 1, 2, 3 o 0 para salir: ");
scanf("%d", &destino);
if (destino == 0) {
printf("saliendo.\n\n");
    return;
}
}
    
switch(destino) {
case 1: precio = 30.00; break;
case 2: precio = 40.00; break;
case 3: precio = 50.00; break;
}
    
printf("\nEL PRECIO ES: $%.2f\n", precio);
    
do {
printf("PAGO: $");
scanf("%f", &pago);
 
if (pago < precio) {
falta = precio - pago;
printf("faltan: $%.2f. por favor complete el pago.\n", falta);
}
} while (pago < precio);
    
if (pago == precio) {
printf("\ngracias por su pago! disfrute su viaje.\n\n");
} else {
cambio = pago - precio;
printf("\nsu cambio es: $%.2f\n", cambio);
printf("gracias por su pago! disfrute su viaje.\n\n");
}
}

void registrar_usuario() {
    lista_usuarios = (Usuario*)realloc(lista_usuarios, (cantidad_usuarios + 1) * sizeof(Usuario));
    Usuario *u = &lista_usuarios[cantidad_usuarios];

printf("NOMBRE: ");
getchar();
fgets(u->nombre, 50, stdin);
u->nombre[strcspn(u->nombre, "\n")] = 0;

printf("CORREO: ");
scanf("%s", u->correo);
    
while (strchr(u->correo, '@') == NULL) {
printf("error: el correo debe contener @\n");
printf("CORREO: ");
scanf("%s", u->correo);
}

printf("NUMERO DE TARJETA ,INGRESA 5 NUMEROS: ");
scanf("%d", &u->tarjeta);
    
while (u->tarjeta < 10000 || u->tarjeta > 99999) {
printf("error: debe ser de 5 digitos. intenta de nuevo: ");
scanf("%d", &u->tarjeta);
}

printf("DIAS QUE HAS PASADO: ");
scanf("%d", &u->dias_pasados);
    
while (u->dias_pasados < 0) {
printf("error: los dias no pueden ser negativos. intenta de nuevo: ");
scanf("%d", &u->dias_pasados);
}

if (!pila_llena()) {
pila[cima + 1] = *u;
cima++;
} else {
printf("pila llena, no se pudo registrar.\n");
}

cantidad_usuarios++;
printf("usuario registrado correctamente.\n\n");
}

void ver_usuarios() {
printf("-----GESTION DE REPORTES -----\n");
if (cantidad_usuarios == 0) {
printf("sin registros.\n\n");
    return;
}
    
for (int i = 0; i < cantidad_usuarios; i++) {
printf("\nusuario N°%d\n", i + 1);
printf("nombre: %s\n", lista_usuarios[i].nombre);
printf("correo: %s\n", lista_usuarios[i].correo);
printf("tarjeta: %d\n", lista_usuarios[i].tarjeta);
printf("dias: %d\n", lista_usuarios[i].dias_pasados);
}
printf("\n");
}

void mostrar_historial() {
printf("---- VER HISTORIAL ----\n");
if (inicio == NULL) {
printf("sin registros en el historial.\n\n");
    return;
}
    
    NodoHistorial *temp = inicio;
    int i = 1;
while (temp != NULL) {
printf("%d. tarjeta: %d | fecha: %s\n", i, temp->tarjeta, temp->fecha);
temp = temp->siguiente;
i++;
}
printf("\n");
}

void deshacer_registro() {
if (pila_vacia()) {
printf("nada que deshacer.\n\n");
    return;
}

printf("deshacer: %s\n", pila[cima].nombre);
    
    cantidad_usuarios--;
    cima--;
    
if (cantidad_usuarios > 0) {
lista_usuarios = (Usuario*)realloc(lista_usuarios, cantidad_usuarios * sizeof(Usuario));
} else {
free(lista_usuarios);
lista_usuarios = NULL;
}
    
printf("registro eliminado.\n\n");
}

int main() {
    int opcion;
    printf("\n    ESTACION DE TREN   INDIOS VERDES\n\n");
    
do {
printf("======MENU =====\n");
printf("1. ¿tienes tarjeta?\n");
printf("2. pasar numero de tarjeta para obtener boleto\n");
printf("3. pago de boleto\n");
printf("4. registrarse\n");
printf("5. gestionar reportes\n");
printf("6. ver historial\n");
printf("7. deshacer ultimo registro\n");
printf("0. salir\n");
printf("ELIGE UNA OPCION: ");
scanf("%d", &opcion);
printf("\n");

switch(opcion) {
case 1: {
int r;
printf("¿tienes tarjeta? (1.SI  0.NO): ");
scanf("%d", &r);
if (r == 1) {
int tarjeta;
printf("NUMERO DE TARJETA: ");
scanf("%d", &tarjeta);
while (tarjeta < 10000 || tarjeta > 99999) {
printf("error: debe ser de 5 digitos. intenta de nuevo: ");
scanf("%d", &tarjeta);
}
printf("tarjeta leida.\n\n");

printf("---------------------------------\n");
printf("    ESTACION INDIOS VERDES\n");
printf("NUMERO DE TARJETA: %d\n", tarjeta);
printf("NUMERO DE BOLETO:  #%d\n", numero_boleto++);
printf("TREN:  1\n");
printf("---------------------------------\n\n");
 
agregar_historial(tarjeta);
} else {
int reg;
printf("¿quieres registrarte? (1.SI  0.NO): ");
scanf("%d", &reg);
if (reg == 1) {
registrar_usuario();
} else {
printf("saliendo.\n\n");
}
}
break;
}
case 2:
pasar_tarjeta();
break;
case 3:
pago_boleto();
break;
case 4:
registrar_usuario();
break;
case 5:
ver_usuarios();
break;
case 6:
mostrar_historial();
break;
case 7:
deshacer_registro();
break;
case 0:
free(lista_usuarios);
while (inicio != NULL) {
NodoHistorial *temp = inicio;
inicio = inicio->siguiente;
free(temp);
}
printf("memoria liberada. adios.\n");
break;
default:
printf("opción no valida.\n\n");
break;
}
} while (opcion != 0);
    
    return 0;
}
