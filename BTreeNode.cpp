#include <iostream>
#include <fstream>
#include <sstream>
using namespace std;
int globalSplitCounter = 0;
class BTreeNode {
public: 
    int *keys;   //the keys stored in a node.
    int t;      //minimum degree for calculating teh range of a tree 
    BTreeNode **children; //array of child pointers 
    int n;      //the number of the key in a node 

    bool leaf;  //is the current node  aleaf or not.

    BTreeNode (int _t, bool _leaf);
    ~BTreeNode(); //as we used allocation using new keyword.
    void insertNonFull(int k);
    void splitChild(int i, BTreeNode *y);
    void traverseNode() const; //a method we can simply call in the tree itself
    bool searchNode(int k) const; //for part 5
};

class BTree {
    public:
    BTreeNode *root;
    int t;
    int splitCounter;

    BTree(int _t);
    void traverseTree() const;
    void insertTree(int k);
    void levelOrder(); //still an issue 

    void processFile(string filename);
    void printLevelOrder(ostream &out);
    bool searchTree(int k); //for part 5

    void printVisualization();
    void clearTree();
};

BTreeNode::BTreeNode(int _t, bool _leaf) {
    t = _t;
    leaf = _leaf;
    n = 0;
    keys = new int[2 * t - 1];  // allocating the  array for max keys 
    children = new BTreeNode*[2 * t];  // allocating array for max children
    //missed part, we need to initialize potentia children!
     for (int j = 0; j < 2 * t; j++) {
        children[j] = nullptr; }
}
BTreeNode::~BTreeNode() {
    //missed deleting internal nodes!!
    if(!leaf){
        for (int i = 0; i <= n; i++) {
        if (children[i]) //to avoid unneceary deletion
            delete children[i];
    } 
    }
        delete[] keys;
        delete[] children;
    }
void BTreeNode::insertNonFull(int k) {
    int i = n - 1; //starting from the last key
    int order = 2 * t - 1;
    if (leaf) { //if we are in leaf node, check the order (acending) 
        while (i >= 0 && keys[i] > k) { //avoid invalid access, the order of the condition matters!
            keys[i + 1] = keys[i]; 
            i--;
        }
        keys[i + 1] = k; //now time for insertion
        n = n + 1; //don't foget to update # of keys!
        } 
    //if not a leaf node.
    else { 
        while (i >= 0 && keys[i] > k) { // same oreder issue but whyyy?
            i--;
        }
        i++; //move to the child index

        //handling the children poiters ba2a and splits.
        if (children[i]->n == order) {
            splitChild(i, children[i]);
            if (keys[i] < k) {
                i++;
            }
        }
        children[i]->insertNonFull(k); 
    }
}

void BTreeNode::splitChild(int i, BTreeNode* y) {
    //creating a new node z and it is storing the right half of the tree
    BTreeNode *z = new BTreeNode(y->t, y->leaf); 
    int midIndex = t - 1;
    z->n = midIndex;
    //the actual copy of thr right half
    for (int j= 0; j < t - 1; j++) {
        z->keys[j] = y->keys[j + t];
    }
    //now copying the children of that now if we are not in a leaf node.
    if (!y->leaf) {
        for (int j = 0; j < t; j++) {
            z->children[j] = y->children[j + t];
        }
    }
    //now updating the number of key as spliting happened 
    y->n = midIndex;
    //z become a child of a parent node, so make it a sibling of y
    for (int j = n; j >= i + 1; j--) {
        children[j + 1] = children[j];
    }
    children[i + 1] = z;
    //finally up the key we splitted, itterate and then assign
    for (int j = n - 1; j >= i; j--) {
        keys[j + 1] = keys[j];
    }
    int midKey = y->keys[t - 1]; // we need to store it first, not direct acces
    keys[i] = midKey;  
    //update # of keys of the parent
    n++;
    globalSplitCounter++;
}

void BTreeNode::traverseNode() const {
    int i; //as we also need it outside the loop.
    for (i = 0; i < n; i++) {
        if (!leaf) {
            children[i]->traverseNode();
        }
        cout << keys[i] << " ";
    }
    if (!leaf) {
        children[i]->traverseNode();
    }
}
bool BTreeNode::searchNode(int k) const {
    int i = 0;
    while (i < n && k > keys[i])
        i++;
    if (i < n && keys[i] == k)
        return true;
    if (leaf)
        return false;
    return children[i]->searchNode(k);
}
//BTree class methods
BTree::BTree(int _t) {
        t = _t;
        splitCounter = 0;
        root = new BTreeNode(t, true);
    }
void BTree::traverseTree() const {
     if (root == nullptr) {
            cout << "Tree is empty" << endl;
            return;
        }
        cout << "In-order traversal: ";
        root->traverseNode();
        cout << endl;
    }

