// movies.cpp
//
// Implement every function declared in movies.h in this file. Each function's
// required behavior is described in Section 2.3 of the handout.
//
// You may add helper functions in this file (for example, a merge function for
// merge sort). Mark each one `static` and define it above the function that
// uses it. Do not add anything to movies.h.
//
// Allowed headers: <string>, <iostream>, <fstream>, <sstream>,
// <cstring>, <cstdlib>, and "movies.h".

#include <iostream>
#include <string>
#include "movies.h"

// Helper function to determine whether or not a movie is indentical to another entry. Using year, title and actor
static bool areMoviesEqual(const Movie& a, const Movie& b) {
  return (a.year == b.year && a.title == b.title && a.actor == b.actor);
}


void appendNode(MovieList& list, const Movie& m) {
    // TODO [X]
    Node* newNode = new Node{m, nullptr, nullptr};
    if (list.head == nullptr) {
      list.head = newNode;
      list.tail = newNode;
    } else {
      list.tail->next = newNode;
      newNode->prev = list.tail;
      list.tail = newNode;
    }
    list.size++;
}

bool comesBefore(const Movie& a, const Movie& b) {
    // TODO
    if (a.year != b.year) {
      return a.year < b.year;
    }
    if (a.title != b.title) {
      return a.title < b.title;
    }
    return a.actor < b.actor;
}

void sortList(MovieList& list) {
    // TODO
    if (!list.head || list.head == list.tail) return;


    Node* sortedH = nullptr;
    Node* sortedT = nullptr;


    Node* curr = list.head;
    while (curr != nullptr) {
      Node* nextNode = curr->next;


      curr->prev = nullptr;
      curr->next = nullptr;


      if (sortedH == nullptr) {
        sortedH = curr;
        sortedT = curr;
      } else if (comesBefore(curr->data, sortedH->data)) {
        curr->next = sortedH;
        sortedH->prev = curr;
        sortedH = curr;
      } else {
        Node* sortedNode = sortedH;
        while (sortedNode->next != nullptr && !comesBefore(curr->data, sortedNode->next->data)) {
          sortedNode = sortedNode->next;
        }

        curr->next = sortedNode->next;
        curr->prev = sortedNode;
        if (sortedNode->next != nullptr) {
          sortedNode->next->prev = curr;
        } else {
          sortedT = curr;
        }
        sortedNode->next = curr;
      }
      curr = nextNode;
    }

    list.head = sortedH;
    list.tail = sortedT;
}

void removeDuplicates(MovieList& list) {
    // TODO
    if (!list.head) return;


    Node* curr = list.head;
    while (curr != nullptr && curr->next != nullptr) {
      if (areMoviesEqual(curr->data, curr->next->data)) {
        Node * dupe = curr->next;
        curr->next = dupe->next;
        if (dupe->next != nullptr) {
          dupe->next->prev = curr;
        } else {
            list.tail = curr;
        }
        delete dupe;
        list.size--;
      } else {
          curr = curr->next;
      }
    }
}

void printList(const MovieList& list) {
    // TODO
    Node* curr = list.head;
    while (curr != nullptr) {
      std::cout << curr->data.year << " | " << curr->data.title << " | " << curr->data.actor << "\n";
      curr = curr->next;
    }
}

void printFiltered(const MovieList& list, int year, const std::string& actor,
                   const std::string& title) {
    // TODO
    Node* curr = list.head;
    int totalMatches = 0;
    while (curr != nullptr) {
      bool match = true;
      if ( year != 0 && curr->data.year != year) {
        match = false;
      }
      if (!actor.empty() && curr->data.actor != actor) {
        match = false;
      }
      if (!title.empty() && curr->data.title != title) {
        match = false;
      }
      if (match) {
        std::cout << curr->data.year << " | " << curr->data.title << " | " << curr->data.actor << "\n";
        totalMatches++;
      }
      curr = curr->next;
    }
    if (totalMatches == 0) {
      std::cout << "No results\n";
    }
}

void clearList(MovieList& list) {
    // TODO
    Node* curr = list.head;
    while (curr != nullptr) {
      Node* nextNode = curr->next;
      delete curr;
      curr = nextNode;
    }
    list.head = nullptr;
    list.tail = nullptr;
    list.size = 0;
}
