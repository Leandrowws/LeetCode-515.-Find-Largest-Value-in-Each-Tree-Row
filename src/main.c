#include <stdio.h>
#include <stdlib.h>

struct TreeNode {
     int val;
     struct TreeNode *left;
     struct TreeNode *right;
};

int Altura(struct TreeNode* root) {
    if(root==NULL) {
        return -1;
    } else {
        int dir = Altura(root->right);
        int esq = Altura(root->left);
        if(esq > dir) {
            return esq + 1;
        } else {
            return dir + 1;
        }
    }
}

struct TreeNode* Inserir(struct TreeNode* root, int val) {
    if(root==NULL) {
        struct TreeNode* aux = (struct TreeNode*)malloc(sizeof(struct TreeNode));
        aux->val = val;
        aux->left = NULL;
        aux->right = NULL;
        return aux;
    } else {
        if(val < root->val) {
            root->left = Inserir(root->left, val);
        } else {
            root->right = Inserir(root->right, val);
        }
        return root;
    }
}

void largestValuesAux(struct TreeNode* root, int vet[], int nivel) {
    if(root!=NULL) {
        if(vet[nivel] < root->val) {
            vet[nivel] = root->val;
        }
        largestValuesAux(root->left, vet, nivel + 1);
        largestValuesAux(root->right, vet, nivel + 1);
    }
}

int* largestValues(struct TreeNode* root, int* returnSize) {
    int tam = Altura(root) + 1;
    *returnSize = tam;
    int* vet = (int*)malloc(sizeof(int) * tam);
    for(int i = 0; i < tam; i++) {
        vet[i] = -2147483648;
    }
    largestValuesAux(root, vet, 0);
    return vet;
}

void Imprimir(struct TreeNode* root) {
    if(root!=NULL) {
        Imprimir(root->left);
        printf("%d ", root->val);
        Imprimir(root->right);
    }
}

int main() {
    struct TreeNode *arv = NULL;
    int returnSize;
    

    arv = Inserir(arv, 10);
    arv = Inserir(arv, 5);
    arv = Inserir(arv, 12);
    arv = Inserir(arv, 4);
    arv = Inserir(arv, 7);
    arv = Inserir(arv, 25);

    int *vet = largestValues(arv, &returnSize);

    Imprimir(arv);
   
    printf("\nMaior valor de cada linha: ");
    for(int i = 0; i < returnSize; i++) {
        printf("%d ", vet[i]);
    }

    return 0;
}
