#include <bits/stdc++.h>
using namespace std;
//Class Node
class Node{
    public:
        string name;
        Node* parent;
        vector<Node*> children;
        Node(string folderName, Node* p = NULL){
            name = folderName;
            parent = p;
        }
};
//Class Tree
class FolderTree{
    private:
        Node* root;
    public:
        FolderTree(){
            root = new Node("Root");
        }
        //Get Root
        Node* getRoot(){
            return root;
        }
        //Menambahkan Folder
        void addFolder(Node* parent, string folderName){
            Node* newFolder = new Node(folderName, parent);
            parent->children.push_back(newFolder);
            cout << "Folder '" << folderName << "' berhasil ditambahkan ke '" << parent->name << "'\n";
        }
        //Menampilkan Tree
        void printTree(Node* node, int level = 0){
            if(node == NULL)
                return;
            for(int i = 0; i < level; i++){
                cout << "| ";
            }
            if(level > 0)
                cout << "|-- ";
            cout << node->name << endl;
            for(Node* child : node->children){
                printTree(child, level + 1);
            }
        }
        //Preorder Traversal
        void preorder(Node* node){
            if(node == NULL)
                return;
            cout << node->name << endl;
            for(Node* child : node->children){
                preorder(child);
            }
        }
        //Postorder Traversal
        void postorder(Node* node){
            if(node == NULL)
                return;
            for(Node* child : node->children){
                postorder(child);
            }
            cout << node->name << endl;
        }
        //DFS Search
        Node* search(Node* node, string target){
            if(node == NULL)
                return NULL;
            if(node->name == target)
                return node;
            for(Node* child : node->children){
                Node* result = search(child, target);
                if(result != NULL)
                    return result;
            }
            return NULL;
        }
        //Menghitung Jumlah Folder
        int countFolder(Node* node){
            if(node == NULL)
                return 0;
            int total = 1;
            for(Node* child : node->children){
                total += countFolder(child);
            }
            return total;
        }
        //Menampilkan Path
        void showPath(Node* node){
            if(node == NULL)
                return;
            vector<string> path;
            Node* current = node;
            while(current != NULL){
                path.push_back(current->name);
                current = current->parent;
            }
            cout << "Path : ";
            for(int i = path.size() - 1; i >= 0; i--){
                cout << path[i];
                if(i != 0)
                    cout << "/";
            }
            cout << endl;
        }
        //Delete Subtree
        void deleteSubtree(Node* node){
            if(node == NULL)
                return;
            for(Node* child : node->children){
                deleteSubtree(child);
            }
            delete node;
        }
        //Hapus Folder
        void deleteFolder(string folderName){
            Node* target = search(root, folderName);
            if(target == NULL){
                cout << "Folder tidak ditemukan!\n";
                return;
            }
            if(target == root){
                cout << "Root tidak dapat dihapus!\n";
                return;
            }
            Node* parent = target->parent;
            for(auto it = parent->children.begin(); it != parent->children.end(); it++){
                if(*it == target){
                    parent->children.erase(it);
                    break;
                }
            }
            deleteSubtree(target);
            cout << "Folder berhasil dihapus!\n";
        }
};

int main(){
    FolderTree tree;
    Node* root = tree.getRoot();
    tree.addFolder(root, "Documents");
    tree.addFolder(root, "Pictures");
    tree.addFolder(root, "Music");
    Node* documents = tree.search(root, "Documents");
    tree.addFolder(documents, "Kuliah");
    tree.addFolder(documents, "Tugas");
    cout << "\n===== STRUKTUR FOLDER =====\n";
    tree.printTree(root);
    cout << "\n===== PREORDER TRAVERSAL =====\n";
    tree.preorder(root);
    cout << "\n===== POSTORDER TRAVERSAL =====\n";
    tree.postorder(root);
    cout << "\n===== SEARCH FOLDER =====\n";
    Node* result = tree.search(root, "Tugas");
    if(result != NULL){
        cout << "Folder ditemukan : " << result->name << endl;
        tree.showPath(result);
    } else {
        cout << "Folder tidak ditemukan\n";
    }
    cout << "\n===== JUMLAH FOLDER =====\n";
    cout << "Total Folder : " << tree.countFolder(root) << endl;
    cout << "\n===== HAPUS FOLDER =====\n";
    tree.deleteFolder("Pictures");
    cout << "\n===== STRUKTUR SETELAH DELETE =====\n";
    tree.printTree(root);
    return 0;
}
