#include <iostream>
using namespace std;
//===============================================================
// ESTRUTURA DO NÓ
struct No {
    int valor;
    No* esquerda;
    No* direita;

    // Construtor com valores padrão equivalentes ao "None" (nullptr em C++)
    No(int v, No* esq = nullptr, No* dir = nullptr) {
        valor = v;
        esquerda = esq;
        direita = dir;
    }
};
//===============================================================
// FUNÇÃO DE BUSCA
No* buscar(No* no, int valor) {
    // Caso base: se o nó for nulo ou se o valor for encontrado
    if (no == nullptr || no->valor == valor) {
        return no;
    }

    // Se o valor procurado for maior, busca na subárvore direita
    if (valor > no->valor) {
        return buscar(no->direita, valor);
    }

    // Caso contrário, busca na subárvore esquerda
    return buscar(no->esquerda, valor);
}
//===============================================================
// FUNÇÃO DE INSERÇÃO
No* inserir(No* no, int valor) {
    // Caso base: se a subárvore estiver vazia, cria o novo nó usando 'new'
    if (no == nullptr) {
        return new No(valor);
    }

    // Navega pela árvore dependendo do valor
    if (valor < no->valor) {
        no->esquerda = inserir(no->esquerda, valor);
    } else if (valor > no->valor) {
        no->direita = inserir(no->direita, valor);
    }

    // Retorna o ponteiro do nó atual
    return no;
}
//===============================================================
// FUNÇÃO DE ENCONTRAR O NÓ MAIS A ESQUERDA 
// (geralmente usada para achar o valor mínimo de uma subárvore ou para ajudar na remoção de um nó)
No* mais_a_esquerda(No* no) {
    No* atual = no;
    
    // O 'atual != nullptr' garante que não vamos travar o programa se a árvore estiver vazia
    while (atual != nullptr && atual->esquerda != nullptr) {
        atual = atual->esquerda;
    }
    
    return atual;
}
//===============================================================
// FUNÇÃO DE REMOÇÃO
No* deletar(No* no, int valor) {
    // Caso base: árvore vazia ou valor não encontrado
    if (no == nullptr) {
        return no;
    }

    // Procura o nó a ser deletado
    if (valor < no->valor) {
        no->esquerda = deletar(no->esquerda, valor);
    } 
    else if (valor > no->valor) {
        no->direita = deletar(no->direita, valor);
    } 
    // Encontrou o nó que deve ser deletado!
    else {
        // Caso 1 e 2: Nó com apenas um filho ou nenhum filho
        if (no->esquerda == nullptr) {
            No* temp = no->direita;
            delete no; // <--- LIBERA A MEMÓRIA AQUI!
            return temp;
        } 
        else if (no->direita == nullptr) {
            No* temp = no->esquerda;
            delete no; // <--- LIBERA A MEMÓRIA AQUI!
            return temp;
        }

        // Caso 3: Nó com dois filhos
        // Pega o sucessor (menor nó da subárvore direita)
        No* temp = mais_a_esquerda(no->direita);
        
        // Copia o valor do sucessor para o nó atual
        no->valor = temp->valor;
        
        // Deleta recursivamente o sucessor que foi copiado
        no->direita = deletar(no->direita, temp->valor);
    }
    
    return no;
}
//===============================================================
// FUNÇÃO DE IMPRIMIR PRÉ ORDEM
void pre_ordem(No* no) {
    if (no != nullptr) {
        cout << no->valor << " "; // 1. Visita a raiz primeiro
        pre_ordem(no->esquerda);   // 2. Vai para a esquerda
        pre_ordem(no->direita);    // 3. Vai para a direita
    }
}
//===============================================================
// FUNÇÃO DE IMPRIMIR EM ORDEM
void em_ordem(No* no) {
    if (no != nullptr) {
        em_ordem(no->esquerda);   // Visita a subárvore esquerda
        cout << no->valor << " "; // Imprime o valor do nó atual com um espaço
        em_ordem(no->direita);    // Visita a subárvore direita
    }
}
//===============================================================
// FUNÇÃO DE IMPRIMIR PÓS ORDEM
void pos_ordem(No* no) {
    if (no != nullptr) {
        pos_ordem(no->esquerda);   // 1. Vai toda para a esquerda
        pos_ordem(no->direita);    // 2. Vai toda para a direita
        cout << no->valor << " "; // 3. Visita a raiz por último
    }
}
//===============================================================

//===============================================================
int main () {

    // 1. Criando a árvore
    //         50
    //        /  \
    //       30   70
    //      / \   / \
    //     20 40 60 80
    No* raiz = nullptr;
    
    // Criando o array com as chaves para inserção
    int chaves[] = {50, 30, 20, 40, 70, 60, 80};
    
    // Calculando o tamanho do array dinamicamente
    int tamanho = sizeof(chaves) / sizeof(chaves[0]);

    // Loop para inserir os valores na árvore
    for (int i = 0; i < tamanho; i++) {
        raiz = inserir(raiz, chaves[i]);
    }

    cout << "Arvore original (em ordem):" << endl;
    em_ordem(raiz);  // Saída esperada: 20 30 40 50 60 70 80
    cout << endl << endl;

    // 2. Buscando um elemento
    int elemento = 60;
    No* resultado = buscar(raiz, elemento);
    
    if (resultado != nullptr) {
        cout << "Elemento " << elemento << " encontrado na arvore!" << endl;
    } else {
        cout << "Elemento " << elemento << " nao encontrado." << endl;
    }

    // 3. Removendo um elemento (ex: nó 50, que possui dois filhos)
    cout << "\nDeletando o no 50..." << endl;
    raiz = deletar(raiz, 50);

    cout << "Arvore apos a remocao (em ordem):" << endl;
    em_ordem(raiz);  // Saída esperada: 20 30 40 60 70 80
    cout << endl;

    return 0;
}