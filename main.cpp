#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <limits>
using namespace std;

struct Producto {
    string codigo;
    string nombre;
    string categoria;
    double precio;
    int stock;
};

void mostrarMenu();
void agregarProducto(vector<Producto>& inventario);
bool validarCodigoUnico(const vector<Producto>& inventario, const string& codigo);
void buscarProductoPorCodigo(const vector<Producto>& inventario);
void buscarProductoPorNombre(const vector<Producto>& inventario);
void actualizarProducto(vector<Producto>& inventario);
void eliminarProducto(vector<Producto>& inventario);
void mostrarInventario(const vector<Producto>& inventario);
void registrarEntradaStock(vector<Producto>& inventario);
void registrarSalidaStock(vector<Producto>& inventario);
int buscarIndicePorCodigo(const vector<Producto>& inventario, const string& codigo);
void limpiarBuffer();

int main() {
    vector<Producto> inventario;
    int opcion;

    cout << "=== SISTEMA DE GESTION DE INVENTARIO - FERRETERIA ===" << endl;

    do {
        mostrarMenu();
        cout << "Seleccione una opcion: ";
        cin >> opcion;
        limpiarBuffer();

        switch(opcion) {
            case 1: agregarProducto(inventario); break;
            case 2: buscarProductoPorCodigo(inventario); break;
            case 3: buscarProductoPorNombre(inventario); break;
            case 4: actualizarProducto(inventario); break;
            case 5: eliminarProducto(inventario); break;
            case 6: mostrarInventario(inventario); break;
            case 7: registrarEntradaStock(inventario); break;
            case 8: registrarSalidaStock(inventario); break;
            case 0: cout << "Saliendo del sistema..." << endl; break;
            default: cout << "Opcion no valida. Intente nuevamente." << endl;
        }

        cout << endl;
    } while(opcion != 0);

    return 0;
}

void mostrarMenu() {
    cout << "\n=== MENU PRINCIPAL ===" << endl;
    cout << "1. Agregar producto" << endl;
    cout << "2. Buscar producto por codigo" << endl;
    cout << "3. Buscar producto por nombre" << endl;
    cout << "4. Actualizar producto" << endl;
    cout << "5. Eliminar producto" << endl;
    cout << "6. Mostrar inventario completo" << endl;
    cout << "7. Registrar entrada de stock" << endl;
    cout << "8. Registrar salida de stock" << endl;
    cout << "0. Salir" << endl;
}

void agregarProducto(vector<Producto>& inventario) {
    Producto nuevoProducto;

    cout << "\n=== AGREGAR NUEVO PRODUCTO ===" << endl;

    cout << "Codigo: ";
    getline(cin, nuevoProducto.codigo);

    if(!validarCodigoUnico(inventario, nuevoProducto.codigo)) {
        cout << "Error: El codigo ya existe en el inventario." << endl;
        return;
    }

    cout << "Nombre: ";
    getline(cin, nuevoProducto.nombre);

    cout << "Categoria: ";
    getline(cin, nuevoProducto.categoria);

    cout << "Precio: ";
    cin >> nuevoProducto.precio;
    limpiarBuffer();

    cout << "Stock: ";
    cin >> nuevoProducto.stock;
    limpiarBuffer();

    inventario.push_back(nuevoProducto);
    cout << "Producto agregado exitosamente!" << endl;
}

bool validarCodigoUnico(const vector<Producto>& inventario, const string& codigo) {
    for(const auto& producto : inventario) {
        if(producto.codigo == codigo) return false;
    }
    return true;
}

void buscarProductoPorCodigo(const vector<Producto>& inventario) {
    string codigoBuscado;

    cout << "\n=== BUSCAR PRODUCTO POR CODIGO ===" << endl;
    cout << "Ingrese el codigo a buscar: ";
    getline(cin, codigoBuscado);

    for(const auto& producto : inventario) {
        if(producto.codigo == codigoBuscado) {
            cout << "\nProducto encontrado:" << endl;
            cout << "Codigo: " << producto.codigo << endl;
            cout << "Nombre: " << producto.nombre << endl;
            cout << "Categoria: " << producto.categoria << endl;
            cout << "Precio: $" << producto.precio << endl;
            cout << "Stock: " << producto.stock << endl;
            return;
        }
    }

    cout << "Producto no encontrado." << endl;
}

void buscarProductoPorNombre(const vector<Producto>& inventario) {
    string nombreBuscado;

    cout << "\n=== BUSCAR PRODUCTO POR NOMBRE ===" << endl;
    cout << "Ingrese el nombre a buscar: ";
    getline(cin, nombreBuscado);

    bool encontrado = false;
    for(const auto& producto : inventario) {
        string nombreProducto = producto.nombre;
        string nombreBusqueda = nombreBuscado;

        transform(nombreProducto.begin(), nombreProducto.end(), nombreProducto.begin(), ::tolower);
        transform(nombreBusqueda.begin(), nombreBusqueda.end(), nombreBusqueda.begin(), ::tolower);

        if(nombreProducto.find(nombreBusqueda) != string::npos) {
            cout << "\nProducto encontrado:" << endl;
            cout << "Codigo: " << producto.codigo << endl;
            cout << "Nombre: " << producto.nombre << endl;
            cout << "Categoria: " << producto.categoria << endl;
            cout << "Precio: $" << producto.precio << endl;
            cout << "Stock: " << producto.stock << endl;
            cout << "------------------------" << endl;
            encontrado = true;
        }
    }

    if(!encontrado) cout << "No se encontraron productos con ese nombre." << endl;
}

