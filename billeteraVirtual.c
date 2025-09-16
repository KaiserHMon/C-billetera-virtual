#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include "colaHistorial.h"

typedef char tString[50];

typedef struct{
	tString apellidoNombre;
	bool estadoCuenta; /* (true = creado / false = no creado) */
	int dni;
	float montoCuenta;
	int cvu; /* (aleatorio) */
	tString correoElectronico;
}tRegCuenta;


/* Menus */
void menuRegistro();
void menuPrincipal();

void regresarMenuPrincipal();


/* Archivos binarios */
void abrirArchivoEscritura();
void escribirArchivo();
void ingresarCuenta();

void abrirArchivoLectura();
void leerArchivo();

void abrirArchivoModif();
void modificarMonto(float);

void cerrarArchivo();


/* Operaciones */
void consultarDatos();
void ingresarDinero(); 
void transferirDinero();
void extraerDinero();


/* Variables globales */
tColaHistorial historial;
tDatosHistorial datosHistorial;
tRegCuenta cuenta;
FILE * archivoCuenta, * archivoHistorial;
float ingreso, transferencia, extraccion;
int eleccionMenu, contadorHistorial, cvuFicticio;


int main(){
	eleccionMenu = -1;
	contadorHistorial = 0;
	inicializarCola(&historial);
	
	/* Se comprueba si existe una cuenta */
    abrirArchivoLectura(); 
    cerrarArchivo();
    
    if (cuenta.estadoCuenta == true) {
        printf("Bienvenido de nuevo, %s!\n", cuenta.apellidoNombre);
        menuPrincipal();
    } else {
        menuRegistro();
    }
	    
    return 0;
}


/* MENU REGISTRO */
void menuRegistro(){
    abrirArchivoEscritura();
    escribirArchivo();
    cerrarArchivo();
    menuPrincipal();
}

/* Apertura y escritura del archivo */
void abrirArchivoEscritura(){
	archivoCuenta = fopen("cuentaBancaria.dat", "wb");
	if(archivoCuenta == NULL){
		printf("No se pudo abrir el archivo");
	}
}

void ingresarCuenta(){
	printf("Ingrese los datos de su cuenta\n");
	
	printf("\nIngrese su Apellido y Nombre: ");
	fflush(stdin);
	scanf("%[^\n]s", cuenta.apellidoNombre);
	printf("\nIngrese su DNI: ");
	scanf("%d", &cuenta.dni);
	printf("\nIngrese su correo electronico: ");
	fflush(stdin);
	scanf("%[^\n]s", cuenta.correoElectronico);
	
	cuenta.montoCuenta = 0.00;
	cuenta.estadoCuenta = true;
	cuenta.cvu = rand() % 100000000;
}

void escribirArchivo(){
	if(cuenta.estadoCuenta == false){
		ingresarCuenta();
	}
	fwrite(&cuenta, sizeof(tRegCuenta), 1, archivoCuenta);
	printf("\n\nCUENTA CREADA!!\n\n");
}


/* Apertura de archivo para lectura y escritura */
void abrirArchivoModif(){
	archivoCuenta = fopen("cuentaBancaria.dat", "r+b");
	if(archivoCuenta == NULL){
		printf("No se pudo abrir el archivo");
		exit(EXIT_FAILURE);
	}
}

/* MODIFICAR MONTO ACTUAL */
void modificarMonto(float nuevoMonto){
    fseek(archivoCuenta, 0, SEEK_SET);
    if (fread(&cuenta, sizeof(tRegCuenta), 1, archivoCuenta) == 1){
        cuenta.montoCuenta = nuevoMonto;

        fseek(archivoCuenta, 0, SEEK_SET);
        fwrite(&cuenta, sizeof(tRegCuenta), 1, archivoCuenta);
        
    } else{
        printf("Error al leer el registro del archivo\n");
    }
}


/* Apertura y lectura del archivo */
void abrirArchivoLectura(){
    archivoCuenta = fopen("cuentaBancaria.dat", "rb");
    if (archivoCuenta != NULL) { 
        leerArchivo();
    } else {
        cuenta.estadoCuenta = false;
    }
}

void leerArchivo(){
	if(fread(&cuenta, sizeof(tRegCuenta), 1, archivoCuenta) != 1){
        printf("No se encontraron datos previos. Sera necesario registrar una cuenta.\n");
        cuenta.estadoCuenta = false;
    }
}


/* Cerrar archivo */
void cerrarArchivo(){
	fclose(archivoCuenta);
}


