#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
#include <random>
#include <stdexcept>
#include <limits>
using namespace std;

int seqSearch(vector<int> &list, int data) {
    for (int i = 0; i < (int) list.size(); i++) {
        if (list[i] == data) {
            return i;
        }
    }

    throw out_of_range("No se encontro el valor");
}

template <typename T>
int binarySearch(vector<T> &list, T data) {
    int left = 0;
    int right = (int) list.size() - 1;

    while (left <= right) {
        int mid = (left + right) / 2;

        if (data == list[mid]) {
            return mid;
        }
        else {
            if (data < list[mid]) {
                right = mid - 1;
            }
            else {
                left = mid + 1;
            }
        }
    }

    throw out_of_range("No se encontro el valor");
}

int main() {
    vector<int> list;
    random_device rd;
    mt19937 generator(rd());
    uniform_int_distribution<int> distribution(1, 1000000);

    for (int i = 0; i < 10000; i++) {
        list.push_back(distribution(generator));
    }

    sort(list.begin(), list.end());

    int data;

    while (true) {
        cout << "Ingresa un entero entre 1 y 1000000 (0 para salir): ";

        if (!(cin >> data)) {
            if (cin.eof()) {
                break;
            }
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Entrada invalida" << endl;
            continue;
        }

        if (data == 0) {
            break;
        }

        if (data < 1 || data > 1000000) {
            cout << "Numero fuera de rango" << endl;
            continue;
        }

        int seqIndex = -1;
        auto start = chrono::steady_clock::now();

        try {
            seqIndex = seqSearch(list, data);
        } catch (const out_of_range &e) {
            seqIndex = -1;
        }

        auto end = chrono::steady_clock::now();
        auto seqTime = chrono::duration_cast<chrono::nanoseconds>(end - start).count();

        int binaryIndex = -1;
        start = chrono::steady_clock::now();

        try {
            binaryIndex = binarySearch(list, data);
        } catch (const out_of_range &e) {
            binaryIndex = -1;
        }

        end = chrono::steady_clock::now();
        auto binaryTime = chrono::duration_cast<chrono::nanoseconds>(end - start).count();

        if (seqIndex != -1) {
            cout << "Secuencial: el valor se encuentra en: " << seqIndex << endl;
        }
        else {
            cout << "Secuencial: no se encontro el valor" << endl;
        }
        cout << "Tiempo: " << seqTime << " nanosegundos" << endl;

        if (binaryIndex != -1) {
            cout << "Binaria: el valor se encuentra en: " << binaryIndex << endl;
        }
        else {
            cout << "Binaria: no se encontro el valor" << endl;
        }
        cout << "Tiempo: " << binaryTime << " nanosegundos" << endl;
    }

    return 0;
}
