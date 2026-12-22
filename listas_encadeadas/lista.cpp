#include <iostream>


// 1. Definição do nó
struct No {
    int dado; // Dado armazenado
    No* proximo; // Ponteiro para o próximo nó

    // Construtor para facilitar a criação de um novo nó
    No(int valor) : dado(valor), proximo(nullptr){}
};

// 2. Definição da lista encadeada
class ListaEncadeada {
private:
    No* cabeca; // Ponteiro para o próximo elemento da lista

public:
    // Construtor: inicializa a lista vazia
    ListaEncadeada() : cabeca(nullptr) {}

    // Destrutor: libera a memória alocada para destruir a lista
    ~ListaEncadeada() {
        No* current = cabeca;
        while(current != nullptr) {
            No* proximoNo = current->proximo;
            delete current;
            current = proximoNo;
        }
    }

    // Inserir no início: O(1)
    void inserirInicio(int valor) {
        No* novoNo = new No(valor);
        novoNo->proximo = cabeca;
        cabeca = novoNo;
    }

    // Inserir no final: O(n)
    void inserirFinal(int valor) {
        No* novoNo = new No(valor);

        // Se a lista estiver vazia, o novo nó vira o inicio
        if(cabeca == nullptr) {
            cabeca = novoNo;
            return;
        }

        // Percorre até encontrar o ultimo nó
        No* temp = cabeca;
        while (temp->proximo != nullptr) {
            temp = temp->proximo;
        }
        temp->proximo = novoNo;
    }

    // Remover um elemento pelo valor
    void remover(int valor) {
        if(cabeca == nullptr) return;

        // Caso especial: o elemento está no início
        if (cabeca->dado == valor) {
            No* temp = cabeca;
            cabeca = cabeca->proximo;
            delete temp;
            return;
        }

        // Procura o nó anterior ao que será removido
        No* current = cabeca;
        while(current->proximo != nullptr && current->proximo->dado != valor) {
            current = current->proximo;
        }

        // Se encontrou o valor, ajusta os ponteiros e libera a memória
        if(current->proximo != nullptr) {
            No* noParaDeletar = current->proximo;
            current->proximo = noParaDeletar->proximo;
            delete noParaDeletar;
        }
    }

    // Exibir todos os elementos: O(n)
    void display() const {
        No* temp = cabeca;
        while(temp != nullptr) {
            std::cout << temp->dado << " -> ";
            temp = temp->proximo;
        }
        std::cout << "nullptr" << std::endl;
    }
};

// Testando a lista
int main() {
    ListaEncadeada list;

    list.inserirFinal(10);
    list.inserirFinal(20);
    list.inserirInicio(5);
    list.inserirFinal(30);

    std::cout << "Lista atual: ";
    list.display(); // Vai exibir a saída da lista

    list.remover(20);
    std::cout << "Apos remover 20: ";
    list.display(); // Saída pós-remoção

    return 0;
}