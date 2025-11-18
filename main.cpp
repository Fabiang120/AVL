#include <iostream>
#include<string>
#include <istream>
#include <sstream>
#include <vector>
using namespace std;
// Amanpreet Kapoor, University of Florida, COP3530 Fall 2023, balanced trees slides lecture //

// This is the tree node that sets up individual characteristics of the tree nodes //
class TreeNode{
private:
    // Sets up height, name,ufid, left pointer, right pointer of the treenodes //
    int height;
    int balancefactor;
    string name;
    string ufid;
    TreeNode* left;
    TreeNode* right;
public:
    //Sets up the getters and setters of each treenode and also creates a basic constructor//
    TreeNode(string name, string ufid): height(1), balancefactor(0), name(name),ufid(ufid),left(nullptr), right(nullptr) {}
    string getName() const {return name;}
    string getUfid() const {return ufid;}
    int getBalance() const {return balancefactor;}
    TreeNode* getLeft() const {return left;}
    TreeNode* getRight() const {return right;}
    int getHeight() const {return height;}
    void setName(const string& newName) {name= newName;}
    void setUfid(const string& newUfid) {ufid=newUfid;}
    void setLeft(TreeNode* newLeft) {left = newLeft;}
    void setBalance(int newBalance){balancefactor = newBalance;}
    void setRight(TreeNode* newRight) {right = newRight;}
    void setHeight(int newHeight){height = newHeight;}
};
// Creates the AVLTree class where more complex functions are created //
class AVLTree {
private:
    TreeNode* roottree;
    // Left rotation, it checks if root is false and its right node hence it returns it//
    // First saves a pointer to the root's right, then sets roots new right to that node's left//
    //Sets the original root left to the original root and then returns that pointer//

    void fixroot(TreeNode* root){
        int leftH= 0;
        int rightH= 0;
        leftH = (root->getLeft()!=nullptr) ? root->getLeft()-> getHeight(): 0;
        rightH = (root->getRight()!=nullptr)? root->getRight()->getHeight(): 0;
        root ->setHeight(1+max(leftH,rightH));
    }
    void factorroot(TreeNode* root){
        int leftH= 0;
        int rightH= 0;
        if(root->getLeft()!=nullptr){
            leftH = root->getLeft()-> getHeight();
        }else{
            leftH = 0;
        }
        if(root->getRight()!=nullptr){
            rightH = root->getRight()-> getHeight();
        }else{
            rightH = 0;
        }
        root->setBalance((leftH-rightH));
    }
    int fixleft(TreeNode* root){
        int LeftChildleftH =0;
        int LeftChildRightH=0;
        LeftChildleftH = (root->getLeft()!= nullptr &&root->getLeft()->getLeft()!=nullptr)? root->getLeft()->getLeft()->getHeight(): 0;
        LeftChildRightH = (root->getLeft()!=nullptr &&root->getLeft()->getRight() !=nullptr)? root->getLeft()->getRight()->getHeight(): 0 ;
        return LeftChildleftH-LeftChildRightH;
    }
    int fixright(TreeNode* root){
        int rightChildleftH = 0;
        int rightChildRightH = 0;
        rightChildleftH = (root->getRight()!= nullptr&& root->getRight()->getLeft()!= nullptr)? root->getRight()->getLeft()-> getHeight(): 0;
        rightChildRightH = (root->getRight()!= nullptr&& root->getRight()->getRight()!= nullptr)? root->getRight()->getRight()->getHeight(): 0 ;
        return rightChildleftH-rightChildRightH;
    }



    TreeNode* leftrotation(TreeNode* root){
        if(!root|| !root->getRight()){
            return root;
        }
        TreeNode* RootRight = root->getRight();
        root->setRight(RootRight->getLeft());
        RootRight->setLeft(root);
        rootchecker(root);
        balancechecker(root);
        return RootRight;
    }
    // Right rotation, it checks if root is false and its left node hence it returns it//
    // First saves a pointer to the root's left, then sets roots new left to that node's right//
    //Sets the original root right to the origianl root and then returns that pointer//
    TreeNode* rightrotation(TreeNode* root){
        if(!root|| !root->getLeft()){
            return root;
        }
        TreeNode* RootLeft = root->getLeft();
        root->setLeft(RootLeft->getRight());
        RootLeft->setRight(root);
        rootchecker(root);
        balancechecker(root);
        return RootLeft;
    }
    // sets the root's left and runs a left rotation with that roots left//
    // This also returns the right rotation of the root put into it//


