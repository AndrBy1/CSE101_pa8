/***
* Andrew Byi
* abyi 
* 2024 Winter CSE101 PA8
* Dictionary.cpp
* defines functions for Dictionary operations
***/ 

#include "Dictionary.h"

Dictionary::Node::Node(keyType k, valType v)
{
    key = k;
    val = v;
    parent = nullptr;
    left = nullptr;
    right = nullptr;
    color = 0;
}

Dictionary::Dictionary()
{
    nil = new Node("nil", -411);
    nil->parent = nullptr;
    nil->left = nullptr;
    nil->right = nullptr;
    root = nil;
    current = nil;
    num_pairs = 0;
    //cout << "nil &: " << nil;
}

Dictionary::Dictionary(const Dictionary& D)
{
    
    nil = new Node("nil", -411);
    nil->parent = nullptr;
    nil->left = nullptr;
    nil->right = nullptr;
    root = nil;
    current = nil;
    num_pairs = 0;
    //std::cout << "root val: " << D.root->val << ", key: " << D.root->key << std::endl;
    //std::cout << "D nil &: " << D.nil << std::endl;
    preOrderCopy(D.root, D.nil);
}

Dictionary::~Dictionary()
{
    clear();
    delete nil;
}

// inOrderString()
// Appends a string representation of the tree rooted at R to string s. The
// string appended consists of: "key : value \n" for each key-value pair in
// tree R, arranged in order by keys.
void Dictionary::inOrderString(std::string& s, Node* R) const
{
    if(R != nil)
    {
        
        inOrderString(s, R->left);
        //std::cout << "node val: " << R->val << ", node key: " << R->key << std::endl;
        s += (R->key + " : " + std::to_string(R->val) + "\n");
        inOrderString(s, R->right);
    }
}
// preOrderString()
// Appends a string representation of the tree rooted at R to s. The appended
// string will consist of keys only, with the order determined by a pre-order
// tree walk. The keys stored in black Nodes will be appended as "key\n", and
// the keys stored in red Nodes will be appended as "key (RED)\n". The output 
// of this function is demonstrated in /Examples/pa8/DictionaryClient-out. 
void Dictionary::preOrderString(std::string& s, Node* R) const
{
    if(R != nil)
    {
        if(R->color == 1)
        {
            s += (R->key);
            s += " (RED)\n";
        }
        else
        {
            s += (R->key + "\n");
        }
        preOrderString(s, R->left);
        preOrderString(s, R->right);
    }
}

// BST_insert()
// Inserts a copy of the Node *M into this Dictionary. Used by preOrderCopy().
void Dictionary::BST_insert(Node* M)
{
    //std::cout << "M key: " << M->key << ", M val: " << M->val << std::endl;
    //std::cout << "nil &: " << nil << std::endl;
    //std::cout << "L &: " << L << std::endl;
    num_pairs++;
    Node* Z = new Node(M->key, M->val);
    Z->left = nil;
    Z->right = nil;
    Node* Y = nil;
    Node* X = root;
    while(X != nil)
    {
        Y = X;
        if(Z->key < X->key)
        {
            X = X->left;
        }
        else
        {
            X = X->right;
        }
    }
    Z->parent = Y;
    if(Y == nil)
    {
        root = Z;
    }
    else if(Z->key < Y->key)
    {
        Y->left = Z;
    }
    else
    {
        Y->right = Z;
    }
}