/* MENU PRINCIPAL */
void menuPrincipal(){
	abrirArchivoLectura();
	
    printf("\n=====================================================\n");
    printf("                  BANCO FICTICIO                     \n");
    printf("=====================================================\n");
    printf("            	SALDO ACTUAL: $%.2f\n", cuenta.montoCuenta);
    printf("-----------------------------------------------------\n");
    printf("1. Consultar datos de la cuenta\n");
    printf("2. Transferir dinero\n");
    printf("3. Extraer dinero\n");
    printf("4. Depositar dinero\n");
    printf("0. Salir de la billetera\n");
    printf("-----------------------------------------------------\n");
    
	if(contadorHistorial > 5){ /* Se muestra un maximo de 5 movimientos en el historial */
		eliminarNodo(&historial);
		visualizarElementos(&historial);
	}
	else{
		visualizarElementos(&historial);
	}
	
	
	printf("\n\nIngrese la operacion que desea realizar: ");
	scanf("%d", &eleccionMenu);
	
	switch(eleccionMenu){
		case 1:
			system("cls");
			consultarDatos();
			break;
		case 2:
			system("cls");
			transferirDinero();
			break;
		case 3:
			system("cls");
			extraerDinero();
			break;
		case 4:
			system("cls");
			ingresarDinero();
			break;
        case 0:
        	system("cls");
            printf("\nGracias por usar nuestro servicio! Hasta pronto.\n");
            break;
        default:
            printf("\nOpcion invalida. Intente nuevamente.\n");
    }
	
	cerrarArchivo();
}

/* Funcion para regresar al menu principal o salir del programa */
void regresarMenuPrincipal(){
	printf("\n\nDesea volver al menu principal o cerrar la billetera[1 o 0]: ");
	scanf("%d", &eleccionMenu);
	if(eleccionMenu == 1){
		menuPrincipal();
	}
	else{
		exit(0);
	}
}

/* CONSULTA DE DATOS */
void consultarDatos(){
    printf("\n=====================================================\n");
    printf("               DATOS DE LA CUENTA                   \n");
    printf("=====================================================\n");
    printf("Titular:         %s\n", cuenta.apellidoNombre);
    printf("DNI:             %d\n", cuenta.dni);
    printf("CVU:             %d\n", cuenta.cvu);
    printf("Correo:          %s\n", cuenta.correoElectronico);
    printf("Saldo actual:    $%.2f\n", cuenta.montoCuenta);
    printf("=====================================================\n");
    
    regresarMenuPrincipal();
}

/* TRANSFERIR DINERO */
void transferirDinero(){
 	printf("\n     ********  TRANSFERENCIA DE DINERO     ********  \n");
    printf("Ingrese un CVU (5 numeros): ");
    scanf("%d", &cvuFicticio);
    printf("Ingrese el monto a transferir: $");
    scanf("%f", &transferencia);
    
	if(transferencia > cuenta.montoCuenta || cuenta.montoCuenta == 0.00){
		printf("No se puede transferir esa cantidad[SALDO INSUFICIENTE])");
		regresarMenuPrincipal();
	}
	else{
		cuenta.montoCuenta = cuenta.montoCuenta - transferencia;
		
		abrirArchivoModif();
		modificarMonto(cuenta.montoCuenta);
		cerrarArchivo();
		
		contadorHistorial ++;
		datosHistorial.monto = transferencia;
		datosHistorial.movimiento = 2;
		push(datosHistorial, &historial);
		
		printf("\nTransferencia realizada con exito.\n");
		regresarMenuPrincipal();
	}
}

/* INGRESAR DINERO */
void ingresarDinero(){
	printf("\n     ********  DEEPOSITO DE DINERO     ********  \n");
    printf("Ingrese el monto a ingresar: $");
    scanf("%f", &ingreso);

    if (ingreso <= 0){
        printf("Monto inválido. El monto debe ser mayor que 0.\n");
    } else {
        cuenta.montoCuenta += ingreso; //Se suma el monto ingresado al saldo actual

		abrirArchivoModif();
		modificarMonto(cuenta.montoCuenta);
		cerrarArchivo();

        //Registra la operación en el historial
        contadorHistorial++;
        datosHistorial.monto = ingreso;
        datosHistorial.movimiento = 3; //Define el movimiento como 'ingreso'
        push(datosHistorial, &historial); // Agregar al historial

        printf("Ingreso realizado con exito.\n");
    }

    regresarMenuPrincipal();
}

/* EXTRAER DINERO */
void extraerDinero() {
	printf("\n     ********  EXTRACCION DE DINERO     ********  \n");
    printf("Ingrese el monto a extraer: $");
    scanf("%f", &extraccion);
   
    if (extraccion <= 0) {  //Valida que el monto sea positivo
        printf("Monto invalido. El monto debe ser mayor que 0.\n");
        regresarMenuPrincipal();
        return;
    }
  
    if (cuenta.montoCuenta < extraccion) { //Verifica si hay saldo suficiente
        printf("Saldo insuficiente. No puede extraer $%.2f\n", extraccion);
        regresarMenuPrincipal();
        return;
    }
    cuenta.montoCuenta -= extraccion; //Resta el monto del saldo actual

	abrirArchivoModif();
	modificarMonto(cuenta.montoCuenta);
	cerrarArchivo();

    //Registra la operación en el historial
    contadorHistorial++;
    datosHistorial.monto = extraccion;
    datosHistorial.movimiento = 1; //Define el movimiento como 'extracción'
    push(datosHistorial, &historial); //Agrega al historial

    printf("Extraccion realizada con exito.\n");
    regresarMenuPrincipal();
}

