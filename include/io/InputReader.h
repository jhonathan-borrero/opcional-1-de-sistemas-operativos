#ifndef INPUTREADER_H
#define INPUTREADER_H

#include <string>
#include <vector>
#include "core/Proceso.h"

// Crea la lista de archivos de entrada y lee los procesos desde cada archivo.
class InputReader {
public:
    // Lista los archivos disponibles en la carpeta de entrada.
    std::vector<std::string> listInputFiles(const std::string& folder) const;

    // Lee los procesos desde un archivo y convierte cada línea en un objeto Proceso.
    std::vector<Proceso> readProcesses(const std::string& filePath) const;
};

#endif // INPUTREADER_H
