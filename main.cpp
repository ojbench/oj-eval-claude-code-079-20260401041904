#include<iostream>
using namespace std;

struct Node {
    int value;
    Node* next;
    Node(int val) : value(val), next(nullptr) {}
};

struct LinkedList {
    Node* head;
    int length;

    LinkedList() : head(nullptr), length(0) {}

    void initialize() {
        int n;
        scanf("%d", &n);
        int *a = new int[n];
        for(int i = 0; i < n; i++) scanf("%d", &a[i]);

        // Build the linked list
        if (n > 0) {
            head = new Node(a[0]);
            Node* current = head;
            length = n;
            for (int i = 1; i < n; i++) {
                current->next = new Node(a[i]);
                current = current->next;
            }
        }

        delete[] a;
    }

    void insert(int i, int x) {
        // Insert x after the i-th node (1-indexed)
        if (i == 0) {
            // Insert at the beginning
            Node* newNode = new Node(x);
            newNode->next = head;
            head = newNode;
            length++;
            return;
        }

        Node* current = head;
        for (int j = 1; j < i; j++) {
            current = current->next;
        }
        Node* newNode = new Node(x);
        newNode->next = current->next;
        current->next = newNode;
        length++;
    }

    void erase(int i) {
        // Delete the i-th node (1-indexed)
        if (i == 1) {
            Node* temp = head;
            head = head->next;
            delete temp;
            length--;
            return;
        }

        Node* current = head;
        for (int j = 1; j < i - 1; j++) {
            current = current->next;
        }
        Node* temp = current->next;
        current->next = temp->next;
        delete temp;
        length--;
    }

    void swap() {
        // Swap odd and even positions (1,2), (3,4), (5,6), ...
        if (length < 2) return;

        Node* prev = nullptr;
        Node* first = head;
        Node* second = head->next;

        head = second; // The new head is the second node

        while (first != nullptr && second != nullptr) {
            Node* nextPair = second->next;

            // Swap first and second
            second->next = first;
            first->next = nextPair;

            if (prev != nullptr) {
                prev->next = second;
            }

            // Move to next pair
            prev = first;
            first = nextPair;
            if (first != nullptr) {
                second = first->next;
            } else {
                second = nullptr;
            }
        }
    }

    void moveback(int i, int x) {
        // Move the first i elements back by x positions
        // Example: a1 -> a2 -> a3 -> a4 -> a5, move first 2 back by 2
        // Result: a3 -> a4 -> a1 -> a2 -> a5

        if (i == 0 || x == 0) return;

        // Find the i-th node and (i+x)-th node
        Node* beforeFirst = nullptr;
        Node* firstSegmentHead = head;
        Node* firstSegmentTail = head;

        // Get to the i-th node (tail of first segment)
        for (int j = 1; j < i; j++) {
            firstSegmentTail = firstSegmentTail->next;
        }

        Node* secondSegmentHead = firstSegmentTail->next;

        // Find the (i+x)-th node
        Node* insertPoint = firstSegmentTail;
        for (int j = 0; j < x; j++) {
            insertPoint = insertPoint->next;
        }

        Node* afterInsert = insertPoint->next;

        // Rearrange pointers
        head = secondSegmentHead;
        insertPoint->next = firstSegmentHead;
        firstSegmentTail->next = afterInsert;
    }

    int query(int i) {
        // Return the value of the i-th node (1-indexed)
        Node* current = head;
        for (int j = 1; j < i; j++) {
            current = current->next;
        }
        return current->value;
    }

    void printAll() {
        Node* current = head;
        bool first = true;
        while (current != nullptr) {
            if (!first) printf(" ");
            printf("%d", current->value);
            first = false;
            current = current->next;
        }
        printf("\n");
    }

    void ClearMemory() {
        Node* current = head;
        while (current != nullptr) {
            Node* temp = current;
            current = current->next;
            delete temp;
        }
        head = nullptr;
        length = 0;
    }
};

int main() {
    LinkedList List;
    int m, op, i, x;
    List.initialize();
    scanf("%d", &m);
    while(m--) {
        scanf("%d", &op);
        if(op == 1) {
            scanf("%d%d", &i, &x);
            List.insert(i, x);
        }
        else if(op == 2) {
            scanf("%d", &i);
            List.erase(i);
        }
        else if(op == 3) {
            List.swap();
        }
        else if(op == 4) {
            scanf("%d%d",&i, &x);
            List.moveback(i, x);
        }
        else if(op == 5) {
            scanf("%d", &i);
            printf("%d\n", List.query(i));
        }
        else if(op == 6) {
            List.printAll();
        }
    }
    List.ClearMemory();
    return 0;
}
