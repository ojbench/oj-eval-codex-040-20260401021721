#include <iostream>
#include <memory>
#include <optional>
#include <string>
#include <cctype>
#include <algorithm>
using namespace std;

template <typename T>
class DoublyLinkedList {
private:
    struct Node {
        T value;
        shared_ptr<Node> next;
        weak_ptr<Node> prev;
        Node(const T& val) : value(val), next(nullptr) {}
    };

    shared_ptr<Node> head;
    weak_ptr<Node> tail; // points to last node if any
    size_t length;

public:
    class iterator {
    private:
        shared_ptr<Node> current;
    public:
        explicit iterator(shared_ptr<Node> node) : current(std::move(node)) {}
        T& operator*() { return current->value; }
        iterator operator++(int) {
            iterator tmp = *this;
            if (current) current = current->next;
            return tmp;
        }
        bool operator==(const iterator& other) const { return current == other.current; }
        bool operator!=(const iterator& other) const { return !(*this == other); }
    };

    DoublyLinkedList() : head(nullptr), length(0) {}

    bool empty() const { return length == 0; }
    size_t size() const { return length; }

    void push_front(const T& value) {
        auto node = make_shared<Node>(value);
        node->next = head;
        if (head) {
            head->prev = node;
        } else {
            // list was empty, tail becomes node
            tail = node;
        }
        head = node;
        ++length;
    }

    void push_back(const T& value) {
        auto node = make_shared<Node>(value);
        auto t = tail.lock();
        if (!t) {
            // empty
            head = node;
            tail = node;
        } else {
            t->next = node;
            node->prev = t;
            tail = node;
        }
        ++length;
    }

    optional<T> pop_front() {
        if (!head) return nullopt;
        auto old = head;
        T val = std::move(old->value);
        head = old->next;
        if (head) {
            head->prev.reset();
        } else {
            // list becomes empty
            tail.reset();
        }
        --length;
        return val;
    }

    optional<T> pop_back() {
        if (empty()) return nullopt;
        auto t = tail.lock();
        T val = std::move(t->value);
        auto prev = t->prev.lock();
        if (prev) {
            prev->next.reset();
            tail = prev;
        } else {
            // removing the last node
            head.reset();
            tail.reset();
        }
        --length;
        return val;
    }

    iterator begin() { return iterator(head); }
    iterator end() { return iterator(nullptr); }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Simple interpreter for operations.
    // Commands (case-insensitive, multiple aliases):
    //  - PF x | PUSH_FRONT x | push_front x | 1 x
    //  - PB x | PUSH_BACK x  | push_back x  | 2 x
    //  - OF   | POP_FRONT    | pop_front    | 3
    //  - OB   | POP_BACK     | pop_back     | 4
    //  - SZ   | SIZE         | size         | 5
    //  - IT   | ITER         | iterate      | 6
    //  - Q    | QUIT         | quit

    DoublyLinkedList<long long> lst;
    string cmd;
    while (cin >> cmd) {
        // numeric commands
        bool numeric = all_of(cmd.begin(), cmd.end(), [](unsigned char ch){ return isdigit(ch); });
        if (numeric) {
            int op = stoi(cmd);
            if (op == 1) { long long x; cin >> x; lst.push_front(x); continue; }
            if (op == 2) { long long x; cin >> x; lst.push_back(x); continue; }
            if (op == 3) { auto r = lst.pop_front(); if (r) cout << *r << "\n"; else cout << "EMPTY\n"; continue; }
            if (op == 4) { auto r = lst.pop_back();  if (r) cout << *r << "\n"; else cout << "EMPTY\n"; continue; }
            if (op == 5) { cout << lst.size() << "\n"; continue; }
            if (op == 6) {
                bool first = true; bool any = false;
                for (auto it = lst.begin(); it != lst.end(); it++) { if (!first) cout << ' '; first = false; any = true; cout << *it; }
                if (!any) cout << "EMPTY"; cout << "\n"; continue; }
        }

        string lcmd = cmd; 
        transform(lcmd.begin(), lcmd.end(), lcmd.begin(), [](unsigned char c){ return tolower(c); });
        if (lcmd == "pf" || lcmd == "push_front") {
            long long x; cin >> x; lst.push_front(x);
        } else if (lcmd == "pb" || lcmd == "push_back") {
            long long x; cin >> x; lst.push_back(x);
        } else if (lcmd == "of" || lcmd == "pop_front") {
            auto r = lst.pop_front();
            if (r) cout << *r << "\n"; else cout << "EMPTY\n";
        } else if (lcmd == "ob" || lcmd == "pop_back") {
            auto r = lst.pop_back();
            if (r) cout << *r << "\n"; else cout << "EMPTY\n";
        } else if (lcmd == "sz" || lcmd == "size") {
            cout << lst.size() << "\n";
        } else if (lcmd == "it" || lcmd == "iter" || lcmd == "iterate") {
            bool first = true; bool any = false;
            for (auto it = lst.begin(); it != lst.end(); it++) {
                if (!first) cout << ' ';
                first = false; any = true; cout << *it;
            }
            if (!any) cout << "EMPTY";
            cout << "\n";
        } else if (lcmd == "q" || lcmd == "quit") {
            break;
        }
    }
    return 0;
}
