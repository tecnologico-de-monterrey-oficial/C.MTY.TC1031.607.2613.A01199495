#ifndef EVIDENCE3_LECTOR_JSON_H
#define EVIDENCE3_LECTOR_JSON_H

#include <charconv>
#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>
#include "../../Assignments/Act2.5-BST/BST.h"
#include "Registro.h"

struct CampoJSON {
    std::string name;
    std::string value;
    char type = 'o';
};

class ObjetoJSON {
private:
    const std::string& text;
    std::size_t position = 0;
    int depth = 0;

    void spaces() {
        while (position < text.size() &&
               (text[position] == ' ' || text[position] == '\t' ||
                text[position] == '\r' || text[position] == '\n')) ++position;
    }
    char peek() {
        spaces();
        return position < text.size() ? text[position] : '\0';
    }
    void require(char expected) {
        if (peek() != expected) throw std::runtime_error("JSON invalido");
        ++position;
    }
    unsigned hex4() {
        unsigned result = 0;
        for (int i = 0; i < 4; ++i) {
            if (position >= text.size()) throw std::runtime_error("Escape Unicode incompleto");
            char c = text[position++];
            unsigned digit;
            if (c >= '0' && c <= '9') digit = static_cast<unsigned>(c - '0');
            else if (c >= 'a' && c <= 'f') digit = static_cast<unsigned>(c - 'a' + 10);
            else if (c >= 'A' && c <= 'F') digit = static_cast<unsigned>(c - 'A' + 10);
            else throw std::runtime_error("Escape Unicode invalido");
            result = result * 16 + digit;
        }
        return result;
    }
    static void utf8(std::string& result, unsigned code) {
        if (code <= 0x7F) result += static_cast<char>(code);
        else if (code <= 0x7FF) {
            result += static_cast<char>(0xC0 | (code >> 6));
            result += static_cast<char>(0x80 | (code & 0x3F));
        } else if (code <= 0xFFFF) {
            result += static_cast<char>(0xE0 | (code >> 12));
            result += static_cast<char>(0x80 | ((code >> 6) & 0x3F));
            result += static_cast<char>(0x80 | (code & 0x3F));
        } else {
            result += static_cast<char>(0xF0 | (code >> 18));
            result += static_cast<char>(0x80 | ((code >> 12) & 0x3F));
            result += static_cast<char>(0x80 | ((code >> 6) & 0x3F));
            result += static_cast<char>(0x80 | (code & 0x3F));
        }
    }
    std::string stringValue() {
        require('"');
        std::string result;
        while (position < text.size()) {
            char c = text[position++];
            if (c == '"') return result;
            if (static_cast<unsigned char>(c) < 0x20) {
                throw std::runtime_error("Caracter de control en cadena JSON");
            }
            if (c != '\\') { result += c; continue; }
            if (position >= text.size()) break;
            char escaped = text[position++];
            if (escaped == '"' || escaped == '\\' || escaped == '/') result += escaped;
            else if (escaped == 'b') result += '\b';
            else if (escaped == 'f') result += '\f';
            else if (escaped == 'n') result += '\n';
            else if (escaped == 'r') result += '\r';
            else if (escaped == 't') result += '\t';
            else if (escaped == 'u') {
                unsigned code = hex4();
                if (code >= 0xD800 && code <= 0xDBFF) {
                    if (position + 1 >= text.size() || text[position] != '\\' ||
                        text[position + 1] != 'u') throw std::runtime_error("Par Unicode incompleto");
                    position += 2;
                    unsigned low = hex4();
                    if (low < 0xDC00 || low > 0xDFFF) throw std::runtime_error("Par Unicode invalido");
                    code = 0x10000 + ((code - 0xD800) << 10) + low - 0xDC00;
                } else if (code >= 0xDC00 && code <= 0xDFFF) {
                    throw std::runtime_error("Par Unicode invalido");
                }
                utf8(result, code);
            } else throw std::runtime_error("Escape JSON invalido");
        }
        throw std::runtime_error("Cadena JSON sin cerrar");
    }
    bool digit() const {
        return position < text.size() && text[position] >= '0' && text[position] <= '9';
    }
    void digits() {
        if (!digit()) throw std::runtime_error("Numero JSON invalido");
        while (digit()) ++position;
    }
    CampoJSON value() {
        CampoJSON field;
        char first = peek();
        if (first == '"') { field.type = 's'; field.value = stringValue(); }
        else if (first == '-' || (first >= '0' && first <= '9')) {
            std::size_t start = position;
            if (text[position] == '-') ++position;
            if (!digit()) throw std::runtime_error("Numero JSON invalido");
            if (text[position] == '0') ++position;
            else digits();
            if (position < text.size() && text[position] == '.') { ++position; digits(); }
            if (position < text.size() && (text[position] == 'e' || text[position] == 'E')) {
                ++position;
                if (position < text.size() && (text[position] == '+' || text[position] == '-')) ++position;
                digits();
            }
            field.type = 'n';
            field.value = text.substr(start, position - start);
        } else if (first == '{') {
            object();
        } else if (first == '[') {
            if (++depth > 64) throw std::runtime_error("JSON demasiado anidado");
            require('[');
            if (peek() != ']') {
                while (true) {
                    value();
                    if (peek() != ',') break;
                    ++position;
                }
            }
            require(']');
            --depth;
        } else {
            bool found = false;
            for (const std::string literal : {"true", "false", "null"}) {
                if (text.compare(position, literal.size(), literal) == 0) {
                    position += literal.size(); found = true; break;
                }
            }
            if (!found) throw std::runtime_error("Valor JSON invalido");
        }
        return field;
    }
    std::vector<CampoJSON> object() {
        if (++depth > 64) throw std::runtime_error("JSON demasiado anidado");
        require('{');
        std::vector<CampoJSON> fields;
        if (peek() != '}') {
            while (true) {
                std::string name = stringValue();
                require(':');
                CampoJSON field = value();
                field.name = name;
                for (const CampoJSON& previous : fields) {
                    if (previous.name == name) throw std::runtime_error("Campo JSON repetido: " + name);
                }
                fields.push_back(field);
                if (peek() != ',') break;
                ++position;
            }
        }
        require('}');
        --depth;
        return fields;
    }

public:
    explicit ObjetoJSON(const std::string& line) : text(line) {}
    std::vector<CampoJSON> parse() {
        std::vector<CampoJSON> fields = object();
        if (peek() != '\0' || position != text.size()) throw std::runtime_error("Texto extra despues del objeto");
        return fields;
    }
};

