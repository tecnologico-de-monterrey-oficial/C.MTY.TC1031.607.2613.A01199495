cmake_minimum_required(VERSION 3.16)
project(C_MTY_TC1031_607_2613_A01199495)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(C_MTY_TC1031_607_2613_A01199495
        Assignments/Act2.2-DoublyLinkedList/DoublyLinkedList.cpp
)

add_executable(Evidence2
        Evidences/Evidence2/src/main.cpp
)

add_executable(TestStructures
        Evidences/Evidence2/tests/TestStructures.cpp
)

add_executable(Act25BST
        Assignments/Act2.5-BST/main.cpp
)

add_executable(Act14SearchAlgorithms
        Assignments/Act1.4-SearchAlgorithms/Act14SearchAlgorithms.cpp
)

add_executable(Act14UniqueCharacter
        Assignments/Act1.4-SearchAlgorithms/Act14UniqueCharacter.cpp
)

add_executable(Act27Heap
        Assignments/Act2.7-Heap/Heap-test.cpp
)

enable_testing()

add_subdirectory(Evidences/Evidence3)

add_executable(Act31Graph
        Assignments/Act3.1-Graph/main.cpp
)

add_executable(Act31GraphTests
        Assignments/Act3.1-Graph/tests/GraphTests.cpp
)

add_test(
        NAME Act31GraphTests
        COMMAND Act31GraphTests
)

add_executable(Act32HashTable
        Assignments/Act3.2-HashTable/main.cpp
)

add_executable(Act32HashTests
        Assignments/Act3.2-HashTable/tests/HashTests.cpp
)

add_test(
        NAME Act32HashTests
        COMMAND Act32HashTests
)

set_target_properties(Act32HashTable PROPERTIES
        VS_DEBUGGER_WORKING_DIRECTORY
        "${CMAKE_CURRENT_SOURCE_DIR}/Assignments/Act3.2-HashTable"
)

add_executable(Evidence4
        Evidences/Evidence4/main.cpp
        Evidences/Evidence4/Normalizacion.h
        Evidences/Evidence4/TablaCiudades.h
        Evidences/Evidence4/Ruta.h
        Evidences/Evidence4/GrafoCiudades.h
        Evidences/Evidence4/LectorCSV.h
        Evidences/Evidence4/OrdenCiudades.h
        Evidences/Evidence4/Salidas.h
        Evidences/Evidence4/PruebasSalidas.h
        Evidences/Evidence4/Recorridos.h
        Evidences/Evidence4/PruebasRecorridos.h
        Evidences/Evidence4/Dijkstra.h
        Evidences/Evidence4/PruebasDijkstra.h
        Evidences/Evidence4/ExperimentoHash.h
        Evidences/Evidence4/PruebasExperimentoHash.h
)

add_executable(Evidence4Tests
        Evidences/Evidence4/tests.cpp
)

add_test(
        NAME Evidence4Tests
        COMMAND Evidence4Tests
)

set_tests_properties(Evidence4Tests PROPERTIES
        WORKING_DIRECTORY
        "${CMAKE_CURRENT_SOURCE_DIR}/Evidences/Evidence4"
)