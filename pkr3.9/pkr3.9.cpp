#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace std;

// 1. Опис структури бінарного дерева (2 інформаційних поля за вимогою варіанту 18)
struct Node {
    int data;     // Основне поле (ціле число)
    char id;      // Допоміжне поле (символ, щоб відрізняти однакові значення)
    Node* left;
    Node* right;
};

// --- ДОПОМІЖНІ ФУНКЦІЇ ---

// Функція створення нового вузла
Node* createNode(int data, char id) {
    Node* newNode = new Node();
    newNode->data = data;
    newNode->id = id;
    newNode->left = nullptr;
    newNode->right = nullptr;
    return newNode;
}

// Функція повного очищення дерева (для звільнення пам'яті та видалення гілок)
void destroyTree(Node*& root) {
    if (root != nullptr) {
        destroyTree(root->left);
        destroyTree(root->right);
        delete root;
        root = nullptr;
    }
}

// --- ОСНОВНІ ЗАВДАННЯ ---

// 2.1 Додавання елемента у звичайне бінарне дерево (випадковий розподіл)
void insertBT(Node*& root, int data, char id) {
    if (root == nullptr) {
        root = createNode(data, id);
        return;
    }
    // Просте рандомне додавання для формування структури не-пошукового дерева
    if (rand() % 2 == 0) {
        insertBT(root->left, data, id);
    }
    else {
        insertBT(root->right, data, id);
    }
}

// 2.1 Створення бінарного дерева з наперед вказаною кількістю елементів
Node* generateBT(int count) {
    Node* root = nullptr;
    for (int i = 0; i < count; ++i) {
        insertBT(root, rand() % 50, 'a' + (i % 26)); // випадкове число та буква
    }
    return root;
}

// 2.2 Вивід дерева на екран (горизонтально) з виділенням елемента
void printTree(Node* root, int space, Node* highlightNode) {
    if (root == nullptr) return;
    space += 7;
    printTree(root->right, space, highlightNode);
    cout << endl;
    for (int i = 7; i < space; i++) cout << " ";

    // Виділення поточного (знайденого) елемента квадратними дужками
    if (root == highlightNode) {
        cout << "[" << root->data << "-" << root->id << "]\n";
    }
    else {
        cout << root->data << "-" << root->id << "\n";
    }
    printTree(root->left, space, highlightNode);
}

// 2.4 Добавлення нового елемента у бінарне дерево пошуку (BST)
void insertBST(Node*& root, int data, char id) {
    if (root == nullptr) {
        root = createNode(data, id);
        return;
    }
    if (data < root->data) {
        insertBST(root->left, data, id);
    }
    else {
        // Рівні або більші значення йдуть вправо
        insertBST(root->right, data, id);
    }
}

// 2.3 Створення бінарного дерева пошуку із наперед вказаною кількістю елементів
Node* generateBST(int count) {
    Node* root = nullptr;
    for (int i = 0; i < count; ++i) {
        insertBST(root, rand() % 50, 'A' + (i % 26));
    }
    return root;
}

// Допоміжні функції для балансування (2.5)
void storeNodesInOrder(Node* root, vector<Node*>& nodes) {
    if (root == nullptr) return;
    storeNodesInOrder(root->left, nodes);
    nodes.push_back(root);
    storeNodesInOrder(root->right, nodes);
}

Node* buildBalancedTree(vector<Node*>& nodes, int start, int end) {
    if (start > end) return nullptr;
    int mid = start + (end - start) / 2;
    Node* root = nodes[mid];
    root->left = buildBalancedTree(nodes, start, mid - 1);
    root->right = buildBalancedTree(nodes, mid + 1, end);
    return root;
}

// 2.5 Збалансування бінарного дерева пошуку
Node* balanceBST(Node* root) {
    if (root == nullptr) return nullptr;
    vector<Node*> nodes;
    storeNodesInOrder(root, nodes);
    return buildBalancedTree(nodes, 0, nodes.size() - 1);
}

// Пошук мінімального вузла (потрібен для видалення з 2 дочірніми)
Node* findMinNode(Node* root) {
    while (root && root->left != nullptr) root = root->left;
    return root;
}

// 2.6 - 2.8 Видалення елемента (універсальна функція для BST, яка покриває 0, 1, 2 дочірніх вузли)
Node* deleteNodeBST(Node* root, int key) {
    if (root == nullptr) return root;

    if (key < root->data) {
        root->left = deleteNodeBST(root->left, key);
    }
    else if (key > root->data) {
        root->right = deleteNodeBST(root->right, key);
    }
    else {
        // Знайшли елемент
        // Випадок 1 та 2: немає дочірніх або 1 дочірній вузол
        if (root->left == nullptr) {
            Node* temp = root->right;
            delete root;
            return temp;
        }
        else if (root->right == nullptr) {
            Node* temp = root->left;
            delete root;
            return temp;
        }
        // Випадок 3: 2 дочірніх вузли
        Node* temp = findMinNode(root->right);
        root->data = temp->data;
        root->id = temp->id;
        root->right = deleteNodeBST(root->right, temp->data);
    }
    return root;
}

