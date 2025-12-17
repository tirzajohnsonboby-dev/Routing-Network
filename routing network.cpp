#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>
#include <list>
#include <string>
#include <climits>
#include <algorithm>

using namespace std;

// ====================== GRAPH CLASS ======================
class Graph {
    unordered_map<string, vector<pair<string, int>>> adj;

public:
    void addEdge(const string& u, const string& v, int w) {
        adj[u].push_back({v, w});
        adj[v].push_back({u, w}); // undirected
    }

    void BFS(const string& start) {
        unordered_map<string, bool> visited;
        queue<string> q;

        visited[start] = true;
        q.push(start);

        cout << "\nBFS Traversal: ";
        while (!q.empty()) {
            string u = q.front(); q.pop();
            cout << u << " ";

            for (auto v : adj[u]) {
                if (!visited[v.first]) {
                    visited[v.first] = true;
                    q.push(v.first);
                }
            }
        }
        cout << endl;
    }

    void DFSUtil(const string& node, unordered_map<string,bool>& visited) {
        visited[node] = true;
        cout << node << " ";

        for (auto v : adj[node]) {
            if (!visited[v.first])
                DFSUtil(v.first, visited);
        }
    }

    void DFS(const string& start) {
        unordered_map<string,bool> visited;
        cout << "DFS Traversal: ";
        DFSUtil(start, visited);
        cout << endl;
    }

    void Dijkstra(const string& src) {
        unordered_map<string,int> dist;
        for (auto it : adj)
            dist[it.first] = INT_MAX;

        dist[src] = 0;

        priority_queue<pair<int,string>,
            vector<pair<int,string>>,
            greater<pair<int,string>>> pq;

        pq.push({0, src});

        while (!pq.empty()) {
            auto [d, u] = pq.top(); pq.pop();

            for (auto [v, w] : adj[u]) {
                if (dist[v] > d + w) {
                    dist[v] = d + w;
                    pq.push({dist[v], v});
                }
            }
        }

        cout << "\nShortest Paths from " << src << ":\n";
        for (auto it : dist)
            cout << it.first << " : " << it.second << " km\n";
    }
};

// ====================== AVL TREE ======================
struct AVLNode {
    string city;
    int height;
    AVLNode *left, *right;

    AVLNode(string c) : city(c), height(1), left(nullptr), right(nullptr) {}
};

int height(AVLNode* n) { return n ? n->height : 0; }
int balance(AVLNode* n) { return n ? height(n->left) - height(n->right) : 0; }

AVLNode* rightRotate(AVLNode* y) {
    AVLNode* x = y->left;
    AVLNode* T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = max(height(y->left), height(y->right)) + 1;
    x->height = max(height(x->left), height(x->right)) + 1;

    return x;
}

AVLNode* leftRotate(AVLNode* x) {
    AVLNode* y = x->right;
    AVLNode* T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = max(height(x->left), height(x->right)) + 1;
    y->height = max(height(y->left), height(y->right)) + 1;

    return y;
}

AVLNode* insertAVL(AVLNode* node, string key) {
    if (!node) return new AVLNode(key);

    if (key < node->city)
        node->left = insertAVL(node->left, key);
    else if (key > node->city)
        node->right = insertAVL(node->right, key);
    else
        return node;

    node->height = 1 + max(height(node->left), height(node->right));
    int b = balance(node);

    if (b > 1 && key < node->left->city)
        return rightRotate(node);
    if (b < -1 && key > node->right->city)
        return leftRotate(node);
    if (b > 1 && key > node->left->city) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }
    if (b < -1 && key < node->right->city) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}

void inorder(AVLNode* root) {
    if (!root) return;
    inorder(root->left);
    cout << root->city << " ";
    inorder(root->right);
}

// ====================== HASH TABLE ======================
class HashTable {
    int BUCKET;
    list<pair<string,string>>* table;

public:
    HashTable(int b) : BUCKET(b) {
        table = new list<pair<string,string>>[BUCKET];
    }

    int hashFunc(string key) {
        return key.length() % BUCKET;
    }

    void insert(string key, string value) {
        table[hashFunc(key)].push_back({key,value});
    }

    string search(string key) {
        for (auto p : table[hashFunc(key)])
            if (p.first == key) return p.second;
        return "Not Found";
    }
};

// ====================== QUEUE ======================
class SimpleQueue {
    int front, rear, size;
    vector<string> q;

public:
    SimpleQueue(int s) : size(s), front(0), rear(-1) {
        q.resize(size);
    }

    void enqueue(string x) {
        if (rear == size - 1) return;
        q[++rear] = x;
        cout << "Enqueued: " << x << endl;
    }

    void dequeue() {
        if (front > rear) return;
        cout << "Dequeued: " << q[front++] << endl;
    }

    void display() {
        cout << "Queue: ";
        for (int i = front; i <= rear; i++)
            cout << q[i] << " ";
        cout << endl;
    }
};

// ====================== MAIN ======================
int main() {

    Graph g;

    // ---- Pakistan Route Network ----
    g.addEdge("ISB","LHR",375);
    g.addEdge("ISB","PEW",155);
    g.addEdge("LHR","GUJ",128);
    g.addEdge("GUJ","SKT",40);
    g.addEdge("LHR","FSD",210);
    g.addEdge("FSD","MUX",310);
    g.addEdge("MUX","HYD",710);
    g.addEdge("HYD","KHI",160);
    g.addEdge("KHI","QTA",685);
    g.addEdge("QTA","MUX",780);

    g.BFS("ISB");
    g.DFS("ISB");
    g.Dijkstra("ISB");

    // ---- AVL Tree ----
    AVLNode* root = nullptr;
    root = insertAVL(root,"ISB");
    root = insertAVL(root,"LHR");
    root = insertAVL(root,"KHI");
    root = insertAVL(root,"PEW");
    root = insertAVL(root,"MUX");

    cout << "\nAVL Tree (Sorted Cities): ";
    inorder(root);
    cout << endl;

    // ---- Hash Table ----
    HashTable ht(10);
    ht.insert("ISB","Islamabad");
    ht.insert("LHR","Lahore");
    ht.insert("KHI","Karachi");
    ht.insert("QTA","Quetta");

    cout << "Search LHR: " << ht.search("LHR") << endl;

    // ---- Queue ----
    SimpleQueue rq(5);
    rq.enqueue("ISB → LHR");
    rq.enqueue("LHR → KHI");
    rq.enqueue("KHI → QTA");
    rq.display();
    rq.dequeue();
    rq.display();

    return 0;
}