#include "MyStack.h"
#include<iostream>
using namespace std;
template <typename T>
myStack<T>::myStack(int size) {
    capacity = size;
    arr = new T[capacity];
    topIndex = -1;
}


template <typename T>
myStack<T>::~myStack() {
    delete[] arr;
}


template <typename T>
void myStack<T>::push(T value) {
    if (isFull()) {
        cout << "Stack is Full!\n";
    } else {
        arr[++topIndex] = value;
    }
}




template <typename T>
T myStack<T>::pop() {
    if (isEmpty()) {
        cout << "Stack is Empty!\n";
        return -1;
    } else {
        return arr[topIndex--];
    }
}


template <typename T>
T myStack<T>::top() const {
    if (isEmpty()) {
        cout << "Stack is Empty!\n";
        return -1;
    } else {
        return arr[topIndex];
    }
}


template <typename T>
bool myStack<T>::isEmpty() const {
    return topIndex == -1;
}


template <typename T>
bool myStack<T>::isFull() const {
    return topIndex == capacity - 1;
}


template <typename T>
void myStack<T>::display() const {
    if (isEmpty()) {
        cout << "Stack is Empty\n";
    } else {
        cout << "Stack (Top to Bottom):\n";
        for (int i = topIndex; i >= 0; i--) {
            cout << arr[i] << endl;
        }
    }
}