    // I think this is what's broken//
    TreeNode* leftrightrotation(TreeNode* root){
        root->setLeft(leftrotation(root->getLeft()));
        return rightrotation(root);
    }
    // sets the root's right and runs a right rotation with that roots right//
    // This also returns the left rotation of the root put into it//
    TreeNode* rightleftrotation(TreeNode* root){
        root->setRight(rightrotation(root->getRight()));

        return leftrotation(root);
    }
    // This is the main insert function, it takes in a root, name, and ufid //
    TreeNode* InsertHelper(TreeNode* root,string name, string ufid){
        // if statement checking if the root is nullptr//
        // also sets the root left running a recursive call that changes the null ptr to a new tree node //
        // It checks if the current uf id is less and puts it into the left subtree //
        // If the current id is more then it puts it into the right subtree //
        if (root == nullptr){
            cout<< "successful" << endl;
            return new TreeNode(name,ufid);
        }else if (ufid < root->getUfid()) {
            fixroot(root);
            factorroot(root);
            root->setLeft(InsertHelper(root->getLeft(), name, ufid));
        }else{
            fixroot(root);
            factorroot(root);
            root->setRight(InsertHelper(root->getRight(), name, ufid));
        }
        fixroot(root);
        factorroot(root);
        if(root->getBalance()==-2){
            //check child to see height balance factor and perform rightleft rotation accordingly or left rotation //
            if(root->getRight()->getBalance()==1){
                root = rightleftrotation(root);
                // Perform Right Left rotation //
            }else if(root->getRight()->getBalance()==-1){
                root = leftrotation(root);
                // Perform Left Rotation //
            }else{
            }
        }else if (root->getBalance()==2) {
            // check if tree's left subtree is right heavy //
            // checks height of child does the according rotation such as left right rotation or right rotation //
            if(root->getLeft()->getBalance()==-1){
                // Perform Left Right Rotation //
                root = leftrightrotation(root);
            }else if(root->getLeft()->getBalance()==1){
                root = rightrotation(root);
                // Perform Right Rotation //
            }else{
            }
        }
        // returns the root//
        return root;
    }
    // Performs the in order transversal//
    // First checks the root if its null ptr and just returns if it is//
    // Starts from the left pointer of root and goes down checks if left and right pointer is null ptr//
    // Recursively runs the in order with the right node of root after the left node is done //
    void inorder(TreeNode* root, vector<string> &treeinorder){
        if(root == nullptr) {
            return;
        }

        inorder(root->getLeft(),treeinorder);
        // pushes back the root with the get name to the vector //
        treeinorder.push_back(root->getName());
        inorder(root->getRight(),treeinorder);
    }
    void inorderids(TreeNode* root, vector<string> &ids){
        if(root == nullptr) {
            return;
        }

        inorderids(root->getLeft(),ids);
        // pushes back the root with the get name to the vector //
        ids.push_back(root->getUfid());
        inorderids(root->getRight(),ids);
    }
    // Performs the pre-order transversal//
    // First checks the root if its null ptr and just returns if it is//
    // Starts from the root and gets that name //
    // Performs a recursive call with each root's left node //
    // Performs a recursive call with each root's right node //
    void preorder(TreeNode* root,vector<string> &treepreorder){
        if(root == nullptr){
            return;
        }
        // checks if left is null ptr or if right node is not a null ptr then prints a comma //
        // pushes back the root with the get name to the vector //
        treepreorder.push_back(root->getName());
        preorder(root->getLeft(),treepreorder);
        preorder(root->getRight(),treepreorder);
    }
    // Performs the post order transversal//
    // First checks the root if its null ptr and just returns if it is//'
    // Performs a recursive call with each root's left node //
    // Performs a recursive call with each root's right node //
    // gets the name of the root //
    void postorder(TreeNode* root,vector<string> &treepostorder){
        if(root == nullptr){
            return;
        }
        postorder(root->getLeft(),treepostorder);
        postorder(root->getRight(),treepostorder);
        // pushes back the root with the get name to the vector //
        treepostorder.push_back(root->getName());
        // checks if left is null ptr or if right node is not a null ptr then prints a comma //
    }
    // Just returns the height of the root //
    void levelcount(TreeNode* root){
        if(root == nullptr){
            cout<< 0 << endl;
        }else{
            cout<< (root->getHeight()) << endl;
        };
    }
    // checks if the root nullptr //
    void searchID(TreeNode* root,string ufid){
        if(root==nullptr){
            cout<< "unsuccessful" << endl;
            return;
        }
        // checks if root equals uf id you are searching for//
        if(root->getUfid()==ufid){
            cout<< root->getName() << endl;
            return;
            // checks if uf id you are searching for is in left subtree, if not check right subtree //
        }else if(ufid<root->getUfid()){
            searchID(root->getLeft(),ufid);
        }else {
            searchID(root->getRight(),ufid);
        }
    }
    // checks if the root nullptr //
    bool searchName(TreeNode*root,string name){
        if(root == nullptr){
            return false;
        }
        bool found;
        // checks if root equals name you are searching for//
        bool foundleft = searchName(root->getLeft(),name);
        if(foundleft){
            found = true;
        }
        if(root->getName()==name) {
            cout << root->getUfid() << endl;
            found = true;
        }
        // checks if name you are searching for is in left subtree, if not check right subtree //
        // uses a transversal //
        bool foundright = searchName(root->getRight(),name);
        if(foundright){
            found = true;
        }
        return found;
    }
    // takes in uf id, and root //

