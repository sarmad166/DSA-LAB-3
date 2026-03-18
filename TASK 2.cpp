#include <iostream>
using namespace std;

// Abstract Stack Class
template <typename T>
class AbstractStack {
public:
    virtual void push(T value) = 0;
    virtual T pop() = 0;
    virtual T top() const = 0;
    virtual bool isEmpty() const = 0;
    virtual bool isFull() const = 0;
    virtual ~AbstractStack() {}
};

// Enhanced Stack Class with Minimum Tracker
template <typename T>
class myStack : public AbstractStack<T> {
private:
    T* arr;        // main stack
    T* minArr;     // stack to track minimum
    int capacity;
    int topIndex;
    int minTop;

public:
    myStack(int size) {
        capacity = size;
        arr = new T[capacity];
        minArr = new T[capacity];
        topIndex = -1;
        minTop = -1;
    }

    ~myStack() {
        delete[] arr;
        delete[] minArr;
    }

    void push(T value) {
        if (isFull()) {
            cout << "Stack is Full!\n";
            return;
        }
        arr[++topIndex] = value;

        // Maintain min stack
        if (minTop == -1 || value <= minArr[minTop]) {
            minArr[++minTop] = value;
        }
    }

    T pop() {
        if (isEmpty()) {
            cout << "Stack is Empty!\n";
            return -1;
        }
        T popped = arr[topIndex--];

        // Update min stack
        if (popped == minArr[minTop]) {
            minTop--;
        }
        return popped;
    }

    T top() const {
        if (isEmpty()) {
            cout << "Stack is Empty!\n";
            return -1;
        }
        return arr[topIndex];
    }

    T getMin() const {
        if (minTop == -1) {
            cout << "Stack is Empty!\n";
            return -1;
        }
        return minArr[minTop];
    }

    bool isEmpty() const {
        return topIndex == -1;
    }

    bool isFull() const {
        return topIndex == capacity - 1;
    }

    void display() const {
        if (isEmpty()) {
            cout << "Stack is Empty\n";
            return;
        }
        cout << "Stack (Top to Bottom):\n";
        for (int i = topIndex; i >= 0; i--) {
            cout << arr[i] << endl;
        }
    }
};

// Main Function
int main() {
    int size;
    cout << "Enter stack size: ";
    cin >> size;

    myStack<int> s(size);

    int choice, value;

    do {
        cout << "\n--- Enhanced Stack Menu ---\n";
        cout << "1. Push element\n";
        cout << "2. Pop element\n";
        cout << "3. Show top element\n";
        cout << "4. Check if stack is empty\n";
        cout << "5. Check if stack is full\n";
        cout << "6. Display stack elements\n";
        cout << "7. Show minimum element\n";
        cout << "8. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter value: ";
            cin >> value;
            s.push(value);
            break;

        case 2:
            cout << "Popped: " << s.pop() << endl;
            break;

        case 3:
            cout << "Top element: " << s.top() << endl;
            break;

        case 4:
            cout << (s.isEmpty() ? "Stack is Empty\n" : "Stack is Not Empty\n");
            break;

        case 5:
            cout << (s.isFull() ? "Stack is Full\n" : "Stack is Not Full\n");
            break;

        case 6:
            s.display();
            break;

        case 7:
            cout << "Minimum element: " << s.getMin() << endl;
            break;

        case 8:
            cout << "Exiting...\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 8);

    return 0;
}