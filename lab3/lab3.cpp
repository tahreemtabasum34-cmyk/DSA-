#include <iostream>
#include <queue>
#include <vector>
#include <cstdlib>
#include <algorithm>
using namespace std;

class CircularQueue {
    int arr[5];
    int front, rear, count;

public:
    CircularQueue() {
        front = 0;
        rear = -1;
        count = 0;
    }

    void enqueue(int x) {
        if (count == 5) {
            cout << "Queue is Full\n";
            return;
        }

        rear = (rear + 1) % 5;
        arr[rear] = x;
        count++;
        cout << x << " inserted\n";
    }

    void dequeue() {
        if (count == 0) {
            cout << "Queue is Empty\n";
            return;
        }

        cout << arr[front] << " removed\n";
        front = (front + 1) % 5;
        count--;
    }

    void display() {
        if (count == 0) {
            cout << "Queue is Empty\n";
            return;
        }

        for (int i = 0; i < count; i++) {
            cout << arr[(front + i) % 5] << " ";
        }
        cout << endl;
    }
};

struct Truck {
    int id;
    int arrival;
    int priority;
};

struct Compare {
    bool operator()(Truck a, Truck b) {
        if (a.priority == b.priority)
            return a.arrival > b.arrival;

        return a.priority > b.priority;
    }
};

double simulate(int bays, bool usePriority, vector<Truck> trucks) {
    queue<Truck> fifo;
    priority_queue<Truck, vector<Truck>, Compare> pq;

    vector<int> available(bays, 0);

    int next = 0;
    int completed = 0;
    int time = 0;
    int totalWait = 0;
    int serviceTime = 4;

    while (completed < trucks.size()) {

        while (next < trucks.size() &&
            trucks[next].arrival <= time) {

            if (usePriority)
                pq.push(trucks[next]);
            else
                fifo.push(trucks[next]);

            next++;
        }

        bool assigned = false;

        for (int i = 0; i < bays; i++) {

            if (available[i] <= time) {

                if (usePriority && !pq.empty()) {
                    Truck t = pq.top();
                    pq.pop();

                    totalWait += time - t.arrival;
                    available[i] = time + serviceTime;
                    completed++;

                    assigned = true;

                    cout << "Bay " << i + 1
                        << " unloads Truck " << t.id
                        << " at time " << time << endl;
                }

                else if (!usePriority && !fifo.empty()) {
                    Truck t = fifo.front();
                    fifo.pop();

                    totalWait += time - t.arrival;
                    available[i] = time + serviceTime;
                    completed++;

                    assigned = true;

                    cout << "Bay " << i + 1
                        << " unloads Truck " << t.id
                        << " at time " << time << endl;
                }
            }
        }

        if (completed == trucks.size())
            break;

        int nextTime = 100000;

        if (next < trucks.size())
            nextTime = min(nextTime, trucks[next].arrival);

        for (int i = 0; i < bays; i++) {
            if (available[i] > time)
                nextTime = min(nextTime, available[i]);
        }

        if (nextTime == 100000)
            break;

        time = nextTime;
    }

    return (double)totalWait / trucks.size();
}

int main() {

    cout << "CIRCULAR QUEUE\n";

    CircularQueue q;

    q.enqueue(10);
    q.enqueue(20);
    q.enqueue(30);
    q.display();

    q.dequeue();
    q.enqueue(40);
    q.display();

    cout << "\nTRUCK SIMULATION\n";

    vector<Truck> trucks;

    srand(7);

    int arrival = 0;

    for (int i = 1; i <= 10; i++) {
        arrival += rand() % 3;

        Truck t;
        t.id = i;
        t.arrival = arrival;
        t.priority = rand() % 2;

        trucks.push_back(t);
    }

    cout << "\nTruck Details:\n";

    for (int i = 0; i < trucks.size(); i++) {
        cout << "Truck " << trucks[i].id
            << " Arrival: " << trucks[i].arrival
            << " Priority: " << trucks[i].priority
            << endl;
    }

    for (int bays = 1; bays <= 3; bays++) {

        cout << "\nNumber of Bays: " << bays << endl;

        cout << "\nFIFO Scheduling:\n";

        double fifoWait = simulate(bays, false, trucks);

        cout << "Average Waiting Time: "
            << fifoWait << endl;

        cout << "\nPriority Scheduling:\n";

        double priorityWait = simulate(bays, true, trucks);

        cout << "Average Waiting Time: "
            << priorityWait << endl;
    }

    return 0;
}