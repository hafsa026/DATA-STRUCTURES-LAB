#include <iostream>
#include <string>
using namespace std;

struct Task {
    string name;
    int priority; // higher = more urgent
};

class PriorityQueue {
    Task heap[100];
    int size;
public:
    PriorityQueue() { size = 0; }

    void enqueue(string n, int p) {
        heap[size] = {n, p};
        int i = size;
        size++;
        while (i > 0 && heap[(i - 1) / 2].priority < heap[i].priority) {
            swap(heap[i], heap[(i - 1) / 2]);
            i = (i - 1) / 2;
        }
        cout << "Task \"" << n << "\" added with priority " << p << ".\n";
    }

    void dequeue() {
        if (size == 0) {
            cout << "Priority Queue is empty!\n";
            return;
        }
        cout << "Processing task: \"" << heap[0].name
             << "\" (Priority: " << heap[0].priority << ")\n";
        heap[0] = heap[size - 1];
        size--;
        int i = 0;
        while (true) {
            int l = 2 * i + 1, r = 2 * i + 2, largest = i;
            if (l < size && heap[l].priority > heap[largest].priority) largest = l;
            if (r < size && heap[r].priority > heap[largest].priority) largest = r;
            if (largest == i) break;
            swap(heap[i], heap[largest]);
            i = largest;
        }
    }

    void display() {
        if (size == 0) { cout << "Queue is empty.\n"; return; }
        cout << "Tasks in priority order:\n";
        for (int i = 0; i < size; i++)
            cout << i + 1 << ". " << heap[i].name
                 << " (Priority: " << heap[i].priority << ")\n";
    }
};

int main() {
    PriorityQueue pq;
    int choice, prio;
    string name;
    do {
        cout << "\n--- Priority Queue Menu ---\n";
        cout << "1. Add Task\n2. Process Highest Priority Task\n3. Display All Tasks\n4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        switch (choice) {
            case 1:
                cout << "Enter task name: "; cin >> name;
                cout << "Enter priority: "; cin >> prio;
                pq.enqueue(name, prio);
                break;
            case 2: pq.dequeue(); break;
            case 3: pq.display(); break;
            case 4: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while (choice != 4);
    return 0;
}