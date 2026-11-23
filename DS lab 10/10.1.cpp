#include <iostream>
using namespace std;

class MaxHeap {
    int arr[100];
    int size;
public:
    MaxHeap() { size = 0; }

    void insert(int val) {
        if (size == 100) {
            cout << "Heap is full!\n";
            return;
        }
        arr[size] = val;
        int i = size;
        size++;
        // Bubble up (heapify up)
        while (i > 0 && arr[(i - 1) / 2] < arr[i]) {
            swap(arr[i], arr[(i - 1) / 2]);
            i = (i - 1) / 2;
        }
        cout << val << " inserted into heap.\n";
    }

    void deleteMax() {
        if (size == 0) {
            cout << "Heap is empty!\n";
            return;
        }
        int maxVal = arr[0];
        arr[0] = arr[size - 1];
        size--;
        // Heapify down
        int i = 0;
        while (true) {
            int left = 2 * i + 1;
            int right = 2 * i + 2;
            int largest = i;
            if (left < size && arr[left] > arr[largest]) largest = left;
            if (right < size && arr[right] > arr[largest]) largest = right;
            if (largest == i) break;
            swap(arr[i], arr[largest]);
            i = largest;
        }
        cout << "Deleted max value: " << maxVal << "\n";
    }

    void display() {
        if (size == 0) {
            cout << "Heap is empty.\n";
            return;
        }
        cout << "Heap contents: ";
        for (int i = 0; i < size; i++)
            cout << arr[i] << " ";
        cout << "\n";
    }

    int getMax() { return size > 0 ? arr[0] : -1; }
    bool isEmpty() { return size == 0; }
};

int main() {
    MaxHeap h;
    int choice, val;
    do {
        cout << "\n--- Max Heap Menu ---\n";
        cout << "1. Insert\n2. Delete Max\n3. Display\n4. Get Max\n5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        switch (choice) {
            case 1: cout << "Enter value: "; cin >> val; h.insert(val); break;
            case 2: h.deleteMax(); break;
            case 3: h.display(); break;
            case 4: if (!h.isEmpty()) cout << "Max: " << h.getMax() << "\n";
                    else cout << "Heap empty\n"; break;
            case 5: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while (choice != 5);
    return 0;
}