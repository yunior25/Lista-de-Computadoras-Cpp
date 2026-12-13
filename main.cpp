#include <iostream>
#include <vector>
#include <string>
#include <limits>

using namespace std;

class Computadora {

private:
    int codigo;
    string marca;
    int memoriaRAM;
    bool disponible;
    bool danada;

public:

    // CONSTRUCTOR
    Computadora(int cod, string mar, int ram) {
        codigo = cod;
        marca = mar;

        if (ram > 0) {
            memoriaRAM = ram;
        } else {
            memoriaRAM = 0;
        }

        disponible = true;
        danada = false;
    }

    // METODOS GET
    int getCodigo() {
        return codigo;
    }

    string getMarca() {
        return marca;
    }

    int getMemoriaRAM() {
        return memoriaRAM;
    }

    bool getDisponible() {
        return disponible;
    }

    bool getDanada() {
        return danada;
    }

    // METODOS SET
    void setCodigo(int cod) {
        if (cod > 0) {
            codigo = cod;
        }
    }

    void setMarca(string mar) {
        if (!mar.empty()) {
            marca = mar;
        }
    }

    bool setMemoriaRAM(int ram) {
        if (ram > 0) {
            memoriaRAM = ram;
            return true;
        }
        return false;
    }

    // ASIGNAR COMPUTADORA
    bool asignar() {
        if (disponible && !danada) {
            disponible = false;
            return true;
        }
        return false;
    }

    // LIBERAR COMPUTADORA
    bool liberar() {
        if (!disponible && !danada) {
            disponible = true;
            return true;
        }
        return false;
    }

    // REPORTAR DANO
    bool reportarDano() {
        if (!danada) {
            danada = true;
            disponible = false;
            return true;
        }
        return false;
    }

    // REPARAR COMPUTADORA
    bool reparar() {
        if (danada) {
            danada = false;
            disponible = true;
            return true;
        }
        return false;
    }

    // MOSTRAR INFORMACION
    void mostrarInformacion() {
        cout << "\n-----------------------------\n";
        cout << "CODIGO: " << codigo << endl;
        cout << "MARCA: " << marca << endl;
        cout << "MEMORIA RAM: " << memoriaRAM << " GB" << endl;

        cout << "DISPONIBILIDAD: ";

        if (disponible) {
            cout << "Disponible";
        } else {
            cout << "Ocupada";
        }

        cout << endl;

        cout << "ESTADO: ";

        if (danada) {
            cout << "Danada";
        } else {
            cout << "Sin danos";
        }

        cout << "\n-----------------------------\n";
    }
};

// PROGRAMA PRINCIPAL
int main() {

    vector<Computadora> equipos;

    int codigo;
    int ram;
    int opcion;
    int accion;
    int encontrado;
    string marca;

    cout << "================================\n";
    cout << " LABORATORIO DE INFORMATICA\n";
    cout << " SISTEMA DE COMPUTADORAS\n";
    cout << "================================\n";

    // REGISTRAR TRES COMPUTADORAS

    while (equipos.size() < 3) {

        cout << "\nREGISTRO DE COMPUTADORA "
             << equipos.size() + 1 << endl;

        cout << "Ingrese el codigo: ";
        cin >> codigo;

        while (codigo <= 0) {
            cout << "El codigo debe ser positivo: ";
            cin >> codigo;
        }

        bool repetido = true;

        while (repetido) {
            repetido = false;

            for (int i = 0; i < equipos.size(); i++) {
                if (equipos[i].getCodigo() == codigo) {
                    repetido = true;
                    cout << "Ese codigo ya existe. Ingrese otro: ";
                    cin >> codigo;
                    break;
                }
            }
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Ingrese la marca: ";
        getline(cin, marca);

        while (marca.empty()) {
            cout << "La marca no puede estar vacia: ";
            getline(cin, marca);
        }

        cout << "Ingrese la memoria RAM en GB: ";
        cin >> ram;

        while (ram <= 0) {
            cout << "La RAM debe ser mayor que cero: ";
            cin >> ram;
        }

        equipos.push_back(
            Computadora(codigo, marca, ram)
        );

        cout << "\nComputadora registrada correctamente.\n";
    }

    // MENU PRINCIPAL

    do {

        cout << "\n========== MENU PRINCIPAL ==========\n";
        cout << "1. Elegir una computadora\n";
        cout << "2. Mostrar todos los equipos\n";
        cout << "3. Salir\n";
        cout << "Seleccione una opcion: ";

        cin >> opcion;

        switch (opcion) {

            case 1:

                cout << "\nIngrese el codigo de la computadora: ";
                cin >> codigo;

                encontrado = -1;

                for (int i = 0; i < equipos.size(); i++) {
                    if (equipos[i].getCodigo() == codigo) {
                        encontrado = i;
                        break;
                    }
                }

                if (encontrado == -1) {
                    cout << "\nNo existe una computadora con ese codigo.\n";
                } else {

                    do {

                        cout << "\n======= OPERACIONES =======\n";
                        cout << "1. Asignar computadora\n";
                        cout << "2. Liberar computadora\n";
                        cout << "3. Reportar dano\n";
                        cout << "4. Reparar computadora\n";
                        cout << "5. Mostrar informacion\n";
                        cout << "6. Volver al menu principal\n";
                        cout << "Seleccione: ";

                        cin >> accion;

                        switch (accion) {

                            case 1:
                                if (equipos[encontrado].asignar()) {
                                    cout << "\nComputadora asignada correctamente.\n";
                                } else {
                                    cout << "\nNo se puede asignar. El equipo esta ocupado o danado.\n";
                                }
                                break;

                            case 2:
                                if (equipos[encontrado].liberar()) {
                                    cout << "\nComputadora liberada correctamente.\n";
                                } else {
                                    cout << "\nNo se puede liberar. El equipo no esta ocupado o esta danado.\n";
                                }
                                break;

                            case 3:
                                if (equipos[encontrado].reportarDano()) {
                                    cout << "\nDano registrado correctamente.\n";
                                } else {
                                    cout << "\nLa computadora ya esta danada.\n";
                                }
                                break;

                            case 4:
                                if (equipos[encontrado].reparar()) {
                                    cout << "\nComputadora reparada correctamente.\n";
                                } else {
                                    cout << "\nLa computadora no necesita reparacion.\n";
                                }
                                break;

                            case 5:
                                equipos[encontrado].mostrarInformacion();
                                break;

                            case 6:
                                cout << "\nVolviendo al menu principal...\n";
                                break;

                            default:
                                cout << "\nOpcion no valida.\n";
                        }

                    } while (accion != 6);
                }

                break;

            case 2:

                cout << "\n===== LISTA DE COMPUTADORAS =====\n";

                for (int i = 0; i < equipos.size(); i++) {
                    equipos[i].mostrarInformacion();
                }

                break;

            case 3:
                cout << "\nGracias por utilizar el sistema.\n";
                cout << "Programa finalizado.\n";
                break;

            default:
                cout << "\nOpcion no valida. Intente nuevamente.\n";
        }

    } while (opcion != 3);

    return 0;
}
