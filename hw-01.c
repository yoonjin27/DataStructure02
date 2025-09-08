#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_LEN 1000

// 트리 노드 구조체
typedef struct Node {
    char label;
    struct Node* left;
    struct Node* right;
} Node;

const char* input; // 입력 문자열 순회용
int errorFlag = 0; // 문법 오류 플래그

// 현재 문자를 스킵하지 않고 반환 (공백 제외)
char peek() {
    while (*input && isspace(*input)) input++;
    return *input;
}

// 현재 문자를 반환하고 다음 문자로 이동
char get() {
    char c = peek();
    if (c) input++;
    return c;
}

// 노드를 재귀적으로 파싱
Node* parseNode() {
    char c = peek();

    // 빈 괄호 처리 또는 닫는 괄호나 끝에 도달한 경우
    if (c == '\0' || c == ')') return NULL;

    // 노드 레이블 읽기
    c = get();
    if (!isalpha(c)) {
        errorFlag = 1;
        return NULL;
    }

    Node* node = (Node*)malloc(sizeof(Node));
    node->label = c;
    node->left = node->right = NULL;

    // 왼쪽 자식 파싱
    if (peek() == '(') {
        get(); // '(' consume
        node->left = parseNode();
        if (peek() == ')') get(); // ')' consume
        else {
            errorFlag = 1;
            return NULL;
        }

        // 오른쪽 자식 있을 경우만 처리
        if (peek() == '(') {
            get(); // '(' consume
            node->right = parseNode();
            if (peek() == ')') get(); // ')' consume
            else {
                errorFlag = 1;
                return NULL;
            }
        }
    }

    return node;
}

// 트리 전체 파싱
Node* parseTree(const char* str) {
    input = str;
    errorFlag = 0;
    Node* root = parseNode();

    // 파싱 후 문자가 남아 있다면 잘못된 입력
    if (!errorFlag && peek() != '\0') {
        errorFlag = 1;
        return NULL;
    }

    return root;
}

// 이진 트리 확인 (각 노드가 최대 두 자식)
int isBinaryTree(Node* node) {
    if (!node) return 1;
    return isBinaryTree(node->left) && isBinaryTree(node->right);
}

// 트리 메모리 해제
void freeTree(Node* node) {
    if (!node) return;
    freeTree(node->left);
    freeTree(node->right);
    free(node);
}

int main() {
    char buffer[MAX_LEN];

    // 사용자 입력
    if (!fgets(buffer, sizeof(buffer), stdin)) {
        printf("ERROR\n");
        return 0;
    }

    // 줄바꿈 제거
    buffer[strcspn(buffer, "\n")] = 0;

    // 공백 제거
    char cleaned[MAX_LEN];
    int j = 0;
    for (int i = 0; buffer[i]; i++) {
        if (!isspace(buffer[i])) {
            cleaned[j++] = buffer[i];
        }
    }
    cleaned[j] = '\0';

    Node* root = parseTree(cleaned);

    if (errorFlag || !root) {
        printf("ERROR\n");
    }
    else if (isBinaryTree(root)) {
        printf("TRUE\n");
    }
    else {
        printf("FALSE\n");
    }

    freeTree(root);
    return 0;
}
