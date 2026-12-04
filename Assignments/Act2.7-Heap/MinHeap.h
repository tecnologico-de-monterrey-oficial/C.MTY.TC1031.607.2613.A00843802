//Isis Krystal Agramón Leal
//A00843802
#ifndef MinHeap_h
#define MinHeap_h

#include <vector>
#include <iostream>
#include <stdexcept>
using namespace std;

template <typename T>
class MinHeap {
private:
    vector<T> heap;
    void swap(int a, int b);
    void shiftDown(int aux);
public:
    MinHeap() {};
    MinHeap(vector<T> list);
    void push(T data);
    T pop();
    T top();
    bool empty();
    int size();
    void print();
    void printTree(int index, int space);
};

template <typename T>
void MinHeap<T>::shiftDown(int aux) {
    // Obtenemos el ultimo padre
    int lastParent = static_cast<int>(heap.size()) / 2 - 1;
    while (aux <= lastParent) {
        int first = aux * 2 + 1;
        int second = aux * 2 + 2;
        int elder = first;
        if (second < heap.size() && heap[second] < heap[first]) {
            elder = second;
        }
        if (heap[elder] < heap[aux]) {
            swap(aux, elder);
            aux = elder;
        } else {
            return;
        }
    }
}

template <typename T>
MinHeap<T>::MinHeap(vector<T> list) {
    heap = list;
    int parent = static_cast<int>(heap.size()) / 2 - 1;
    while (parent >= 0) {
        shiftDown(parent);
        parent--;
    }
}

template <typename T>
void MinHeap<T>::swap(int a, int b) {
    T temp = heap[a];
    heap[a] = heap[b];
    heap[b] = temp;
}

template <typename T>
T MinHeap<T>::pop() {
    if (empty()) {
        throw out_of_range("Heap is empty");
    }
    T data = heap[0];
    heap[0] = heap.back();
    heap.pop_back();
    if (!empty()) {
        shiftDown(0);
    }
    return data;
}

template <typename T>
void MinHeap<T>::push(T data) {
    // Agregamos el elemento al final
    heap.push_back(data);
    int index = heap.size() - 1;
    while (index > 0) {
        int father = (index - 1) / 2;
        if (heap[index] < heap[father]) {
            swap(index, father);
            index = father;
        } else {
            return;
        }
    }
}

template <typename T>
T MinHeap<T>::top() {
    if (empty()) {
        throw out_of_range("Heap is empty");
    }
    return heap[0];
}

template <typename T>
bool MinHeap<T>::empty() {
    return heap.empty();
}

template <typename T>
int MinHeap<T>::size() {
    return heap.size();
}

template <typename T>
void MinHeap<T>::print() {
    for (int i = 0; i < size(); i++) {
        cout << heap[i] << " ";
    }
    cout << endl;
}

template <typename T>
void MinHeap<T>::printTree(int index, int space) {
    if (index >= size()) {
        return;
    }
    space += 5;
    printTree(2 * index + 2, space);
    cout << endl;
    for (int i = 5; i < space; i++) {
        cout << " ";
    }
    cout << heap[index] << endl;
    printTree(2 * index + 1, space);
}

#endif