    // CLEAR THE VECTORS CAUSE THE SAME COMMANDS STORE THE INFORMATION TWICE//
    //
    TreeNode* RemoveID(TreeNode* root,string ufid, bool &removed){
        if(root==nullptr || removed){
            cout<< "unsuccessful" << endl;
            return nullptr;
        }
        if(ufid<root->getUfid()){
            root->setLeft(RemoveID(root->getLeft(),ufid,removed));
        }else if(ufid>root->getUfid()) {
            // checks if its bigger and goes to the right and if it is runs recursively with root's right//
            root->setRight(RemoveID(root->getRight(),ufid,removed));
        }else{
            if(root->getLeft() == nullptr){
                TreeNode* current = root->getRight();
                delete root;
                removed = true;
                cout<< "successful" << endl;
                return current;
                // checks if root's right is null ptr if it is then assign a pointer to root's left and delete root//
                // Return that node //
            }else if(root->getRight() == nullptr) {
                TreeNode *current = root->getLeft();
                delete root;
                removed = true;
                cout<< "successful" << endl;
                return current;
            }
            // sets roots right to the remove id function //
            // Sets root, name, and name to the in order //
            TreeNode* inorder = inordernon(root->getRight());
            root->setName(inorder->getName());
            root->setUfid(inorder->getUfid());
            root->setRight(RemoveID(root->getRight(),inorder->getUfid(),removed));
            removed = true;
            fixroot(root);
            factorroot(root);
            if(root->getBalance()==-2){
                //check child to see height balance factor and perform rightleft rotation accordingly or left rotation //
                if(root->getRight()->getBalance()==1){
                    root = rightleftrotation(root);
                    // Perform Right Left rotation //
                }else if(root->getRight()->getBalance()==-1){
                    root = leftrotation(root);
                    // Perform Left Rotation //
                }else{
                }
            }else if (root->getBalance()==2) {
                // check if tree's left subtree is right heavy //
                // checks height of child does the according rotation such as left right rotation or right rotation //
                if(root->getLeft()->getBalance()==-1){
                    // Perform Left Right Rotation //
                    root = leftrightrotation(root);
                }else if(root->getLeft()->getBalance()==1){
                    root = rightrotation(root);
                    // Perform Right Rotation //
                }else{
                }
            }
        }
        return root;
        // checks if root is ufid you want and if so then removes it//
        // checks if root's left is null ptr if it is then assign a pointer to root's right and delete root//
        // Return that node //
        // sets root to current's uf id //
        // Runs the recursive call with the root's right and current's uf id in the search to remove //
        // checks if its smaller and goes to the left and if it is runs recursively with root's left//
    }
    TreeNode* inordernon(TreeNode*root){
        if(root==nullptr){
            cout << "unsuccessful";
            return nullptr;
        }
        while(root->getLeft()!=nullptr){
            root = root->getLeft();
        }
        return root;
    };
    void rootchecker(TreeNode* root){
        if(root == nullptr) {
            return;
        }

        rootchecker(root->getLeft());
        fixroot(root);
        rootchecker(root->getRight());
    }
    void balancechecker(TreeNode* root){
        if(root == nullptr){
            return;
        }
        balancechecker(root->getLeft());
        factorroot(root);
        balancechecker(root->getRight());
    }
    // is a function that takes in a root pointer, nth int, and uf id //