// preOrderCopy()
// Recursively inserts a deep copy of the subtree rooted at R into this 
// Dictionary. Recursion terminates at N.
void Dictionary::preOrderCopy(Node* R, Node* N)
{
    if(R != N)
    {
        //std::cout << "R key: " << R->key << ", R val: " << R->val << std::endl;
        //std::cout << "R nil &: " << nil << std::endl;
        //std::cout << "R root &: " << root << std::endl;
        BST_insert(R);
        preOrderCopy(R->left, N);
        preOrderCopy(R->right, N);
    }
}
// postOrderDelete()
// Deletes all Nodes in the subtree rooted at R.
void Dictionary::postOrderDelete(Node* R)
{
    if(R != nil)
    {
        postOrderDelete(R->left);
        postOrderDelete(R->right);
        R->left = nullptr;
        R->right = nullptr;
        R->parent = nullptr;
        delete R;
        num_pairs--;
    }
}
// search()
// Searches the subtree rooted at R for a Node with key==k. Returns
// the address of the Node if it exists, returns nil otherwise.
Dictionary::Node* Dictionary::search(Node* R, keyType k) const
{
    if(R == nil || k == R->key)
    {
        return R;
    }
    else if(k < R->key)
    {
        return search(R->left, k);
    }
    else// if (k > R->key)
    {
        return search(R->right, k);
    }
}
// findMin()
// If the subtree rooted at R is not empty, returns a pointer to the 
// leftmost Node in that subtree, otherwise returns nil.
Dictionary::Node* Dictionary::findMin(Node* R)
{
    if((R != nullptr) && (R != nil))
    {
        while(R->left != nil) 
        {
           R = R->left;
        }
        return R;
    }
    else
    {
        return nil;
    }
}
// findMax()
// If the subtree rooted at R is not empty, returns a pointer to the 
// rightmost Node in that subtree, otherwise returns nil.
Dictionary::Node* Dictionary::findMax(Node* R)
{
    
    if((R != nullptr) && (R != nil))
    {
        //cout << "nil &: " << nil;
        while(R->right != nil)
        {
            //cout << "R key: " << R->key << ", val: " << R->val << endl;
            //cout << "R &: " << R << endl;
            R = R->right;
        }
        //cout << R->val << endl;
        //cout << "findMax\n";
        return R;
    }
    else
    {
        return nil;
    }
}

// findNext()
// If N does not point to the rightmost Node, returns a pointer to the
// Node after N in an in-order tree walk.  If N points to the rightmost 
// Node, or is nil, returns nil. 
Dictionary::Node* Dictionary::findNext(Node* N)
{
    if(N->right != nil)
    {
        return findMin(N->right);
    }
    Node* M = N->parent;
    while((M != nil) && (N == M->right))
    {
        N = M;
        M = M->parent;
    }
    return M;
}

// findPrev()
// If N does not point to the leftmost Node, returns a pointer to the
// Node before N in an in-order tree walk.  If N points to the leftmost 
// Node, or is nil, returns nil.
Dictionary::Node* Dictionary::findPrev(Node* N)
{
    if(N->left != nil)
    {
        return findMax(N->left);
    }
    Node* M = N->parent;
    while((M != nil) && (N == M->left))
    {
        N = M;
        M = M->parent;
    }
    return M;
}

// RBT Helper Functions (Optional) -----------------------------------------

// LeftRotate()
void Dictionary::LeftRotate(Node* N)
{
    //set M
    Node* M = N->right;

    // turn M's left subtree into N's right subtree
    N->right = M->left;
    if(M->left != nil) // not necessary if using sentinal nil node
    {
        M->left->parent = N;
    }
    // link M's parent to N
    M->parent = N->parent;
    if(N->parent == nil)
    {
        root = M;
    }
    else if(N == N->parent->left)
    {
        N->parent->left = M;
    }
    else
    {
        N->parent->right = M;
    }
    // put N on M's left
    M->left = N;
    N->parent = M;
}

// RightRotate()
void Dictionary::RightRotate(Node* N)
{
    //set M
    Node* M = N->left;

    //turn M's right subtree into N's left subtree
    N->left = M->right;
    if(M->right != nil) // not necessary if using sentinal nil node
    {
        M->right->parent = N;
    }
    
    //link M's parent to N
    M->parent = N->parent;
    if(N->parent == nil)
    {
        root = M;
    }
    else if(N == N->parent->right)
    {
        N->parent->right = M;
    }
    else
    {
        N->parent->left = M;
    }
    
    //put N on M's right
    M->right = N;
    N->parent = M;
    
}

