// CSE 101 Programming Assignment: Six Degrees of Kevin Bacon
// Name: Ernest Jennison
// CruzID: 2140574
//
// Implement every function declared in queue.h: a queue stored in a circular
// buffer (Section 3). You may add your own helper functions, but mark them static.
#include "queue.h"

// ---------------------------------------------------------------------------
// The queue (Section 3)
// ---------------------------------------------------------------------------

void enqueue(Queue& q, int value) {
    int cap = q.data.size();

    if (q.count == cap) {
      std::vector<int> bigger(cap == 0 ? 8 : cap * 2);
      for (int i = 0; i < q.count; i++) {
        bigger[i] = q.data[(q.front + i) % cap];
      }
      q.data = bigger;
      q.front = 0;
    }
    q.data[(q.front + q.count) % q.data.size()] = value;
    q.count++;
}

int dequeue(Queue& q) {
    int value = q.data[q.front];
    q.front = (q.front + 1) % q.data.size();
    q.count--;
    return value;
}

bool isEmpty(const Queue& q) {
    return q.count == 0;
}

void clearQueue(Queue& q) {
    q.front = 0;
    q.count =0;
}

