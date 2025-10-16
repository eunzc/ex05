#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

// ===== 실험 파라미터 =====
#define N 1000              // 데이터 개수
#define Q 1000              // 질의(탐색) 개수
#define MAX_VAL 10000       // 값 범위: 0 ~ 10000

// ===== 트리 노드 =====
typedef struct Node {
    int key;
    struct Node* left;
    struct Node* right;
    int height;
} Node;

// ===== 유틸 =====
static inline int maxInt(int a, int b) { return (a > b) ? a : b; }
static inline int getHeight(Node* n) { return n ? n->height : 0; }

static inline int getBalance(Node* n) {
    if (!n) return 0;
    return getHeight(n->left) - getHeight(n->right);
}

Node* new_node(int key) {
    Node* n = (Node*)malloc(sizeof(Node));
    n->key = key;
    n->left = n->right = NULL;
    n->height = 1;
    return n;
}

// ===== 회전 (출력 없음, 조용히 동작) =====
Node* rotateRight(Node* y) {
    Node* x = y->left;
    Node* T2 = x->right;
    x->right = y;
    y->left = T2;
    y->height = maxInt(getHeight(y->left), getHeight(y->right)) + 1;
    x->height = maxInt(getHeight(x->left), getHeight(x->right)) + 1;
    return x;
}

Node* rotateLeft(Node* x) {
    Node* y = x->right;
    Node* T2 = y->left;
    y->left = x;
    x->right = T2;
    x->height = maxInt(getHeight(x->left), getHeight(x->right)) + 1;
    y->height = maxInt(getHeight(y->left), getHeight(y->right)) + 1;
    return y;
}

// ===== 삽입 (BST / AVL) =====
Node* insertBST(Node* root, int key) {
    if (!root) return new_node(key);
    if (key < root->key)      root->left = insertBST(root->left, key);
    else if (key > root->key) root->right = insertBST(root->right, key);
    return root; // 동일 키는 무시 (중복 없음 가정)
}

Node* insertAVL(Node* node, int key) {
    if (!node) return new_node(key);

    if (key < node->key)      node->left = insertAVL(node->left, key);
    else if (key > node->key) node->right = insertAVL(node->right, key);
    else return node; // 동일 키 무시

    node->height = 1 + maxInt(getHeight(node->left), getHeight(node->right));
    int balance = getBalance(node);

    // LL
    if (balance > 1 && key < node->left->key)
        return rotateRight(node);
    // RR
    if (balance < -1 && key > node->right->key)
        return rotateLeft(node);
    // LR
    if (balance > 1 && key > node->left->key) {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }
    // RL
    if (balance < -1 && key < node->right->key) {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }
    return node;
}

// ===== 탐색 (비교 횟수 카운트) =====
int searchArray(int arr[], int n, int key, int* count) {
    for (int i = 0; i < n; i++) {
        (*count)++;
        if (arr[i] == key) return i;
    }
    return -1; // 못 찾으면 비교 n회로 끝남
}

Node* searchBST(Node* root, int key, int* count) {
    while (root) {
        (*count)++;
        if (key == root->key) return root;
        root = (key < root->key) ? root->left : root->right;
    }
    return NULL; // 못 찾으면 마지막까지 비교한 횟수로 종료
}

Node* searchAVL(Node* root, int key, int* count) {
    while (root) {
        (*count)++;
        if (key == root->key) return root;
        root = (key < root->key) ? root->left : root->right;
    }
    return NULL;
}

// ===== 메모리 해제 =====
void free_tree(Node* root) {
    if (!root) return;
    free_tree(root->left);
    free_tree(root->right);
    free(root);
}

// ===== 데이터 생성 =====
// (1) 0~10000 사이 무작위 정수 1000개 (중복 X)
void make_dataset1(int out[]) {
    static bool used[MAX_VAL + 1];
    for (int i = 0; i <= MAX_VAL; i++) used[i] = false;

    int cnt = 0;
    while (cnt < N) {
        int x = rand() % (MAX_VAL + 1);
        if (!used[x]) {
            used[x] = true;
            out[cnt++] = x;
        }
    }
}

// (2) 0~999까지 정렬된 정수 1000개
void make_dataset2(int out[]) {
    for (int i = 0; i < N; i++) out[i] = i; // 0..999
}

// (3) 999~0까지 정렬된 정수 1000개
void make_dataset3(int out[]) {
    for (int i = 0; i < N; i++) out[i] = N - 1 - i; // 999..0
}

// (4) value[i] = i * (i % 2 + 2)
void make_dataset4(int out[]) {
    for (int i = 0; i < N; i++) out[i] = i * (i % 2 + 2); 
}


void run_case_and_print(int data_id, int values[]) {
    // 배열 준비
    int arr[N];
    for (int i = 0; i < N; i++) arr[i] = values[i];

    // 트리 구성 
    Node* bst = NULL;
    Node* avl = NULL;
    for (int i = 0; i < N; i++) {
        bst = insertBST(bst, values[i]);
        avl = insertAVL(avl, values[i]);
    }


    double sumArr = 0, sumBST = 0, sumAVL = 0;
    for (int t = 0; t < Q; t++) {
        int key = rand() % (MAX_VAL + 1);
        int c1 = 0, c2 = 0, c3 = 0;

        searchArray(arr, N, key, &c1);
        searchBST(bst, key, &c2);
        searchAVL(avl, key, &c3);

        sumArr += c1;
        sumBST += c2;
        sumAVL += c3;
    }

  
    printf("Array: 데이터 (%d)에서 평균 %.2f회 탐색\n", data_id, sumArr / Q);
    printf("BST:   데이터 (%d)에서 평균 %.2f회 탐색\n", data_id, sumBST / Q);
    printf("AVL:   데이터 (%d)에서 평균 %.2f회 탐색\n\n", data_id, sumAVL / Q);

    free_tree(bst);
    free_tree(avl);
}

int main(void) {
    srand((unsigned int)time(NULL));

    int data[N];

    // (1)
    make_dataset1(data);
    run_case_and_print(1, data);

    // (2)
    make_dataset2(data);
    run_case_and_print(2, data);

    // (3)
    make_dataset3(data);
    run_case_and_print(3, data);

    // (4)
    make_dataset4(data);
    run_case_and_print(4, data);

    return 0;
}
