#include <iostream>
#include <string>
using namespace std;

// a. Struct appropriate for the system
struct Patient {
    int id;
    string name;
    int condition; // b. Priority factor (1 = Critical, 2 = Serious, 3 = Normal)
};

class HospitalPriorityQueue {
    Patient heap[100];
    int size;

    // Helper function to swap two patients
    void swap(Patient &a, Patient &b) {
        Patient temp = a;
        a = b;
        b = temp;
    }

public:
    HospitalPriorityQueue() {
        size = 0;
    }

    // Function to register a new patient
    void registerPatient(int id, string name, int condition) {
        heap[size] = {id, name, condition};
        int i = size;
        size++;

        // Bubble up (Heapify up)
        // Note: For Min-Heap, smaller condition number gets higher priority.
        // If your instructor wants larger number = higher priority, change '<' to '>'
        while (i > 0 && heap[(i - 1) / 2].condition > heap[i].condition) {
            swap(heap[i], heap[(i - 1) / 2]);
            i = (i - 1) / 2;
        }
        cout << "\n[SUCCESS] Patient " << name << " registered successfully.\n";
    }

    // Function to treat the most critical patient
    void treatPatient() {
        if (size == 0) {
            cout << "\n[ERROR] No patients in the queue.\n";
            return;
        }

        Patient criticalPatient = heap[0];
        cout << "\n============================================\n";
        cout << " NOW TREATING: " << criticalPatient.name 
             << " (ID: " << criticalPatient.id << ")\n";
        cout << " Condition Code: " << criticalPatient.condition 
             << " (1=Critical, 2=Serious, 3=Normal)\n";
        cout << "============================================\n";

        // Replace root with last element and decrease size
        heap[0] = heap[size - 1];
        size--;

        // Heapify down
        int i = 0;
        while (true) {
            int left = 2 * i + 1;
            int right = 2 * i + 2;
            int smallest = i;

            if (left < size && heap[left].condition < heap[smallest].condition)
                smallest = left;
            if (right < size && heap[right].condition < heap[smallest].condition)
                smallest = right;

            if (smallest == i) break;

            swap(heap[i], heap[smallest]);
            i = smallest;
        }
    }

    // Function to display all waiting patients
    void displayQueue() {
        if (size == 0) {
            cout << "\n[EMPTY] No patients waiting.\n";
            return;
        }

        cout << "\n--- Current Patient Queue ---\n";
        for (int i = 0; i < size; i++) {
            cout << "ID: " << heap[i].id 
                 << " | Name: " << heap[i].name 
                 << " | Condition: " << heap[i].condition << "\n";
        }
        cout << "-----------------------------\n";
    }
};

int main() {
    HospitalPriorityQueue hospital;
    int choice, id, condition;
    string name;

    do {
        cout << "\n==================================\n";
        cout << "  HOSPITAL REGISTRATION SYSTEM\n";
        cout << "==================================\n";
        cout << "1. Register a Patient\n";
        cout << "2. Treat Next Critical Patient\n";
        cout << "3. Display Waiting Queue\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter Patient ID: ";
                cin >> id;
                cout << "Enter Patient Name: ";
                cin >> name;
                cout << "Enter Condition (1 = Critical, 2 = Serious, 3 = Normal): ";
                cin >> condition;
                hospital.registerPatient(id, name, condition);
                break;
            case 2:
                hospital.treatPatient();
                break;
            case 3:
                hospital.displayQueue();
                break;
            case 4:
                cout << "Exiting system...\n";
                break;
            default:
                cout << "Invalid choice!\n";
        }
    } while (choice != 4);

    return 0;
}