inline const CampoJSON& buscarCampo(const std::vector<CampoJSON>& fields,
                                  const std::string& name, char type) {
    for (const CampoJSON& field : fields) {
        if (field.name == name) {
            if (field.type != type) throw std::runtime_error("Tipo incorrecto en " + name);
            return field;
        }
    }
    throw std::runtime_error("Falta el campo " + name);
}

inline int enteroJSON(const std::vector<CampoJSON>& fields, const std::string& name) {
    const std::string& value = buscarCampo(fields, name, 'n').value;
    int result = 0;
    auto converted = std::from_chars(value.data(), value.data() + value.size(), result);
    if (converted.ec != std::errc() || converted.ptr != value.data() + value.size()) {
        throw std::runtime_error("Se esperaba un entero valido en " + name);
    }
    return result;
}

inline bool leerRegistro(const std::string& line, Registro& record, std::string& error) {
    try {
        std::vector<CampoJSON> fields = ObjetoJSON(line).parse();
        Registro candidate;
        candidate.month = buscarCampo(fields, "month", 's').value;
        candidate.day = enteroJSON(fields, "day");
        candidate.year = enteroJSON(fields, "year");
        candidate.time = buscarCampo(fields, "time", 's').value;
        candidate.ip = buscarCampo(fields, "ip", 's').value;
        candidate.message = buscarCampo(fields, "message", 's').value;
        if (!candidate.validar(error)) return false;
        record = candidate;
        error.clear();
        return true;
    } catch (const std::runtime_error& e) {
        error = e.what();
        return false;
    }
}

struct RegistroInvalido {
    std::size_t position;
    std::size_t line;
    std::string reason;
};

struct ReporteLectura {
    std::size_t read = 0;
    std::vector<RegistroInvalido> invalid;
};

inline std::string recortar(const std::string& text) {
    std::size_t start = text.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) return "";
    return text.substr(start, text.find_last_not_of(" \t\r\n") - start + 1);
}

// IA (resumen): "Leer y validar log607-3.json". Aceptada: se omiten los invalidos y se reporta su posicion y motivo.
inline bool cargarArchivo(const std::string& path, std::vector<Registro>& records,
                          BST<std::uint32_t>& ips, ReporteLectura& report,
                          std::string& error) {
    std::ifstream input(path);
    if (!input) { error = "No se pudo abrir el archivo: " + path; return false; }
    records.clear();
    ips.clear();
    report = ReporteLectura{};
    std::string line;
    std::size_t lineNumber = 0;
    bool opened = false, closed = false, previousComma = true;
    while (std::getline(input, line)) {
        ++lineNumber;
        if (lineNumber == 1 && line.compare(0, 3, "\xEF\xBB\xBF") == 0) line.erase(0, 3);
        line = recortar(line);
        if (line.empty()) continue;
        if (closed) { error = "Hay texto despues del arreglo JSON"; return false; }
        if (!opened) {
            if (line == "[]" || line == "[ ]") { opened = closed = true; continue; }
            if (line != "[") { error = "Se esperaba [ en una linea independiente"; return false; }
            opened = true;
            continue;
        }
        if (line == "]") {
            if (report.read > 0 && previousComma) { error = "Coma sobrante al final del arreglo"; return false; }
            closed = true;
            continue;
        }
        if (!previousComma) { error = "Falta una coma entre los objetos JSON"; return false; }
        previousComma = line.back() == ',';
        if (previousComma) line.pop_back();
        ++report.read;
        Registro record;
        std::string reason;
        if (leerRegistro(line, record, reason)) {
            records.push_back(record);
            ips.insert(record.ipNumber);
        } else report.invalid.push_back({report.read, lineNumber, reason});
    }
    if (input.bad()) { error = "Error al leer el archivo"; return false; }
    if (!opened || !closed) { error = "Arreglo JSON incompleto"; return false; }
    error.clear();
    return true;
}

#endif
