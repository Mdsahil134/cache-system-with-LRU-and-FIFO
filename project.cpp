#include <iostream>
#include <unordered_map>
#include <queue>
using namespace std;

struct Node {
    int key;
    int value;
    Node* prev = nullptr;
    Node* next = nullptr;
};

class Cache {
private:
    int capacity;
    string policy;  
    unordered_map<int, Node*> cacheMap;  
    Node* head;
    Node* tail;
    queue<int> fifoQueue;  
    int hits = 0, misses = 0, evictions = 0;

    void removeNode(Node* node) {
        Node* prevNode = node->prev;
        Node* nextNode = node->next;
        if (prevNode) prevNode->next = nextNode;
        if (nextNode) nextNode->prev = prevNode;
    }

    void insertAtHead(Node* node) {
        node->next = head->next;
        node->prev = head;
        head->next->prev = node;
        head->next = node;
    }

public:
    Cache(int cap, string pol) {
        capacity = cap;
        policy = pol;
        head = new Node();
        tail = new Node();
        head->next = tail;
        tail->prev = head;
    }

    int get(int key) {
        if (cacheMap.find(key) == cacheMap.end()) {
            misses++;
            cout << "Cache MISS for key " << key << endl;
            return -1;
        }
        hits++;
        cout << "Cache HIT for key " << key << endl;

        Node* node = cacheMap[key];
        if (policy == "LRU") {
            removeNode(node);
            insertAtHead(node);
        }
        return node->value;
    }

    void put(int key, int value) {
        if (cacheMap.find(key) != cacheMap.end()) {
            Node* node = cacheMap[key];
            node->value = value;
            if (policy == "LRU") {
                removeNode(node);
                insertAtHead(node);
            }
            cout << "Updated key " << key << " with value " << value << endl;
            return;
        }

        if (cacheMap.size() == capacity) {
            evictions++;
            if (policy == "LRU") {
                Node* lru = tail->prev;
                cout << "Evicting (LRU) key=" << lru->key << " value=" << lru->value << endl;
                cacheMap.erase(lru->key);
                removeNode(lru);
                delete lru;
            } else if (policy == "FIFO") {
                int oldKey = fifoQueue.front();
                fifoQueue.pop();
                cout << "Evicting (FIFO) key=" << oldKey << " value=" << cacheMap[oldKey]->value << endl;
                delete cacheMap[oldKey];
                cacheMap.erase(oldKey);
            }
        }

        Node* newNode = new Node();
        newNode->key = key;
        newNode->value = value;
        cacheMap[key] = newNode;

        if (policy == "LRU") insertAtHead(newNode);
        else if (policy == "FIFO") fifoQueue.push(key);

        cout << "Inserted key=" << key << " value=" << value << endl;
    }

    void printCache() {
        cout << "Cache content: ";
        if (policy == "LRU") {
            Node* temp = head->next;
            while (temp != tail) {
                cout << "[" << temp->key << ":" << temp->value << "] ";
                temp = temp->next;
            }
        } else if (policy == "FIFO") {
            queue<int> copyQ = fifoQueue;
            while (!copyQ.empty()) {
                int k = copyQ.front();
                copyQ.pop();
                cout << "[" << k << ":" << cacheMap[k]->value << "] ";
            }
        }
        cout << endl;
    }

    void printStats() {
        cout << "\n";
        cout << "Policy: " << policy << endl;
        cout << "Hits: " << hits << endl;
        cout << "Misses: " << misses << endl;
        cout << "Evictions: " << evictions << endl;
        cout << "\n";
    }
};

int main() {
    int capacity;
    string policy;
    cout << "Enter cache capacity: ";
    cin >> capacity;
    cout << "Choose policy (LRU/FIFO): ";
    cin >> policy;

    Cache cache(capacity, policy);

    int choice;
    do {
        cout << "\n1. Put (Insert/Update)\n2. Get (Search)\n3. Show Cache\n4. Show Stats\n5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            int key, value;
            cin >> key >> value;
            cache.put(key, value);
        } else if (choice == 2) {
            int key;
            cin >> key;
            int result = cache.get(key);
            if (result != -1) cout << "Value = " << result << endl;
        } else if (choice == 3) {
            cache.printCache();
        } else if (choice == 4) {
            cache.printStats();
        }
    } while (choice != 5);

    return 0;
}
