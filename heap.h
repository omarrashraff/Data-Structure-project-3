#ifndef HEAP_H
#define HEAP_H

#include <iostream>
#include <string>
using namespace std;

const int NumberOfTask = 30;

class Heap {
public:
    struct task {
        string Description;
        int Duration;
        string Category;
    };

    task heap[NumberOfTask];
    int Size;

    Heap() : Size(0) {}

    void Swap(task& a, task& b) {
        task temp = a;
        a = b;
        b = temp;
    }

    void MIN_Heapify(int i, int sizee) {
        while (i < sizee) {
            int left = 2 * i + 1;
            int right = 2 * i + 2;
            int Min = i;

            if (left < sizee && heap[left].Duration < heap[Min].Duration) {
                Min = left;
            }
            if (right < sizee && heap[right].Duration < heap[Min].Duration) {
                Min = right;
            }
            if (Min != i) {
                Swap(heap[i], heap[Min]);
                i = Min;
            } else {
                break;
            }
        }
    }

    void Insert(string description, int duration, string category) {
        if (Size >= NumberOfTask) {
            cout << "Cannot insert more tasks, the heap is full." << endl;
            return;
        }

        if (duration < 0) {
            cout << "Invalid duration. It must be a positive number." << endl;
            return;
        }

        heap[Size].Description = description;
        heap[Size].Duration = duration;
        heap[Size].Category = category;

        int i = Size;
        while (i > 0 && heap[i].Duration < heap[(i - 1) / 2].Duration) {
            Swap(heap[i], heap[(i - 1) / 2]);
            i = (i - 1) / 2;
        }

        Size++;
    }

    void DisplayCompleteTasks() {
        if (Size == 0) {
            cout << "There are no completed tasks." << endl;
            return;
        }

        cout << "The completed tasks sorted by duration:" << endl;

        task temp[NumberOfTask];
        for (int i = 0; i < Size; i++) {
            temp[i] = heap[i];
        }

        int TempSize = Size;

        while (TempSize > 0) {
            task T = temp[0];
            cout << "(" << T.Description << ", " << T.Duration << ", " << T.Category << ")" << endl;
            temp[0] = temp[TempSize - 1];
            TempSize--;
            HeapifyTemp(temp, TempSize);
        }

        int educational = 0, health = 0, food = 0, others = 0;
        for (int i = 0; i < Size; i++) {
            string category = heap[i].Category;
            if (category == "Educational") educational++;
            else if (category == "Health") health++;
            else if (category == "food") food++;
            else if (category == "others") others++;
        }

        cout << "REPORT:"<<endl;
        cout << "Educational = " << educational << endl;
        cout << "Health      = " << health << endl;
        cout << "Food        = " << food << endl;
        cout << "Others      = " << others << endl;
    }

private:
    void HeapifyTemp(task temp[], int sizee) {
        int i = 0;
        while (i < sizee) {
            int left = 2 * i + 1;
            int right = 2 * i + 2;
            int Min = i;

            if (left < sizee && temp[left].Duration < temp[Min].Duration) {
                Min = left;
            }
            if (right < sizee && temp[right].Duration < temp[Min].Duration) {
                Min = right;
            }

            if (Min != i) {
                Swap(temp[i], temp[Min]);
                i = Min;
            } else {
                break;
            }
        }
    }
};

#endif