// RB_InsertFixUP()
void Dictionary::RB_InsertFixUp(Node* N)
{
    while(N->parent->color == 1)
    {
        if(N->parent == N->parent->parent->left) //case 1
        {
            Node* M = N->parent->parent->right;
            if(M->color == 1)
            {
                N->parent->color = 0;
                M->color = 0;
                N->parent->parent->color = 1;
                N = N->parent->parent;
            }
            else 
            {
                if(N == N->parent->right) //case 2
                {
                    N = N->parent;
                    LeftRotate(N);
                }
                //case 3
                N->parent->color = 0;
                N->parent->parent->color = 1;
                RightRotate(N->parent->parent);
            }
        }
        else
        {
            Node* M = N->parent->parent->left;
            if(M->color == 1) //case 4
            {
                N->parent->color = 0;
                M->color = 0;
                N->parent->parent->color = 1;
                N = N->parent->parent;
            }
            else
            {
                if(N == N->parent->left) //cse 5
                {
                    N = N->parent;
                    RightRotate(N);
                }
                //case 6
                N->parent->color = 0;
                N->parent->parent->color = 1;
                LeftRotate(N->parent->parent);
            }
        }
    }
    root->color = 0;
    
}

// RB_Transplant()
void Dictionary::RB_Transplant(Node* u, Node* v)
{}

// RB_DeleteFixUp()
void Dictionary::RB_DeleteFixUp(Node* N)
{
    while(N != root && N->color == 0)
    {
        if(N == N->parent->left)
        {
            Node* M = N->parent->right;
            if(M->color == 1) //case 1
            {
                M->color = 0;
                N->parent->color = 1;
                LeftRotate(N->parent);
                M = N->parent->right;
            }
            if(M->left->color == 0 && M->right->color == 0) //case 2
            {
                M->color = 1;
                N = N->parent;
            }
            else
            {
                if(M->right->color == 0) //case 3
                {
                    M->left->color = 0;
                    M->color = 1;
                    RightRotate(M);
                    M = N->parent->right;
                }
                //case 4
                M->color = N->parent->color; 
                N->parent->color = 0;
                M->right->color = 0;
                LeftRotate(N->parent);
                N = root;
            }
        }
        else
        {
            Node* M = N->parent->left;
            if(M->color == 1) //case 5
            {
                M->color = 0;
                N->parent->color = 1;
                RightRotate(N->parent);
                M = N->parent->left;
            }
            if(M->right->color == 0 && M->left->color == 0) //case 6
            {
                M->color = 1;
                N = N->parent;
            }
            else
            {
                if(M->left->color == 0) //case 7
                {
                    M->right->color = 0;
                    M->color = 1;
                    LeftRotate(M);
                    M = N->parent->left;
                }
                //case 8
                M->color = N->parent->color;
                N->parent->color = 0;
                M->left->color = 0;
                RightRotate(N->parent);
                N = root;
            }
        }
    }
    N->color = 0;
    //std::cout << "D fixup end\n";
}

// RB_Delete()
void Dictionary::RB_Delete(Node* N)
{
    //std::cout << "delete called\n";
    Node* M = N;
    Node* O = nullptr;
    int ogColor = M->color;
    num_pairs--;
    if(N == current)
    {
        current = nil;
    }
    if(N->left == nil)
    {
        O = N->right;
        transplant(N, N->right);
    }
    else if(N->right == nil)
    {
        O = N->left;
        transplant(N, N->left);
    }
    else
    {
        M = findMin(N->right);
        ogColor = M->color;
        O = M->right;
        if(M->parent == N)
        {
            O->parent = M;
        }
        else //if(M->parent != N)
        {
            transplant(M, M->right);
            M->right = N->right;
            M->right->parent = M;
        }
        transplant(N, M);
        M->left = N->left;
        M->left->parent = M;
        M->color = N->color;
    }
    delete N;
    if(ogColor == 0)
    {
        RB_DeleteFixUp(O);
    }
    //std::cout << "delete end\n";
}

