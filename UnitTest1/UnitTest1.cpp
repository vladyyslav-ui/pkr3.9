#include "pch.h" 
#include "CppUnitTest.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

struct Node {
    int data;
    char id;
    Node* left;
    Node* right;
};

Node* createNode(int data, char id) {
    Node* newNode = new Node();
    newNode->data = data;
    newNode->id = id;
    newNode->left = nullptr;
    newNode->right = nullptr;
    return newNode;
}

void insertBST(Node*& root, int data, char id) {
    if (root == nullptr) {
        root = createNode(data, id);
        return;
    }
    if (data < root->data) {
        insertBST(root->left, data, id);
    }
    else {
        insertBST(root->right, data, id);
    }
}

void destroyTree(Node*& root) {
    if (root != nullptr) {
        destroyTree(root->left);
        destroyTree(root->right);
        delete root;
        root = nullptr;
    }
}

void findLastMinInOrderHelper(Node* node, Node*& lastMinNode) {
    if (node == nullptr) return;

    findLastMinInOrderHelper(node->left, lastMinNode);

    if (lastMinNode == nullptr || node->data <= lastMinNode->data) {
        lastMinNode = node;
    }

    findLastMinInOrderHelper(node->right, lastMinNode);
}

Node* getLastMinInOrder(Node* root) {
    Node* lastMin = nullptr;
    findLastMinInOrderHelper(root, lastMin);
    return lastMin;
}



namespace UnitTestTree
{
    TEST_CLASS(BinaryTreeTests)
    {
    public:

        TEST_METHOD(Test_CreateNode)
        {
            Node* node = createNode(42, 'X');

            Assert::IsNotNull(node);
            Assert::AreEqual(42, node->data);
            Assert::AreEqual('X', node->id);
            Assert::IsNull(node->left);
            Assert::IsNull(node->right);

            delete node;
        }

        TEST_METHOD(Test_InsertBST)
        {
            Node* root = nullptr;

            insertBST(root, 10, 'A');
            insertBST(root, 5, 'B');
            insertBST(root, 15, 'C');

            Assert::IsNotNull(root);
            Assert::AreEqual(10, root->data);

            Assert::IsNotNull(root->left);
            Assert::AreEqual(5, root->left->data);
            Assert::AreEqual('B', root->left->id);

            Assert::IsNotNull(root->right);
            Assert::AreEqual(15, root->right->data);
            Assert::AreEqual('C', root->right->id);

            destroyTree(root);
        }

        TEST_METHOD(Test_GetLastMinInOrder_EmptyTree)
        {
            Node* root = nullptr;
            Node* result = getLastMinInOrder(root);

            Assert::IsNull(result);
        }

        TEST_METHOD(Test_GetLastMinInOrder_UniqueElements)
        {
            Node* root = nullptr;

            insertBST(root, 20, 'A');
            insertBST(root, 10, 'B');
            insertBST(root, 30, 'C');
            insertBST(root, 15, 'D');

            Node* result = getLastMinInOrder(root);

            Assert::IsNotNull(result);
            Assert::AreEqual(10, result->data);
            Assert::AreEqual('B', result->id);

            destroyTree(root);
        }

        TEST_METHOD(Test_GetLastMinInOrder_WithDuplicates)
        {
            Node* root = nullptr;

            insertBST(root, 10, 'M');
            insertBST(root, 5, 'A'); 
            insertBST(root, 5, 'B');  
            insertBST(root, 8, 'C');


            Node* result = getLastMinInOrder(root);

            Assert::IsNotNull(result);
            Assert::AreEqual(5, result->data);
            Assert::AreEqual('B', result->id); 

            destroyTree(root);
        }
    };
}