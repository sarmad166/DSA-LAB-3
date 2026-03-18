#include <iostream>
#include <string>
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

// Generic Stack Class
template <typename T>
class myStack : public AbstractStack<T> {
private:
    T* arr;
    int capacity;
    int topIndex;

public:
    myStack(int size) {
        capacity = size;
        arr = new T[capacity];
        topIndex = -1;
    }

    ~myStack() {
        delete[] arr;
    }

    void push(T value) {
        if (isFull()) {
            cout << "Stack is full!\n";
            return;
        }
        arr[++topIndex] = value;
    }

    T pop() {
        if (isEmpty()) {
            cout << "Stack is empty!\n";
            return T(); // return default value
        }
        return arr[topIndex--];
    }

    T top() const {
        if (isEmpty()) {
            cout << "Stack is empty!\n";
            return T();
        }
        return arr[topIndex];
    }

    bool isEmpty() const {
        return topIndex == -1;
    }

    bool isFull() const {
        return topIndex == capacity - 1;
    }
};

// Action struct for text editor
struct Action {
    char type; // 'I' = insert, 'D' = delete
    char ch;
};

int main() {
    string text = "";
    myStack<Action> undoStack(100);
    myStack<Action> redoStack(100);

    int choice;
    char ch;

    do {
        cout << "\n--- Text Editor Menu ---\n";
        cout << "1. Type a character\n";
        cout << "2. Delete last character\n";
        cout << "3. Undo\n";
        cout << "4. Redo\n";
        cout << "5. Show text\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter character to type: ";
            cin >> ch;
            text.push_back(ch);
            undoStack.push({'I', ch});
            break;

        case 2:
            if (!text.empty()) {
                ch = text.back();
                text.pop_back();
                undoStack.push({'D', ch});
            } else {
                cout << "Nothing to delete\n";
            }
            break;

        case 3: // Undo
            if (!undoStack.isEmpty()) {
                Action act = undoStack.pop();
                if (act.type == 'I') text.pop_back();
                else text.push_back(act.ch);
                redoStack.push(act);
            } else {
                cout << "Nothing to undo\n";
            }
            break;

        case 4: // Redo
            if (!redoStack.isEmpty()) {
                Action act = redoStack.pop();
                if (act.type == 'I') text.push_back(act.ch);
                else text.pop_back();
                undoStack.push(act);
            } else {
                cout << "Nothing to redo\n";
            }
            break;

        case 5:
            cout << "Current text: " << text << endl;
            break;

        case 6:
            cout << "Exiting...\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 6);

    return 0;
}