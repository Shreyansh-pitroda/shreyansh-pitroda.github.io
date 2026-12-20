#include <iostream>
using namespace std;

class CircularBuffer {
public:
    int capacity;
    int head;
    int tail;
    int count;
    double* data;

    // Default constructor
    CircularBuffer() : capacity(3), head(0), tail(0), count(0) {
        data = new double[capacity];
    }

    // Parameterized constructor
    CircularBuffer(int n) : capacity(n), head(0), tail(0), count(0) {
        data = new double[capacity];
    }

    // Destructor
    ~CircularBuffer() {
        delete[] data;
    }

    bool isFull() {
        return count == capacity;
    }

    bool isEmpty() {
        return count == 0;
    }

    int size() {
        return count;
    }

    void push(double val) {
        data[head] = val;
        head = (head + 1) % capacity;

        if (count < capacity) {
            count++;
        } else {
            tail = (tail + 1) % capacity;
        }
    }

    double pop() {
        if (isEmpty()) return 0.0;
        double val = data[tail];
        tail = (tail + 1) % capacity;
        count--;
        return val;
    }

    void print() {
        for (int i = 0; i < count; i++) {
            cout << data[(tail + i) % capacity] << " ";
        }
        cout << endl;
    }
};

int main() {
    CircularBuffer buf(3);
    buf.push(10.0);
    buf.push(20.0);
    buf.push(30.0);
    buf.push(40.0);  // overwrites 10
    buf.print();     // should print: 20 30 40
    cout << buf.pop() << endl;  // should print: 20
    buf.print();     // should print: 30 40
}