// Access functions --------------------------------------------------------
// size()
// Returns the size of this Dictionary.
int Dictionary::size() const
{
    return num_pairs;
}

// contains() or lookup
// Returns true if there exists a pair such that key==k, and returns false
// otherwise.
bool Dictionary::contains(keyType k) const
{
    if(num_pairs == 0)
    {
        return false;
    }
    if(search(root, k) == nil)
    {
        return false;
    }
    else
    {
        return true;
    }
}

// getValue()
// Returns a reference to the value corresponding to key k.
// Pre: contains(k)
valType& Dictionary::getValue(keyType k) const
{
    Node* S = search(root, k);
    if(S == nil)
    {
        throw std::logic_error("Dictionary: getValue(): key \"" + k + "\" does not exist");
    }
    return S->val;
}

// hasCurrent()
// Returns true if the current iterator is defined, and returns false 
// otherwise.
bool Dictionary::hasCurrent() const
{
    if(current == nullptr || current == nil)
    {
        return false;
    }
    else
    {
        return true;
    }
}

// currentKey()
// Returns the current key.
// Pre: hasCurrent() 
keyType Dictionary::currentKey() const
{
    //cout << current << ", nil: " << nil << endl;
    //cout << "nil key: " << nil->key << endl;
    if(current == nil)
    {
        //cout << "here2\n";
        throw std::logic_error("Dictionary: currentKey(): current undefined");
        //cout << "here3\n";
    }
    
    return current->key;
}

// currentVal()
// Returns a reference to the current value.
// Pre: hasCurrent()
valType& Dictionary::currentVal() const
{
    if(current == nil)
    {
        throw std::logic_error("Dictionary: currentVal(): current undefined");
    }
    return current->val;
}


// Manipulation procedures -------------------------------------------------

// clear()
// Resets this Dictionary to the empty state, containing no pairs.
void Dictionary::clear()
{
    postOrderDelete(root);
    root = nil;
    current = nil;
}

// setValue()
// If a pair with key==k exists, overwrites the corresponding value with v, 
// otherwise inserts the new pair (k, v).
void Dictionary::setValue(keyType k, valType v)
{
    Node* N = search(root, k);
    if(N != nil)
    {
        N->val = v;
        //std::cout << "val: " << N->val << ", key: " << N->key << std::endl;
    }
    else
    {
        num_pairs++;
        Node* Z = new Node(k, v);
        Z->parent = nil;
        Node* Y = nil;
        Node* X = root;
        while(X != nil)
        {
            Y = X;
            if(Z->key < X->key)
            {
                X = X->left;
            }
            else
            {
                X = X->right;
            }
        }
        Z->parent = Y;
        if(Y == nil)
        {
            root = Z;
        }
        else if(Z->key < Y->key)
        {
            Y->left = Z;
        }
        else
        {
            Y->right = Z;
        }
        Z->left = nil;
        Z->right = nil;
        Z->color = 1;
        RB_InsertFixUp(Z);
        //std::cout << "val: " << Z->val << ", key: " << Z->key << std::endl;
    }
}

void Dictionary::transplant(Node* U, Node* V)
{
    if(U->parent == nil)
    {
        root = V;
    }
    else if(U == U->parent->left)
    {
        U->parent->left = V;
    }
    else
    {
        U->parent->right = V;
    }
    V->parent = U->parent;
}
// remove()
// Deletes the pair for which key==k. If that pair is current, then current
// becomes undefined.
// Pre: contains(k).
void Dictionary::remove(keyType k)
{

    Node* N = search(root, k);
    if(N == nil)
    {
        throw std::logic_error("Dictionary: remove(): key \"" + k + "\" does not exist");
    }
    //std::cout << "del val: " << N->val << ", key: " << N->key << std::endl;
    RB_Delete(N);
    /*
    num_pairs--;
    if(N == current)
    {
        current = nil;
    }
    if(N->left == nil)
    {
        transplant(N, N->right);
    }
    else if(N->right == nil)
    {
        transplant(N, N->left);
    }
    else
    {
        Node* M = findMin(N->right);
        if(M->parent != N)
        {
            transplant(M, M->right);
            M->right = N->right;
            M->right->parent = M;
        }
        transplant(N, M);
        M->left = N->left;
        M->left->parent = M;
    }
    delete N;*/
}