    TreeNode* removeinorder(TreeNode*root, int&nth,vector<string> &ids){
        inorderids(root, ids);
        string ufid;
        if(nth<=static_cast<int>(ids.size())){
            ufid = ids[nth];
            bool removed = false;
            RemoveID(root,ufid,removed);
        }else{
            cout << "unsuccessful" << endl;
            return root;
        }

        return root;
    }

public:
    // insert helper so data is hidden and avltree constructor //
    TreeNode* insert(string name, string ufid){
        rootchecker(roottree);
        balancechecker(roottree);
        this ->roottree = InsertHelper(this->roottree,name,ufid);
        // go through recursively and do balance factor for each node inside insert helper //
        rootchecker(roottree);
        balancechecker(roottree);
        return this->roottree;
    }
    // sets up in order helper function //
    // it iterates through the inorder vector and prints out each node with a comma //
    void inorder(vector<string>& treeinorder){
        inorder(roottree,treeinorder);
        for(int i =0; i<static_cast<int>(treeinorder.size()); i++){
            cout<<treeinorder[i];
            if(i<static_cast<int>(treeinorder.size()-1)){
                cout << "," << " ";
            }
        }

        cout << "\n";
    }
    // sets up pre-order helper function //
    // sets up a pre-order vector and iterates through it printing each node //
    void preorder(vector<string>& treepreorder){
        preorder(roottree,treepreorder);
        for(int i =0; i<static_cast<int>(treepreorder.size()); i++){
            cout<<treepreorder[i];
            if(i<static_cast<int>(treepreorder.size()-1)){
                cout << "," << " ";
            }
        }
        cout << "\n";
    }
    // sets up post order helper function //
    // sets up a postorder vector and iterates through it printing each node //
    void postorder(vector<string>& treepostorder){
        postorder(roottree,treepostorder);
        for(int i =0; i<static_cast<int>(treepostorder.size()); i++){
            cout<<treepostorder[i];
            if(i<static_cast<int>(treepostorder.size()-1)){
                cout << "," << " ";
            }
        }
        cout << "\n";
    }
    // sets up search id helper function //
    void searchID(string ufid){
        searchID(roottree,ufid);
    }
    // sets up search name helper function //
    void helpersearch(string name){
        if (!searchName(roottree, name)){
            cout<< "unsuccessful" << endl;
        }
    }
    //sets up the level helper function //
    void levelcounthelp(){
        levelcount(roottree);
    }
// This is a function that checks if the ufid in the parameters is already in the tree//
// If it is in the tree then it returns false if not it returns true//
// It runs through it recursively checking each node //
    bool unique(TreeNode* root, const string&ufid){
        if(root==nullptr){
            return true;
        }
        if(root->getUfid() == ufid){
            return false;
        }
        bool leftpart = unique(root->getLeft(),ufid);
        bool rightpart = unique(root->getRight(),ufid);
        return leftpart && rightpart;
    };
    // unique helper function //
    bool unique(string ufid){
        return unique(this->roottree,ufid);
    }
    // Remove ID helper function//
    TreeNode* RemoveId(string ufid){
        bool removed;
        rootchecker(roottree);
        balancechecker(roottree);
        this->roottree = RemoveID(this->roottree,ufid,removed);
        rootchecker(roottree);
        balancechecker(roottree);
        return this->roottree;
    }
    // RemovelInorderN helper function //
    TreeNode* removelInorderN(int nth,vector<string>& ids){

        this->roottree = removeinorder(this->roottree,nth,ids);
        rootchecker(roottree);
        balancechecker(roottree);
        ids.clear();
        return this->roottree;
    }
    AVLTree():roottree(nullptr){}
};
// This is a function that checks if each value in the name string is a letter or a space //
bool valid(const string&name){
    for(char n:name){
        if(!isalpha(n) && n != ' '){
            return false;
        }
    }
    return true;
}
int main() {
    // Sets up a while loop that creates a string stream for inputs //
    // Commands is what is used for the program to distinguish the method used//
    AVLTree t;
    int runtime2;
    // sets up three vectors that are only in main with no data //
    vector<string> treeinorder;
    vector<string> treepreorder;
    vector<string> treepostorder;
    vector<string> ids;
    string runtime1;
    // takes in the first line which is the number of commands//
    // converts it to an integer//
    // uses that integer as a count reference for the while loop of commands //
    while(true){
        getline(cin,runtime1);

        try{
            runtime2 = stoi(runtime1);
            if(runtime2>0){
                break;
            }else{
            }
        }catch (exception &e){
        }
    }

    runtime2 = stoi(runtime1);
    int count = 0;
    while (count<runtime2) {
        count ++;
        // gets the first input which is the commands put in//
        string input2;
        getline(cin,input2);
        istringstream in(input2);
        string commands;
        in>> commands;
        // checks if command is insert//
        // Sets up a delimeter to the next quote taking in those inputs //
        if (commands == "insert") {
            string next;
            getline(in,next,'"');
            // sets up an ufid and name variable, ufid is taken in as an int and then converted//
            string name, ufid;
            string ufidint;
            getline(in,name,'"');
            in>>ufidint;
            // if ufid is not equal to 8 or if it is not unique print unsuccessful //
            if (ufidint.length() != 8 || !t.unique(ufidint)) {
                cout << "unsuccessful" << endl;
                continue;
            }
            // if the name is not valid meaning it is just spaces or letters then its unsuccessful//
            if(!valid(name)) {
                cout << "unsuccessful" << endl;
                continue;
            }
            // runs the insert method //
            t.insert(name, ufidint);
            continue;
        } else if (commands == "remove") {
            // checks if command is insert//
            // Sets up a delimeter to the next quote taking in those inputs //
            // sets up an ufid and name variable, ufid is taken in as an int and then converted//
            string ufid;
            int ufidint;
            string next;
            getline(in,next,' ');
            in>>ufidint;
            ufid = to_string(ufidint);
            // runs the removeid method //
            t.RemoveId(ufid);
            continue;
        } else if (commands == "removeInorder") {
            // creates the nth variable for this method //
            int nth;
            // takes in the input before the nth int//
            string next;
            getline(in,next,' ');
            // take in the nth input //
            // if the nth is less than 0 then its unsuccessful //
            if(!(in>>nth)){
                cout << "unsuccessful" << endl;
                continue;
            }
            if (nth < 0) {
                cout << "unsuccessful" << endl;
                continue;
            }
            // runs the removelInorderN method //
            t.removelInorderN(nth,ids);
            continue;
            // runs the inorder method //
        } else if (commands == "printInorder") {
            t.inorder(treeinorder);
            treeinorder.clear();
            continue;
            // runs the preorder method //
        } else if (commands == "printPreorder") {
            t.preorder(treepreorder);
            treepreorder.clear();
            continue;
            // runs the postorder method //
        } else if (commands == "printPostorder") {
            t.postorder(treepostorder);
            treepostorder.clear();
            continue;
            // runs the levelcount method //
        } else if (commands == "printLevelCount") {
            t.levelcounthelp();
            continue;
            // both search methods are combined into one command//
        } else if(commands == "search"){
            // gets all the blank spaces into an input not used called spaces//
            // gets the first input after spaces and makes sure it is a quote //
            // if it is a quote then it checks if the name is valid and runs the searchname method //
            string spaces;
            getline(in,spaces, ' ');
            char quote = in.get();
            if(quote == '"'){
                string name;
                getline(in,name,'"');
                if(!valid(name)){
                    cout << "unsuccessful" << endl;
                    continue;
                }
                // runs the search name method //
                t.helpersearch(name);
                continue;
                // if a quote is not found then it runs the searchID method //
                // also takes in an ufid as an integer and then converts it to a string //
                // checks if the ufid is 8 integers only and then runs the method //
            }else{
                string ufid;
                string completeid;
                string ufidint;
                // takes in the spaces before the ufid//
                in>>ufidint;
                string quotestring = "";
                quotestring += quote;
                quotestring += ufidint;
                // checks if the uf id is 8 long //
                if (quotestring.length() != 8) {
                    cout << "unsuccessful" << endl;
                    continue;
                }
                // runs the search id method//
                t.searchID(quotestring);
                continue;
            }
        } else {
            // ok//
            // if it is not a method print unsuccessful //
            cout << "unsuccessful" << endl;
            continue;
        }
    }
}

