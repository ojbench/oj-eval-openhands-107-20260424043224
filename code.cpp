
#include <iostream>
#include <cstdio>
using namespace std;

namespace LIST
{

    struct NODE {
        int data;
        NODE* next;
        NODE(int x) : data(x), next(nullptr) {}
    };

    NODE *head = nullptr;
    int len = 0;

    void init() {
        head = nullptr;
        len = 0;
    }
    
    NODE* move(int i) {
        if (head == nullptr || i < 0 || i >= len) {
            return nullptr;
        }
        NODE* current = head;
        for (int j = 0; j < i; j++) {
            current = current->next;
        }
        return current;
    }
    
    void insert(int i, int x) {
        NODE* new_node = new NODE(x);
        
        if (head == nullptr) {
            // First node in the list
            head = new_node;
            head->next = head; // Point to itself to make it circular
        } else if (i == 0) {
            // Insert at the beginning
            new_node->next = head;
            // Find the last node to update its next pointer
            NODE* last = head;
            while (last->next != head) {
                last = last->next;
            }
            last->next = new_node;
            head = new_node;
        } else {
            // Insert at position i (not at the beginning)
            NODE* prev = move(i - 1);
            if (prev != nullptr) {
                new_node->next = prev->next;
                prev->next = new_node;
            }
        }
        len++;
    }
    
    void remove(int i) {
        if (head == nullptr || i < 0 || i >= len) {
            return;
        }
        
        NODE* to_delete = nullptr;
        if (len == 1) {
            // Only one node in the list
            to_delete = head;
            head = nullptr;
        } else if (i == 0) {
            // Remove the first node
            to_delete = head;
            // Find the last node to update its next pointer
            NODE* last = head;
            while (last->next != head) {
                last = last->next;
            }
            head = head->next;
            last->next = head;
        } else {
            // Remove at position i (not the first node)
            NODE* prev = move(i - 1);
            if (prev != nullptr) {
                to_delete = prev->next;
                prev->next = prev->next->next;
            }
        }
        
        if (to_delete != nullptr) {
            delete to_delete;
        }
        len--;
    }
    
    void remove_insert(int i) {
        if (head == nullptr || i < 0 || i >= len || len == 1) {
            return;
        }
        
        NODE* to_move;
        if (i == 0) {
            // Remove from the beginning
            to_move = head;
            // Find the last node to update its next pointer
            NODE* last = head;
            while (last->next != head) {
                last = last->next;
            }
            head = head->next;
            last->next = head;
        } else {
            // Remove from position i (not the beginning)
            NODE* prev = move(i - 1);
            if (prev != nullptr) {
                to_move = prev->next;
                prev->next = prev->next->next;
            } else {
                return;
            }
        }
        
        // Insert at the end
        NODE* last = head;
        while (last->next != head) {
            last = last->next;
        }
        to_move->next = head;
        last->next = to_move;
    }
    
    void get_length() {
        printf("%d\n", len);
    }
    
    void query(int i) {
        if (i < 0 || i >= len) {
            printf("-1\n");
            return;
        }
        NODE* node = move(i);
        if (node != nullptr) {
            printf("%d\n", node->data);
        } else {
            printf("-1\n");
        }
    }
    
    void get_max() {
        if (head == nullptr) {
            printf("-1\n");
            return;
        }
        
        int max_val = head->data;
        NODE* current = head->next;
        while (current != head) {
            if (current->data > max_val) {
                max_val = current->data;
            }
            current = current->next;
        }
        printf("%d\n", max_val);
    }
    
    void clear() {
        if (head == nullptr) {
            return;
        }
        
        NODE* current = head->next;
        while (current != head) {
            NODE* temp = current;
            current = current->next;
            delete temp;
        }
        delete head;
        head = nullptr;
        len = 0;
    }

}
int n;
int main()
{
    cin >> n;
    int op, x, p;
    LIST::init();
    for (int _ = 0; _ < n; ++_)
    {
        cin >> op;
        switch(op) {
            case 0:
                LIST::get_length();
                break;
            case 1:
                cin >> p >> x;
                LIST::insert(p,x);
                break;
            case 2:
                cin >> p;
                LIST::query(p);
                break;
            case 3:
                cin >> p;
                LIST::remove(p);
                break;
            case 4:
                cin >> p;
                LIST::remove_insert(p);
                break;
            case 5:
                LIST::get_max();
                break;
        }
    }
    LIST::clear();
    return 0;
}
