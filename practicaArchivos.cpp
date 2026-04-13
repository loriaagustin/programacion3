 #include <iostream>
 #include <conio.h>
 #include <stdio.h>
 #define PRODSIZE sizeof(Productos)
 
 using namespace std;
 
 typedef struct Productos
 {
 	int codigo;
 	char descripcion[50];
 	int stock;
 	float precio;
 }Productos;

FILE * crearArchivoProducto(const char * nombreArchivo)
{
	FILE * fd = fopen(nombreArchivo, "wb");
	if(fd)
	{
		Productos registro;
		cout<<"Ingresar codigo de producto"<<endl;
		cin>>registro.codigo;
		while(registro.codigo){
			cout<<"Ingresar descripcion de producto"<<endl;	
			cin>>registro.descripcion;
			cout<<"Ingresar stock de producto"<<endl;
			cin>>registro.stock;
			cout<<"Ingresar precio de producto"<<endl;
			cin>>registro.precio;
			fwrite(&registro, sizeof(registro), 1, fd);
			cout<<"Ingresar codigo de producto"<<endl;
			cin>>registro.codigo;
		}
	fclose(fd);


	}
	return fd;
}
 
FILE * mostrarArchivoProductos(const char * nombreArchivo)
{
	FILE * fd = fopen(nombreArchivo, "rb"); // rb es lectura binaria solo lee
	if(fd)
	{
		Productos registro;
		while((fread(&registro, sizeof(Productos), 1, fd)) > 0) //fread devuelve 1 si pudo leer algo o 0 si no pudo leer nada
		{
			cout<<" CODIGO :"<<registro.codigo<<" DETALLE :"<<registro.descripcion<<" STOCK :"<<registro.stock<<" PRECIO :"<<registro.precio<<endl;
		}
	}
	return fd;
}

void stockNulo(const char * nombreArchivo, const char * productosSinStock)
{
	FILE * original = fopen(nombreArchivo, "rb"); //abre el archivo original en solo lectura
	FILE * fd = fopen(productosSinStock, "wb"); //crea un archivo donde va a guardar los que cumplan con la condicion
	if(original && fd)
	{
		Productos registro;
		while((fread(&registro, sizeof(Productos), 1, original)) == 1) //si pudo leer algo entra
		{
			if(registro.stock == 0)
			{
				fwrite(&registro, sizeof(Productos), 1, fd);	
				
			}
			
		}
		fclose(original);
		fclose(fd);
		cout<<"Elementos copiados exitosamente"<<endl;
	}
	else
	{
		cout<<"Error al abrir los archivos"<<endl;
	}

}

void modificarPrecio(const char * nombreArchivo)
{
	FILE * fd = fopen(nombreArchivo, "rb+");
	if(fd)
	{
		Productos registro;
		int codigo;
		bool encontrado = false;
		cout<<"Ingrese codigo de producto: "<<endl;
		cin>>codigo;
		while(fread(&registro, sizeof(Productos), 1, fd) == 1) //el fread me deja el cursor donde termina el bloque que contiene ese codigo
		{
			
			if(registro.codigo == codigo)
			{
				cout<<"Nuevo precio"<<endl;
				cin>>registro.precio;
				fseek(fd, -PRODSIZE, SEEK_CUR); //mueve el cursor uno antes
				fwrite(&registro, sizeof(Productos), 1, fd);
				encontrado = true;
				cout<<"Elementos modificados exitosamente"<<endl;
				break;
			}
		
		}
		
			if(!encontrado)
			{
				cout<<"Producto no encontrado"<<endl;
			}
			fclose(fd);
	}
	else
	{
		cout<<"Error al abrir el archivo"<<endl;
	}

	
	
}

 
void menu()
{
	int opcion;
	do
	{
		cout<<"\nMenu de opciones"<<endl;
		cout<<"Opcion 1 : Cargar Productos"<<endl;
		cout<<"Opcion 2 : Escribir productos"<<endl;
		cout<<"Opcion 3 : Genera archivo con productos stock = 0"<<endl;
		cout<<"Opcion 4 : Escribe archivo con productos stock = 0"<<endl;
		cout<<"Opcion 5 : Modificar el precio de un producto"<<endl;
		cout<<"0 para salir"<<endl;
		cin>>opcion;
		switch(opcion)
		{
			case 1:
				crearArchivoProducto("Productos.dat"); //p1
				cout<<"Productos cargados!"<<endl;
				break;
			case 2:
				mostrarArchivoProductos("Productos.dat"); //p2
				break;
			case 3:
				stockNulo("Productos.dat", "Reposicion.dat");
				cout<<"Productos copiados!"<<endl;
				break;	
			case 4:
				mostrarArchivoProductos("Reposicion.dat");
				break;
			case 5:
				modificarPrecio("Productos.dat");
				break;
		}
	}while(opcion != 0);
	
	
}
 

 
 int main(void)
 {
	menu();
	
	
 	
 }