void BTree::levelOrder() {
        if (root == nullptr) {
            cout << "Tree is empty" << endl;
            return;
        }

        BTreeNode* queue[1000];
        int levelSize[1000];
        int front = 0;
        int back = 0;
        int level = 0;

        queue[back++] = root;
        levelSize[0] = 1;

        while (front < back) {
            int nodesAtThisLevel = levelSize[level];
            cout << "Level " << level << ": ";

            int childCount = 0;

            for (int i = 0; i < nodesAtThisLevel; i++) {
                BTreeNode* curr = queue[front++];

                cout << "[";
                for (int j = 0; j < curr->n; j++) {
                    cout << curr->keys[j];
                    if (j < curr->n - 1) cout << " ";
                }
                cout << "] ";

                if (!curr->leaf) {
                    for (int j = 0; j <= curr->n; j++) {
                        queue[back++] = curr->children[j];
                        childCount++;
                    }
                }
            }

            cout << endl;
            level++;
            levelSize[level] = childCount;

            if (childCount == 0) break;
        }
    }

    void BTree::insertTree(int k) {
        int degree = 2 * t - 1;
    if (root->n == degree) {
        BTreeNode *s = new BTreeNode(t, false);
        s->children[0] = root;
        s->splitChild(0, root);

        int i = 0;
        if (s->keys[0] < k)
            i++;

        s->children[i]->insertNonFull(k);
        root = s;
    } 
    else 
        root->insertNonFull(k);

    splitCounter = globalSplitCounter;
}

void BTree::printLevelOrder(ostream &out) {
    if (root == nullptr) {
        out << "Tree is empty\n";
        return;
    }
    BTreeNode* queue[1000];
    int levelSize[1000];
    int front = 0, back = 0, level = 0;

    queue[back++] = root;
    levelSize[0] = 1;

    while (front < back) {
        int nodesAtThisLevel = levelSize[level];
        out << "Level " << level << ": ";
        int childCount = 0;

        for (int i = 0; i < nodesAtThisLevel; i++) {
            BTreeNode* curr = queue[front++];
            out << "[";
            for (int j = 0; j < curr->n; j++) {
                out << curr->keys[j];
                if (j < curr->n - 1) out << " ";
            }
            out << "] ";

            if (!curr->leaf) {
                for (int j = 0; j <= curr->n; j++) {
                    queue[back++] = curr->children[j];
                    childCount++;
                }
            }
        }
        out << "\n";
        level++;
        levelSize[level] = childCount;
        if (childCount == 0) break;
    }
}
bool BTree::searchTree(int k) {
    if (root == nullptr)
        return false;
    return root->searchNode(k);
}

void BTree::printVisualization() { // to be called after each operation so adds cetter visualization
    cout << "\nTREE VISUALIZATION\n";
    levelOrder();
    cout << endl<<endl;
}

void BTree::clearTree() { 
    delete root;
    root = new BTreeNode(t, true);
    globalSplitCounter = 0;
    splitCounter = 0;
}
//==================================================================
    //file handling 
    void BTree::processFile(string filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Error opening file!" << endl;
        return;
    }

    ofstream log("log.txt");
    if (!log.is_open()) {
        cout << "Error opening log.txt" << endl;
        return;
    }

    string line;
    // starting reaing from file 
    while (getline(file, line)) {
        stringstream ss(line);
        char command;
        int value;
        //ignoring empty lines or invalid forms
        if (!(ss >> command >> value)) 
            continue;
        
        string commandLabel;//for clarity in the output file
        switch (command) {
            case 'I':
                commandLabel = "Insert " + to_string(value);
                insertTree(value);
                break;

            case 'D':{
                commandLabel = "Delete " + to_string(value);
                cout << commandLabel << ": (delete is optional)\n";
                log  << commandLabel << ": (delete is optional)\n";
                continue;
            }
            case 'S': {
                bool found = searchTree(value);
                commandLabel = "Search " + to_string(value);
                string result = (found ? "FOUND" : "NOT FOUND");
                cout << commandLabel << ": " << result << "\n";
                log  << commandLabel << ": " << result << "\n";
                continue;
            }

            default:
                cout << "Invalid command: " << command << "\n";
                continue;
        }
        //printing the level order after each command 
        cout << commandLabel << ":\n";
        printVisualization();       // print to screen
        cout << "Splits so far: " << splitCounter << "\n\n";

        // --- Part 5: log the same state to log.txt ---
        log << commandLabel << ":\n";
        printLevelOrder(log);        // write same output to file
        log << "Splits so far: " << splitCounter << "\n\n";

    }

    file.close();
}
//==================================================================
int main() {
    BTree tree(2);  // t=2 means 2-3-4 tree (max 3 keys per node)
    tree.processFile("input.txt");

    //now simple insertion and testing fro part 8
    BTree tree2(2);

    // Normal order
    tree2.insertTree(10);
    tree2.insertTree(20);
    tree2.insertTree(5);
    tree2.insertTree(6);
    tree2.insertTree(12);

    cout << "Normal Insertion:\n";
    tree2.printVisualization();

    tree2.clearTree();

    //reverse oreder insertion (there is no instruction for doing it in another optimized way f 3ady)
    //just fo the sake of answering the questions, only function clear added to the tree.
    tree2.insertTree(12);
    tree2.insertTree(6);
    tree2.insertTree(5);
    tree2.insertTree(20);
    tree2.insertTree(10);

    cout << "Reverse Insertion:\n";
    tree2.printVisualization();

    return 0;
}

