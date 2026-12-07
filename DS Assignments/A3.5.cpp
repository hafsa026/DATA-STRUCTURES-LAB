#include <iostream>
#include <string>
using namespace std;

// Global variable to determine sorting criteria
// 1 = Fuel, 2 = Time, 3 = Passengers
int sortCriteria = 1; 

struct Plane
{
    char name;
    int minutes;    // Time to reach
    int fuel;       // Fuel remaining (liters)
    int passengers; // Passenger count
};

Plane heap[100];
int n = 0;

// Helper function to check if we should swap based on the current criteria
bool shouldSwap(Plane current, Plane parent)
{
    if (sortCriteria == 1)      return current.fuel < parent.fuel;
    else if (sortCriteria == 2) return current.minutes < parent.minutes;
    else                        return current.passengers < parent.passengers;
}

// Insert into Min Heap
void insert(Plane p)
{
    int i = n;
    heap[n] = p;
    n++;

    // Bubble up based on the chosen criteria
    while(i > 0 && shouldSwap(heap[i], heap[(i-1)/2]))
    {
        swap(heap[i], heap[(i-1)/2]);
        i = (i-1)/2;
    }
}

// Display Heap Tree
void display()
{
    cout << "\nMin Heap Tree:\n";

    int index = 0;
    int level = 0;

    while(index < n)
    {
        int nodes = 1 << level;

        for(int i = 0; i < nodes && index < n; i++)
        {
            cout << heap[index].name
                 << "(F:" << heap[index].fuel 
                 << ", T:" << heap[index].minutes 
                 << ", P:" << heap[index].passengers << ") ";
            index++;
        }

        cout << endl;
        level++;
    }
}

// Delete minimum and land plane
void deleteMin()
{
    if (sortCriteria == 1)
        cout << heap[0].name << " lands first (Fuel Priority: " << heap[0].fuel << " Ltr)\n";
    else if (sortCriteria == 2)
        cout << heap[0].name << " lands first (Time Priority: " << heap[0].minutes << " min)\n";
    else
        cout << heap[0].name << " lands first (Passenger Priority: " << heap[0].passengers << " pax)\n";

    heap[0] = heap[n-1];
    n--;

    int i = 0;

    // Heapify down based on the chosen criteria
    while(true)
    {
        int left = 2*i+1;
        int right = 2*i+2;
        int smallest = i;

        if(left < n && shouldSwap(heap[left], heap[smallest]))
            smallest = left;

        if(right < n && shouldSwap(heap[right], heap[smallest]))
            smallest = right;

        if(smallest == i)
            break;

        swap(heap[i], heap[smallest]);
        i = smallest;
    }
}

// Function to reset the heap to load new data
void resetHeap() {
    n = 0;
}

int main()
{
    // Updated fuel values
    int fuel[] = {37, 105, 41, 87, 313, 76, 225, 198, 76, 115};
    int minutes[] = {5, 15, 4, 20, 24, 12, 72, 60, 21, 25};
    // Added sample passenger data
    int passengers[] = {150, 200, 120, 300, 80, 250, 90, 180, 110, 210}; 
    char names[] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J'};

    // --- 1. SORT BY FUEL ---
    sortCriteria = 1; 
    for(int i = 0; i < 10; i++) {
        Plane p = {names[i], minutes[i], fuel[i], passengers[i]};
        insert(p);
    }
    cout << "=== CRITERIA: FUEL ===";
    display();
    cout << "\nPLANES LANDING ORDER:\n";
    while(n > 0) deleteMin();


    // --- 2. SORT BY TIME (DISTANCE) ---
    resetHeap();
    sortCriteria = 2;
    for(int i = 0; i < 10; i++) {
        Plane p = {names[i], minutes[i], fuel[i], passengers[i]};
        insert(p);
    }
    cout << "\n\n=== CRITERIA: TIME (DISTANCE) ===";
    display();
    cout << "\nPLANES LANDING ORDER:\n";
    while(n > 0) deleteMin();


    // --- 3. SORT BY PASSENGERS ---
    resetHeap();
    sortCriteria = 3;
    for(int i = 0; i < 10; i++) {
        Plane p = {names[i], minutes[i], fuel[i], passengers[i]};
        insert(p);
    }
    cout << "\n\n=== CRITERIA: PASSENGERS ===";
    display();
    cout << "\nPLANES LANDING ORDER:\n";
    while(n > 0) deleteMin();

    return 0;
}