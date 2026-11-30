//
// Created by Diego Villanueva Fernandez on 13/11/26.
// Matricula: A01199495
//

# pragma once
#include <string>

using namespace std;

struct Edge {
    string source;
    string target;
    int weight;
    Edge() : source(""), target(""), weight(0) {};
};