void actualizarProducto(vector<Producto>& inventario) {
    string codigoBuscado;

    cout << "\n=== ACTUALIZAR PRODUCTO ===" << endl;
    cout << "Ingrese el codigo del producto a actualizar: ";
    getline(cin, codigoBuscado);

    int indice = buscarIndicePorCodigo(inventario, codigoBuscado);

    if(indice == -1) {
        cout << "Producto no encontrado." << endl;
        return;
    }

    int opcion;
    cout << "\nProducto encontrado. Seleccione el campo a actualizar:" << endl;
    cout << "1. Nombre" << endl;
    cout << "2. Categoria" << endl;
    cout << "3. Precio" << endl;
    cout << "4. Stock" << endl;
    cout << "0. Cancelar" << endl;

    cout << "Opcion: ";
    cin >> opcion;
    limpiarBuffer();

    switch(opcion) {
        case 1:
            cout << "Nuevo nombre: ";
            getline(cin, inventario[indice].nombre);
            break;
        case 2:
            cout << "Nueva categoria: ";
            getline(cin, inventario[indice].categoria);
            break;
        case 3:
            cout << "Nuevo precio: ";
            cin >> inventario[indice].precio;
            limpiarBuffer();
            break;
        case 4:
            cout << "Nuevo stock: ";
            cin >> inventario[indice].stock;
            limpiarBuffer();
            break;
        case 0:
            cout << "Actualizacion cancelada." << endl;
            return;
        default:
            cout << "Opcion no valida." << endl;
    }

    cout << "Producto actualizado exitosamente." << endl;
}

void eliminarProducto(vector<Producto>& inventario) {
    string codigoBuscado;

    cout << "\n=== ELIMINAR PRODUCTO ===" << endl;
    cout << "Ingrese el codigo del producto a eliminar: ";
    getline(cin, codigoBuscado);

    int indice = buscarIndicePorCodigo(inventario, codigoBuscado);

    if(indice == -1) {
        cout << "Producto no encontrado." << endl;
        return;
    }

    char respuesta;
    cout << "\n¿Esta seguro de que desea eliminar este producto? (S/N): ";
    cin >> respuesta;
    limpiarBuffer();

    if(respuesta == 'S' || respuesta == 's') {
        inventario.erase(inventario.begin() + indice);
        cout << "Producto eliminado exitosamente." << endl;
    } else {
        cout << "Eliminacion cancelada." << endl;
    }
}

void mostrarInventario(const vector<Producto>& inventario) {
    cout << "\n=== INVENTARIO COMPLETO ===" << endl;

    if(inventario.empty()) {
        cout << "El inventario esta vacio." << endl;
        return;
    }

    cout << "Total de productos: " << inventario.size() << endl;

    for(const auto& producto : inventario) {
        cout << "Codigo: " << producto.codigo << endl;
        cout << "Nombre: " << producto.nombre << endl;
        cout << "Categoria: " << producto.categoria << endl;
        cout << "Precio: $" << producto.precio << endl;
        cout << "Stock: " << producto.stock << endl;
        cout << "------------------------------------------" << endl;
    }
}

void registrarEntradaStock(vector<Producto>& inventario) {
    string codigoBuscado;
    int cantidad;

    cout << "\n=== REGISTRAR ENTRADA DE STOCK ===" << endl;
    cout << "Ingrese el codigo del producto: ";
    getline(cin, codigoBuscado);

    int indice = buscarIndicePorCodigo(inventario, codigoBuscado);

    if(indice == -1) {
        cout << "Producto no encontrado." << endl;
        return;
    }

    cout << "Cantidad a agregar: ";
    cin >> cantidad;
    limpiarBuffer();

    if(cantidad > 0) {
        inventario[indice].stock += cantidad;
        cout << "Entrada registrada. Nuevo stock: " << inventario[indice].stock << endl;
    } else {
        cout << "Cantidad invalida." << endl;
    }
}

void registrarSalidaStock(vector<Producto>& inventario) {
    string codigoBuscado;
    int cantidad;

    cout << "\n=== REGISTRAR SALIDA DE STOCK ===" << endl;
    cout << "Ingrese el codigo del producto: ";
    getline(cin, codigoBuscado);

    int indice = buscarIndicePorCodigo(inventario, codigoBuscado);

    if(indice == -1) {
        cout << "Producto no encontrado." << endl;
        return;
    }

    cout << "Cantidad a retirar: ";
    cin >> cantidad;
    limpiarBuffer();

    if(cantidad <= 0) {
        cout << "Cantidad invalida." << endl;
        return;
    }

    if(cantidad > inventario[indice].stock) {
        cout << "Stock insuficiente." << endl;
        return;
    }

    inventario[indice].stock -= cantidad;
    cout << "Salida registrada. Nuevo stock: " << inventario[indice].stock << endl;
}

int buscarIndicePorCodigo(const vector<Producto>& inventario, const string& codigo) {
    for(size_t i = 0; i < inventario.size(); i++) {
        if(inventario[i].codigo == codigo) return i;
    }
    return -1;
}

void limpiarBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}
