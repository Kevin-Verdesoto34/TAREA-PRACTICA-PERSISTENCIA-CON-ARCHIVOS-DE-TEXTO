#include <iostream>
#include <fstream>
#include <string>
#include <limits>
#include <cctype>

using namespace std;

// Estructura para representar un estudiante
struct Estudiante {
    string nombre;
    int edad;
    string carrera;
    float promedio;
};

// Función para validar nombre (solo letras y espacios)
bool validarNombre(const string& nombre) {
    if (nombre.empty()) return false;
    for (char c : nombre) {
        if (!isalpha(c) && !isspace(c)) return false;
    }
    return true;
}

// Función para validar edad (entre 15 y 100)
bool validarEdad(int edad) {
    return edad >= 15 && edad <= 100;
}

// Función para validar promedio (entre 0 y 10)
bool validarPromedio(float promedio) {
    return promedio >= 0.0f && promedio <= 10.0f;
}

// Función para guardar estudiante en archivo
void guardarEstudiante(const Estudiante& estudiante) {
    ofstream archivo("estudiantes.txt", ios::app);
    if (archivo.is_open()) {
        archivo << estudiante.nombre << "," << estudiante.edad << ","
                << estudiante.carrera << "," << estudiante.promedio << endl;
        archivo.close();
        cout << "Estudiante guardado exitosamente." << endl;
    } else {
        cout << "Error al abrir el archivo." << endl;
    }
}

// Función para agregar estudiante
void agregarEstudiante() {
    Estudiante estudiante;
    string input;

    // Validar nombre
    do {
        cout << "Ingrese nombre del estudiante: ";
        getline(cin, estudiante.nombre);
        if (!validarNombre(estudiante.nombre)) {
            cout << "Nombre invalido. Solo letras y espacios permitidos." << endl;
        }
    } while (!validarNombre(estudiante.nombre));

    // Validar edad
    do {
        cout << "Ingrese edad del estudiante (15-100): ";
        getline(cin, input);
        try {
            estudiante.edad = stoi(input);
            if (!validarEdad(estudiante.edad)) {
                cout << "Edad invalida. Debe estar entre 15 y 100." << endl;
            }
        } catch (...) {
            cout << "Edad invalida. Ingrese un numero entero." << endl;
            estudiante.edad = -1;
        }
    } while (!validarEdad(estudiante.edad));

    // Validar carrera
    do {
        cout << "Ingrese carrera del estudiante: ";
        getline(cin, estudiante.carrera);
        if (estudiante.carrera.empty()) {
            cout << "Carrera no puede estar vacia." << endl;
        }
    } while (estudiante.carrera.empty());

    // Validar promedio
    do {
        cout << "Ingrese promedio del estudiante (0-10): ";
        getline(cin, input);
        try {
            estudiante.promedio = stof(input);
            if (!validarPromedio(estudiante.promedio)) {
                cout << "Promedio invalido. Debe estar entre 0 y 10." << endl;
            }
        } catch (...) {
            cout << "Promedio invalido. Ingrese un numero decimal." << endl;
            estudiante.promedio = -1.0f;
        }
    } while (!validarPromedio(estudiante.promedio));

    guardarEstudiante(estudiante);
}

// Función para mostrar estudiantes
void mostrarEstudiantes() {
    ifstream archivo("estudiantes.txt");
    if (archivo.is_open()) {
        string linea;
        cout << "\n--- Lista de Estudiantes ---\n";
        while (getline(archivo, linea)) {
            // Parsear la línea (formato: nombre,edad,carrera,promedio)
            size_t pos1 = linea.find(',');
            size_t pos2 = linea.find(',', pos1 + 1);
            size_t pos3 = linea.find(',', pos2 + 1);

            if (pos1 != string::npos && pos2 != string::npos && pos3 != string::npos) {
                string nombre = linea.substr(0, pos1);
                string edadStr = linea.substr(pos1 + 1, pos2 - pos1 - 1);
                string carrera = linea.substr(pos2 + 1, pos3 - pos2 - 1);
                string promedioStr = linea.substr(pos3 + 1);

                cout << "Nombre: " << nombre << endl;
                cout << "Edad: " << edadStr << endl;
                cout << "Carrera: " << carrera << endl;
                cout << "Promedio: " << promedioStr << endl;
                cout << "------------------------" << endl;
            }
        }
        archivo.close();
    } else {
        cout << "No se pudo abrir el archivo o no existen estudiantes registrados." << endl;
    }
}

// Función para mostrar menú
void mostrarMenu() {
    cout << "\n--- Sistema de Gestion de Estudiantes ---\n";
    cout << "1. Agregar estudiante" << endl;
    cout << "2. Mostrar estudiantes" << endl;
    cout << "3. Salir" << endl;
    cout << "Seleccione una opcion: ";
}

int main() {
    int opcion;
    do {
        mostrarMenu();
        cin >> opcion;
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Limpiar buffer

        switch (opcion) {
            case 1:
                agregarEstudiante();
                break;
            case 2:
                mostrarEstudiantes();
                break;
            case 3:
                cout << "Saliendo del programa..." << endl;
                break;
            default:
                cout << "Opcion invalida. Intente nuevamente." << endl;
        }
    } while (opcion != 3);

    return 0;
}