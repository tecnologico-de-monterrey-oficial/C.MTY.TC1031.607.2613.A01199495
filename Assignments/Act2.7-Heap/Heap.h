
#ifndef ACT27_HEAP_H
#define ACT27_HEAP_H

#include <cstddef>
#include <functional>
#include <iostream>
#include <stdexcept>
#include <vector>
template <typename T, typename Compare = std::less<T>>
class Heap {
private:
    std::vector<T> heap;
    Compare compare;
    std::size_t comparisons = 0;

    bool higherPriority(const T& a, const T& b) {
        ++comparisons;
        return compare(b, a);
    }

    void swap(std::size_t a, std::size_t b) {
        T temp = heap[a];
        heap[a] = heap[b];
        heap[b] = temp;
    }

    void shiftUp(std::size_t index) {
        while (index > 0) {
            std::size_t father = (index - 1) / 2;
            if (!higherPriority(heap[index], heap[father])) break;
            swap(index, father);
            index = father;
        }
    }

    // IA (resumen): "Usa estos archivos como base del Heap". Aceptada: el comparador permite usar MaxHeap y MinHeap.
    void shiftDown(std::size_t index) {
        while (index < heap.size() / 2) {
            std::size_t first = index * 2 + 1;
            std::size_t second = first + 1;
            std::size_t selected = first;
            if (second < heap.size() && higherPriority(heap[second], heap[first])) {
                selected = second;
            }
            if (!higherPriority(heap[selected], heap[index])) break;
            swap(index, selected);
            index = selected;
        }
    }

public:
    explicit Heap(Compare comparator = Compare()) : compare(comparator) {}

    explicit Heap(const std::vector<T>& list, Compare comparator = Compare())
        : heap(list), compare(comparator) {
        for (std::size_t parent = heap.size() / 2; parent > 0; --parent) {
            shiftDown(parent - 1);
        }
    }

    void push(const T& data) {
        heap.push_back(data);
        shiftUp(heap.size() - 1);
    }

    T pop() {
        if (empty()) throw std::out_of_range("El heap esta vacio");
        T data = heap[0];
        if (heap.size() == 1) {
            heap.pop_back();
            return data;
        }
        heap[0] = heap.back();
        heap.pop_back();
        shiftDown(0);
        return data;
    }

    T top() const {
        if (empty()) throw std::out_of_range("El heap esta vacio");
        return heap[0];
    }

    bool empty() const { return heap.empty(); }
    std::size_t size() const { return heap.size(); }

    int height() const {
        int levels = 0;
        for (std::size_t nodes = heap.size(); nodes > 0; nodes /= 2) ++levels;
        return levels;
    }

    std::size_t getComparisons() const { return comparisons; }
    void resetComparisons() { comparisons = 0; }

    void print() const {
        for (const T& value : heap) std::cout << value << ' ';
        std::cout << '\n';
    }

    void printTree(std::size_t index = 0, int space = 0) const {
        if (index >= heap.size()) return;
        space += 5;
        printTree(index * 2 + 2, space);
        for (int i = 5; i < space; ++i) std::cout << ' ';
        std::cout << heap[index] << '\n';
        printTree(index * 2 + 1, space);
    }
};

template <typename T>
class MinHeap : public Heap<T, std::greater<T>> {
public:
    using Heap<T, std::greater<T>>::Heap;
};

template <typename T, typename Compare>
std::vector<T> heapSort(const std::vector<T>& list, Compare comparator,
                        std::size_t& comparisons, int& height, int repetitions = 1) {
    std::vector<T> result;
    result.reserve(list.size() * static_cast<std::size_t>(repetitions));
    Heap<T, Compare> heap(comparator);
    for (int repetition = 0; repetition < repetitions; ++repetition) {
        for (const T& value : list) heap.push(value);
    }
    height = heap.height();
    while (!heap.empty()) result.push_back(heap.pop());
    comparisons = heap.getComparisons();
    return result;
}

template <typename T>
std::vector<T> heapSort(const std::vector<T>& list, bool ascending) {
    std::size_t comparisons = 0;
    int height = 0;
    if (ascending) return heapSort(list, std::greater<T>{}, comparisons, height);
    return heapSort(list, std::less<T>{}, comparisons, height);
}

#endif
