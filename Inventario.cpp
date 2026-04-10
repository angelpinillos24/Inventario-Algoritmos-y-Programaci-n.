#include <iostream>
#include <string>
#include <cctype>
#include <limits>

using namespace std;

bool soloLetras(const string& texto) {
    if (texto.length() < 3 || texto.length() > 20) return false;

    for (char c : texto) {
        if (!isalpha((unsigned char)c) && c != ' ') {
            return false;
        }
    }
    return true;
}

bool precioValido(float precio) {
    return precio > 0;
}

bool cantidadValida(int c) {
    return c >= 0;
}

void limpiarBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

class Producto {
private:
    string nombre;
    float precio;
    int cantidad;
    bool activo;

public:
    Producto() : nombre(""), precio(0), cantidad(0), activo(false) {}

    void registrar(string n, float p, int c) {
        nombre = n;
        precio = p;
        cantidad = c;
        activo = true;
    }

        void actualizar(string n, float p, int c) {
        nombre = n;
        precio = p;
        cantidad = c;
        activo = true;
    }

    void eliminar() {
        activo = false;
    }

    bool estaActivo() const {
        return activo;
    }

    void mostrar(int index) const {
        cout << index + 1 << ". ";
        cout << nombre
             << " | Precio: " << precio
             << " | Cantidad: " << cantidad
             << " | Total: " << precio * cantidad << endl;
    }
};

void mostrarInventario(const Producto productos[], int size) {
    cout << "\nINVENTARIO\n";

    int contador = 0;

    for (int i = 0; i < size; i++) {
        if (productos[i].estaActivo()) {
            productos[i].mostrar(contador);
            contador++;
        }
    }

    if (contador == 0) {
        cout << "No hay productos registrados\n";
    }
}

void registrarProductos(Producto productos[], int size) {
    limpiarBuffer();

    char continuar = 's';

    while (continuar == 's' || continuar == 'S') {

        int posLibre = -1;

                for (int i = 0; i < size; i++) {
            if (!productos[i].estaActivo()) {
                posLibre = i;
                break;
            }
        }

        if (posLibre == -1) {
            cout << " Inventario lleno\n";
            return;
        }

        string nombre;
        float precio;
        int cantidad;

        cout << "\nProducto " << posLibre + 1 << endl;

        do {
            cout << "Nombre: ";
            getline(cin, nombre);
        } while (!soloLetras(nombre));

        do {
            cout << "Precio: ";
            cin >> precio;
            if (cin.fail()) {
                limpiarBuffer();
                precio = -1;
            }
        } while (!precioValido(precio));

        do {
            cout << "Cantidad: ";
            cin >> cantidad;
            if (cin.fail()) {
                limpiarBuffer();
                cantidad = -1;
            }
        } while (!cantidadValida(cantidad));

        limpiarBuffer();

        productos[posLibre].registrar(nombre, precio, cantidad);

        cout << " Producto agregado\n";

        cout << "Agregar otro producto? (si/no): ";
        cin >> continuar;
        limpiarBuffer();
    }
}

void actualizarProducto(Producto productos[], int size) {
    int pos;

    mostrarInventario(productos, size);

    cout << "Seleccione producto: ";
    cin >> pos;

    if (cin.fail() || pos < 1 || pos > size) {
        limpiarBuffer();
        cout << " Posicion invalida\n";
        return;
    }

    pos--;

    limpiarBuffer();

    string nombre;
    float precio;
    int cantidad;

    do {
        cout << "Nuevo nombre: ";
        getline(cin, nombre);
    } while (!soloLetras(nombre));

    do {
        cout << "Nuevo precio: ";
        cin >> precio;
    } while (!precioValido(precio));

    do {
        cout << "Nueva cantidad: ";
        cin >> cantidad;
    } while (!cantidadValida(cantidad));

    productos[pos].actualizar(nombre, precio, cantidad);

    cout << " Producto actualizado\n";
}

void eliminarProducto(Producto productos[], int size) {
    int pos;

    mostrarInventario(productos, size);

    cout << "Seleccione producto: ";
    cin >> pos;

    if (cin.fail() || pos < 1 || pos > size) {
        limpiarBuffer();
        cout << " Posicion invalida\n";
        return;
    }

    productos[pos - 1].eliminar();
    cout << " Eliminado\n";
}

int main() {

    const int TAM = 3;
    Producto productos[TAM];

    int opcion;

    cout << "\n DISEÑADO POR \n";
    cout << " Victor Montañez\n";
    cout << " Samuel Molina\n";
    cout << " Julian Laverde\n";
    cout << " Angel Pinillos\n";
       

    do {
        cout << "\n SISTEMA DE INVENTARIO \n";
        cout << "1. Registrar\n";
        cout << "2. Mostrar\n";
        cout << "3. Actualizar\n";
        cout << "4. Eliminar\n";
        cout << "5. Salir\n";
        cout << "Opcion: ";
        cin >> opcion;

        if (cin.fail()) {
            limpiarBuffer();
            cout << " Error de entrada\n";
            continue;
        }

        switch (opcion) {
        case 1:
            registrarProductos(productos, TAM);
            break;
        case 2:
            mostrarInventario(productos, TAM);
            break;
        case 3:
            actualizarProducto(productos, TAM);
            break;
        case 4:
            eliminarProducto(productos, TAM);
            break;
        case 5:
            cout << "Saliendo...\n";
            break;
        default:
            cout << " Opcion invalida\n";
        }

    } while (opcion != 5);

    return 0;
}