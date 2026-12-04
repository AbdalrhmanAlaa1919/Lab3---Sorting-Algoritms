#include <iostream>
using namespace std;

class Node {
public:
    int data;
    Node* next;

    Node(int val) {
        data = val;
        next = NULL;
    }
};

class LinkedList {
private:
    Node* head;

    Node* getMiddle(Node* start, Node* end) {
        Node* slow = start;
        Node* fast = start;

        while (fast != end && fast->next != end) {
            slow = slow->next;
            fast = fast->next->next;
        }
        return slow;
    }

public:
    LinkedList() {
        head = NULL;
    }

    void add(int val) {
        Node* newNode = new Node(val);
        if (head == NULL) {
            head = newNode;
            return;
        }
        Node* temp = head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }

    void display() {
        Node* temp = head;
        while (temp != NULL) {
            cout << temp->data << " -> ";
            temp = temp->next;
        }
        cout << "NULL" << endl;
    }

    void bubbleSort() {
        if (head == NULL) return;

        bool swapped;
        Node* lastSorted = NULL;

        do {
            swapped = false;
            Node* current = head;

            while (current->next != lastSorted) {
                if (current->data > current->next->data) {
                    int temp = current->data;
                    current->data = current->next->data;
                    current->next->data = temp;
                    swapped = true;
                }
                current = current->next;
            }
            lastSorted = current;
        } while (swapped);
    }

    void selectionSort() {
        Node* i = head;

        while (i != NULL) {
            Node* minNode = i;
            Node* j = i->next;

            while (j != NULL) {
                if (j->data < minNode->data) {
                    minNode = j;
                }
                j = j->next;
            }

            int temp = i->data;
            i->data = minNode->data;
            minNode->data = temp;

            i = i->next;
        }
    }

    bool binarySearch(int target) {
        Node* start = head;
        Node* end = NULL;

        while (start != end) {
            Node* mid = getMiddle(start, end);

            if (mid->data == target) {
                return true;
            } else if (mid->data < target) {
                start = mid->next;
            } else {
                end = mid;
            }
        }
        return false;
    }

    ~LinkedList() {
        while (head != NULL) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }
};

int main() {

    LinkedList list1;
    list1.add(40);
    list1.add(10);
    list1.add(30);
    list1.add(50);
    list1.add(20);

    cout << "List 1 Before Bubble Sort: ";
    list1.display();
    list1.bubbleSort();
    cout << "List 1 After Bubble Sort:  ";
    list1.display();


    LinkedList list2;
    list2.add(25);
    list2.add(5);
    list2.add(15);
    list2.add(35);
    list2.add(10);

    cout << "\nList 2 Before Selection Sort: ";
    list2.display();
    list2.selectionSort();
    cout << "List 2 After Selection Sort:  ";
    list2.display();


    cout << "\nSearch 30 in List 1: " << (list1.binarySearch(30) ? "Found" : "Not Found") << endl;
    cout << "Search 99 in List 1: " << (list1.binarySearch(99) ? "Found" : "Not Found") << endl;

    return 0;
}