// 2.9 Видалення цілої гілки (елемента з усіма його нащадками)
Node* deleteBranchBST(Node* root, int key) {
    if (root == nullptr) return nullptr;
    if (key < root->data) {
        root->left = deleteBranchBST(root->left, key);
    }
    else if (key > root->data) {
        root->right = deleteBranchBST(root->right, key);
    }
    else {
        // Знайшли гілку - видаляємо весь підвузол
        destroyTree(root);
    }
    return root;
}

// --- ВАРІАНТ 18 ---
// 2.10 Знайти останній елемент із мінімальним значенням при інфіксному обході
void findLastMinInOrderHelper(Node* node, Node*& lastMinNode) {
    if (node == nullptr) return;

    // Інфіксний обхід: Ліве піддерево -> Корінь -> Праве піддерево (зліва направо)
    findLastMinInOrderHelper(node->left, lastMinNode);

    // Перевірка умови: якщо поточний елемент менший або рівний знайденому мінімуму
    // Використовуємо <= щоб оновлювати вказівник на ОСТАННІЙ знайдений такий самий мінімум
    if (lastMinNode == nullptr || node->data <= lastMinNode->data) {
        lastMinNode = node;
    }

    findLastMinInOrderHelper(node->right, lastMinNode);
}

// Функція-обгортка, яка повертає результат (згідно з вимогою: "повертає у місце виклику")
Node* getLastMinInOrder(Node* root) {
    Node* lastMin = nullptr;
    findLastMinInOrderHelper(root, lastMin);
    return lastMin;
}

// --- ГОЛОВНА ПРОГРАМА (МЕНЮ) ---
int main() {
    srand(time(0));
    Node* root = nullptr;
    Node* highlightedNode = nullptr;
    int choice = 0;
    int count, value;
    char id;

    while (true) {
        cout << "\n========== МЕНЮ ==========\n";
        cout << "1. Створити звичайне бінарне дерево (випадково)\n";
        cout << "2. Створити бінарне дерево пошуку (BST)\n";
        cout << "3. Вивести дерево на екран\n";
        cout << "4. Додати елемент у BST\n";
        cout << "5. Збалансувати BST\n";
        cout << "6. Видалити вузол за значенням (покриває 0, 1 або 2 дочірні вузли)\n";
        cout << "7. Видалити гілку (вузол з усіма нащадками)\n";
        cout << "8. Варіант 18: Знайти останній елемент з мінімальним значенням (інфіксний обхід)\n";
        cout << "9. Очистити виділення\n";
        cout << "0. Вихід\n";
        cout << "Оберіть дію: ";
        cin >> choice;

        switch (choice) {
        case 1:
            destroyTree(root);
            highlightedNode = nullptr;
            cout << "Введіть кількість елементів: ";
            cin >> count;
            root = generateBT(count);
            cout << "Звичайне бінарне дерево створено.\n";
            break;
        case 2:
            destroyTree(root);
            highlightedNode = nullptr;
            cout << "Введіть кількість елементів: ";
            cin >> count;
            root = generateBST(count);
            cout << "Бінарне дерево пошуку створено.\n";
            break;
        case 3:
            cout << "\nСтруктура дерева (повернута на 90 градусів):\n";
            printTree(root, 0, highlightedNode);
            break;
        case 4:
            cout << "Введіть значення (ціле число): ";
            cin >> value;
            cout << "Введіть ідентифікатор (один символ): ";
            cin >> id;
            insertBST(root, value, id);
            cout << "Елемент додано.\n";
            break;
        case 5:
            root = balanceBST(root);
            cout << "Дерево збалансовано.\n";
            break;
        case 6:
            cout << "Введіть значення елемента для видалення: ";
            cin >> value;
            root = deleteNodeBST(root, value);
            cout << "Операцію видалення завершено.\n";
            if (highlightedNode && highlightedNode->data == value) highlightedNode = nullptr;
            break;
        case 7:
            cout << "Введіть корінь гілки для видалення: ";
            cin >> value;
            root = deleteBranchBST(root, value);
            cout << "Гілку видалено.\n";
            if (highlightedNode && highlightedNode->data == value) highlightedNode = nullptr;
            break;
        case 8:
            highlightedNode = getLastMinInOrder(root);
            if (highlightedNode != nullptr) {
                cout << "Знайдено елемент: Значення = " << highlightedNode->data
                    << ", ID = " << highlightedNode->id << endl;
                cout << "Тепер він буде виділений квадратними дужками при виводі.\n";
            }
            else {
                cout << "Дерево порожнє.\n";
            }
            break;
        case 9:
            highlightedNode = nullptr;
            cout << "Виділення знято.\n";
            break;
        case 0:
            destroyTree(root);
            cout << "Роботу завершено.\n";
            return 0;
        default:
            cout << "Невірний вибір. Спробуйте ще раз.\n";
        }
    }
}