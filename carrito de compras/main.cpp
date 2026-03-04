#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <iomanip>
#include <sstream>
#include <limits>
#include <windows.h>
using namespace std;

// =============================================
// CLASE BASE
// =============================================
class Producto {
protected:
    string codigo;
    string nombre;
    double precio;

public:
    Producto(const string& c, const string& n, double p)
        : codigo(c), nombre(n), precio(p) {}

    virtual ~Producto() = default;

    // Método polimórfico: calcula el subtotal según el tipo de producto
    virtual double calcularPrecioFinal(int cantidad) const = 0;

    string getCodigo() const { return codigo; }
    string getNombre() const { return nombre; }
    double getPrecio() const { return precio; }
    virtual string getTipo() const = 0;
};

// =============================================
// PRODUCTO NORMAL
// =============================================
class ProductoNormal : public Producto {
public:
    ProductoNormal(const string& c, const string& n, double p)
        : Producto(c, n, p) {}

    double calcularPrecioFinal(int cantidad) const override {
        return precio * cantidad;
    }

    string getTipo() const override {
        return "Normal";
    }
};

// =============================================
// PRODUCTO CON DESCUENTO PORCENTUAL
// =============================================
class ProductoDescuentoPorcentaje : public Producto {
private:
    double porcentaje;

public:
    ProductoDescuentoPorcentaje(const string& c, const string& n, double p, double porc)
        : Producto(c, n, p), porcentaje(porc) {}

    double calcularPrecioFinal(int cantidad) const override {
        double precioConDescuento = precio * (1.0 - porcentaje / 100.0);
        return precioConDescuento * cantidad;
    }

    string getTipo() const override {
        stringstream ss;
        ss << "Descuento " << porcentaje << "%";
        return ss.str();
    }
};

// =============================================
// PRODUCTO PROMOCIÓN 2x1
// =============================================
class ProductoPromocion2x1 : public Producto {
public:
    ProductoPromocion2x1(const string& c, const string& n, double p)
        : Producto(c, n, p) {}

    double calcularPrecioFinal(int cantidad) const override {
        if (cantidad <= 0) return 0.0;
        int unidadesAPagar = (cantidad + 1) / 2;   // por cada 2 unidades se paga 1
        return unidadesAPagar * precio;
    }

    string getTipo() const override {
        return "Promoción 2x1";
    }
};

// =============================================
// ESTRUCTURA DEL CARRITO
// =============================================
struct CarritoItem {
    shared_ptr<Producto> producto;
    int cantidad;
};

// =============================================
// FUNCIONES MODULARES
// =============================================
bool validarPrecio(double p) { return p > 0.0; }
bool validarCantidad(int q) { return q > 0; }
bool validarDescuento(double d) { return d >= 0.0 && d <= 100.0; }

void agregarProducto(vector<CarritoItem>& carrito) {
    int tipo;
    cout << "\n=== AGREGAR PRODUCTO ===\n";
    cout << "1. Normal\n";
    cout << "2. Con descuento porcentual\n";
    cout << "3. Promoción 2x1\n";
    cout << "Seleccione tipo: ";
    cin >> tipo;

    while (tipo < 1 || tipo > 3) {
        cout << "Opción inválida. Intente de nuevo: ";
        cin >> tipo;
    }

    string codigo, nombre;
    double precio;

    cout << "Código: ";
    cin >> codigo;

    // Limpiar buffer para poder leer nombre con espacios
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Nombre: ";
    getline(cin, nombre);

    // Precio
    do {
        cout << "Precio (mayor a 0): ";
        cin >> precio;
    } while (!validarPrecio(precio));

    shared_ptr<Producto> prod = nullptr;

    if (tipo == 1) {
        prod = make_shared<ProductoNormal>(codigo, nombre, precio);
    }
    else if (tipo == 2) {
        double descuento;
        do {
            cout << "Porcentaje de descuento (0-100): ";
            cin >> descuento;
        } while (!validarDescuento(descuento));

        prod = make_shared<ProductoDescuentoPorcentaje>(codigo, nombre, precio, descuento);
    }
    else { // tipo 3
        prod = make_shared<ProductoPromocion2x1>(codigo, nombre, precio);
    }

    int cantidad;
    do {
        cout << "Cantidad (mayor a 0): ";
        cin >> cantidad;
    } while (!validarCantidad(cantidad));

    carrito.push_back({prod, cantidad});
    cout << "¡Producto agregado al carrito!\n";
}

void mostrarCarrito(const vector<CarritoItem>& carrito) {
    if (carrito.empty()) {
        cout << "\nEl carrito está vacío.\n";
        return;
    }

    cout << "\n=== DETALLE DEL CARRITO ===\n";
    cout << left
         << setw(12) << "Código"
         << setw(25) << "Nombre"
         << setw(20) << "Tipo"
         << setw(10) << "Cant."
         << setw(15) << "Subtotal" << endl;
    cout << string(82, '-') << endl;

    for (const auto& item : carrito) {
        double subtotal = item.producto->calcularPrecioFinal(item.cantidad);
        cout << left
             << setw(12) << item.producto->getCodigo()
             << setw(25) << item.producto->getNombre()
             << setw(20) << item.producto->getTipo()
             << setw(10) << item.cantidad
             << "$" << setw(12) << fixed << setprecision(2) << subtotal << endl;
    }
}

double calcularTotal(const vector<CarritoItem>& carrito) {
    double total = 0.0;
    for (const auto& item : carrito) {
        total += item.producto->calcularPrecioFinal(item.cantidad);
    }
    return total;
}

// =============================================
// MAIN
// =============================================
int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    vector<CarritoItem> carrito;
    int opcion;

    cout << "=====================================\n";
    cout << "     SIMULADOR DE CARRITO DE COMPRAS\n";
    cout << "=====================================\n";

    do {
        cout << "\nMenú principal:\n";
        cout << "1. Agregar producto al carrito\n";
        cout << "2. Mostrar detalle del carrito\n";
        cout << "3. Calcular total a pagar\n";
        cout << "4. Salir\n";
        cout << "Opción: ";
        cin >> opcion;

        switch (opcion) {
            case 1:
                agregarProducto(carrito);
                break;
            case 2:
                mostrarCarrito(carrito);
                break;
            case 3: {
                double total = calcularTotal(carrito);
                cout << "\n=====================================\n";
                cout << "TOTAL A PAGAR: $" << fixed << setprecision(2) << total << endl;
                cout << "=====================================\n";
                break;
            }
            case 4:
                cout << "¡Gracias por usar el simulador!\n";
                break;
            default:
                cout << "Opción inválida.\n";
        }
    } while (opcion != 4);

    return 0;
}