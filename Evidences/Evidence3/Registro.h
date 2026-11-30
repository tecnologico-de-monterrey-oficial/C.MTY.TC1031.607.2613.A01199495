#ifndef EVIDENCE3_REGISTRO_H
#define EVIDENCE3_REGISTRO_H

#include <cctype>
#include <cstdint>
#include <iomanip>
#include <sstream>
#include <string>

inline int numeroMes(const std::string& month) {
    const std::string months[] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun",
                                  "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
    for (int i = 0; i < 12; ++i) if (month == months[i]) return i + 1;
    return 0;
}

inline bool fechaValida(int year, int month, int day) {
    if (year < 1 || month < 1 || month > 12 || day < 1) return false;
    const int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int maximum = days[month - 1];
    bool leap = year % 400 == 0 || (year % 4 == 0 && year % 100 != 0);
    if (month == 2 && leap) ++maximum;
    return day <= maximum;
}

inline bool convertirIP(const std::string& ip, std::uint32_t& number) {
    std::uint32_t result = 0;
    std::size_t position = 0;
    for (int part = 0; part < 4; ++part) {
        int value = 0;
        int digits = 0;
        while (position < ip.size() && ip[position] >= '0' && ip[position] <= '9') {
            if (++digits > 3) return false;
            value = value * 10 + (ip[position++] - '0');
        }
        if (digits == 0 || value > 255) return false;
        result = (result << 8) | static_cast<std::uint32_t>(value);
        if (part < 3 && (position >= ip.size() || ip[position++] != '.')) return false;
    }
    if (position != ip.size()) return false;
    number = result;
    return true;
}

inline std::string textoIP(std::uint32_t number) {
    return std::to_string((number >> 24) & 255) + "." +
           std::to_string((number >> 16) & 255) + "." +
           std::to_string((number >> 8) & 255) + "." +
           std::to_string(number & 255);
}

inline bool convertirHora(const std::string& time, int& seconds) {
    if (time.size() != 8 || time[2] != ':' || time[5] != ':') return false;
    for (std::size_t i = 0; i < time.size(); ++i) {
        if (i != 2 && i != 5 && (time[i] < '0' || time[i] > '9')) return false;
    }
    int h = (time[0] - '0') * 10 + time[1] - '0';
    int m = (time[3] - '0') * 10 + time[4] - '0';
    int s = (time[6] - '0') * 10 + time[7] - '0';
    if (h > 23 || m > 59 || s > 59) return false;
    seconds = h * 3600 + m * 60 + s;
    return true;
}

struct Registro {
    std::string month;
    int day = 0;
    int year = 0;
    std::string time;
    std::string ip;
    std::string message;
    std::uint32_t ipNumber = 0;
    int monthNumber = 0;
    int seconds = 0;

    bool validar(std::string& error) {
        monthNumber = numeroMes(month);
        if (monthNumber == 0) error = "Mes invalido";
        else if (!fechaValida(year, monthNumber, day)) error = "Fecha inexistente";
        else if (!convertirHora(time, seconds)) error = "Hora invalida";
        else if (!convertirIP(ip, ipNumber)) error = "Direccion IP invalida";
        else {
            bool hasText = false;
            for (unsigned char c : message) if (!std::isspace(c)) hasText = true;
            if (!hasText) error = "Mensaje vacio";
            else { error.clear(); return true; }
        }
        return false;
    }

    bool operator<(const Registro& other) const {
        if (ipNumber != other.ipNumber) return ipNumber < other.ipNumber;
        if (year != other.year) return year < other.year;
        if (monthNumber != other.monthNumber) return monthNumber < other.monthNumber;
        if (day != other.day) return day < other.day;
        if (seconds != other.seconds) return seconds < other.seconds;
        return message < other.message;
    }
    bool operator>(const Registro& other) const { return other < *this; }

    std::string toString() const {
        std::ostringstream output;
        output << month << ' ' << std::setfill('0') << std::setw(2) << day
               << ' ' << year << ' ' << time << ' ' << ip << ' ' << message;
        return output.str();
    }
};

#endif