// begin()
// If non-empty, places current iterator at the first (key, value) pair
// (as defined by the order operator < on keys), otherwise does nothing. 
void Dictionary::begin()
{
    if(num_pairs != 0)
    {
        current = findMin(root);
    }
}

// end()
// If non-empty, places current iterator at the last (key, value) pair
// (as defined by the order operator < on keys), otherwise does nothing. 
void Dictionary::end()
{
    if(num_pairs != 0)
    {
        current = findMax(root);
    }
}

// next()
// If the current iterator is not at the last pair, advances current 
// to the next pair (as defined by the order operator < on keys). If 
// the current iterator is at the last pair, makes current undefined.
// Pre: hasCurrent()
void Dictionary::next()
{
    if(current == nil)
    {
        throw std::logic_error("Dictionary: next(): current undefined");
    }
    if(hasCurrent() == true)
    {
        current = findNext(current);
    }
}

// prev()
// If the current iterator is not at the first pair, moves current to  
// the previous pair (as defined by the order operator < on keys). If 
// the current iterator is at the first pair, makes current undefined.
// Pre: hasCurrent()
void Dictionary::prev()
{
    if(current == nil)
    {
        throw std::logic_error("Dictionary: prev(): current undefined");
    }
    if(hasCurrent() == true)
    {
        current = findPrev(current);
    }
}
// Other Functions ---------------------------------------------------------
// to_string()
// Returns a string representation of this Dictionary. Consecutive (key, value)
// pairs are separated by a newline "\n" character, and the items key and value 
// are separated by the sequence space-colon-space " : ". The pairs are arranged 
// in order, as defined by the order operator <.
std::string Dictionary::to_string() const
{
    std::string s;
    inOrderString(s, root);
    return s;
}

// pre_string()
// Returns a string consisting of all keys in this Dictionary. Consecutive
// keys are separated by newline "\n" characters. The key order is given
// by a pre-order tree walk.
std::string Dictionary::pre_string() const
{
    std::string s;
    preOrderString(s, root);
    return s;
}

// equals()
// Returns true if and only if this Dictionary contains the same (key, value)
// pairs as Dictionary D.
bool Dictionary::equals(const Dictionary& D) const
{
    if(num_pairs != D.num_pairs)
    {
        return false;
    }
    std::string s;
    std::string c;
    inOrderString(s, root);
    D.inOrderString(c, D.root);
    return (s == c);
}
// Overloaded Operators ----------------------------------------------------

// operator<<()
// Inserts string representation of Dictionary D into stream, as defined by
// member function to_string().
std::ostream& operator<<( std::ostream& stream, Dictionary& D )
{
    return stream << D.to_string();
}

// operator==()
// Returns true if and only if Dictionary A equals Dictionary B, as defined
// by member function equals(). 
bool operator==( const Dictionary& A, const Dictionary& B )
{
    return A.equals(B);
}

// operator=()
// Overwrites the state of this Dictionary with state of D, and returns a
// reference to this Dictionary.
Dictionary& Dictionary::operator=( const Dictionary& D )
{
    if(this != &D)
    {
        //std::cout << " = root val: " << D.root->val << ", key: " << D.root->key << std::endl;
        Dictionary temp = Dictionary(D);
        
        std::swap(nil, temp.nil);
        std::swap(root, temp.root);
        std::swap(num_pairs, temp.num_pairs);
        
    }
    return *this;
}
