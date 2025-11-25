#include <iostream>
#include <fstream>
#include <vector>
using namespace std;
void leerArchivo(const string& ruta) {
    ifstream archivo(ruta);

    if (!archivo.is_open()) {
        cout << "No se pudo abrir el archivo: " << ruta << endl;
        return;
    }

    string linea;
    while (getline(archivo, linea)) {
        cout << linea << endl;
    }

    archivo.close();
}

vector<string> leerArchivo2(const string& ruta) {
    ifstream archivo(ruta);
    vector<string> lineas;

    if (!archivo.is_open()) {
        cout << "No se pudo abrir el archivo: " << ruta << endl;
        return lineas;  // vector vacío
    }

    string linea;
    while (getline(archivo, linea)) {
        lineas.push_back(linea);
    }

    archivo.close();
    return lineas;
}

struct MensajeChat {
    string hora;
    string usuario;
    string mensaje;
};

// 19:51:59	 De Pepe Perales : Jugo Pepe Perales
// [hora] \t De [usuario] : [mensaje]
// --- Función para parsear una línea ---
MensajeChat parsearLinea(const string& linea) {
    MensajeChat msg;

    // 1. Extraer hora (primeros 8 caracteres)
    msg.hora = linea.substr(0, 8);

    // 2. Buscar la palabra "De "
    size_t posDe = linea.find("De ");
    if (posDe == string::npos)
        return msg;  // línea no válida

    posDe += 3;  // saltar "De "

    // 3. Buscar separador " : "
    size_t posDosPuntos = linea.find(" : ", posDe);
    if (posDosPuntos == string::npos)
        return msg;

    // 4. Usuario está entre "De " y " : "
    msg.usuario = linea.substr(posDe, posDosPuntos - posDe);

    // 5. Mensaje viene después de " : "
    msg.mensaje = linea.substr(posDosPuntos + 3);

    return msg;
}
// --- Función para leer archivo y convertir a objetos ---
vector<MensajeChat> leerChat(const string& ruta) {
    ifstream archivo(ruta);
    vector<MensajeChat> mensajes;

    if (!archivo.is_open()) {
        cout << "No se pudo abrir el archivo: " << ruta << endl;
        return mensajes;
    }

    string linea;
    while (getline(archivo, linea)) {
        if (!linea.empty()) {
            MensajeChat m = parsearLinea(linea);
            mensajes.push_back(m);
        }
    }

    archivo.close();
    return mensajes;
}


// Ya no es importante pero un extra:
void exportarCSV(const vector<MensajeChat>& mensajes, const string& ruta) {
    ofstream archivo(ruta);

    if (!archivo.is_open()) {
        cout << "No se pudo crear el archivo CSV\n";
        return;
    }

    // Encabezados
    archivo << "hora,usuario,mensaje\n";

    for (const MensajeChat& m : mensajes) {
        archivo << m.hora << ",";
        archivo << "\"" << m.usuario << "\",";
        archivo << "\"" << m.mensaje << "\"\n";
    }

    archivo.close();
    cout << "CSV exportado correctamente a: " << ruta << endl;
}
void exportarJSON(const vector<MensajeChat>& mensajes, const string& ruta) {
    ofstream archivo(ruta);

    if (!archivo.is_open()) {
        cout << "No se pudo crear el archivo JSON\n";
        return;
    }

    archivo << "[\n";

    for (size_t i = 0; i < mensajes.size(); i++) {
        const MensajeChat& m = mensajes[i];

        archivo << "  {\n";
        archivo << "    \"hora\": \"" << m.hora << "\",\n";
        archivo << "    \"usuario\": \"" << m.usuario << "\",\n";
        archivo << "    \"mensaje\": \"" << m.mensaje << "\"\n";
        archivo << "  }";

        // Agregar coma excepto en el último elemento
        if (i < mensajes.size() - 1)
            archivo << ",";

        archivo << "\n";
    }

    archivo << "]\n";

    archivo.close();
    cout << "JSON exportado correctamente a: " << ruta << endl;
}

int main() {
    vector<int> numeros = {10, 20, 30, 40};

    ofstream archivo("datos.txt");  // abre el archivo para escribir

    if (!archivo) {
        cout << "Error al abrir el archivo\n";
        return 1;
    }

    for (int n : numeros) {
        archivo << n << endl;  // escribir cada número en una línea
    }

    archivo << "Hola mundo\n";
    archivo << "Este es un archivo de texto\n";
    archivo.close(); // cerrar siempre el archivo

    string ruta = R"(C:\Users\rusok\Documents\Zoom\2025-11-17 19.12.20 [Tec .NET] Módulo ASP.NET\chat.txt)";
    leerArchivo(ruta);
    vector<string> mensajes = leerArchivo2(ruta);
    cout << "=== Mensajes leídos con vector ===\n";
    for (const string& m : mensajes) {
        cout << m << endl;
    }



    vector<MensajeChat> mensajesChat = leerChat(ruta);

    // Mostrar resultado parseado
    cout << "=== Mensajes parseados ===\n";
    for (const MensajeChat& m : mensajesChat) {
        cout << "[" << m.hora << "] "
             << m.usuario << " -> "
             << m.mensaje << endl;
    }

    //Para exportar a CSV
    exportarCSV(mensajesChat, "chat.csv");
    exportarJSON(mensajesChat, "chat.json");

    return 0;
}
