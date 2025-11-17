#include <iostream>

using namespace std;

// --- Estruturas Básicas ---

// Estrutura do Nó (Elemento da lista)
struct No {
    int valor;      // O dado armazenado no nó
    No* proximo;    // Ponteiro para o próximo nó
};

// Estrutura da Lista (A TAD em si)
// Usamos um ponteiro para o FIM da lista.
// O proximo do FIM aponta para o INICIO.
struct LCSE {
    No* fim; // Ponteiro para o último elemento
};

// --- Funções da TAD (Questão 1) ---

/**
 * 1. Inicializar
 * [cite: 108]
 */
void inicializar(LCSE &lista) {
    lista.fim = NULL; // Lista vazia não tem fim
}

/**
 * 2. Verificar lista Vazia
 * [cite: 110]
 */
bool estaVazia(LCSE &lista) {
    return (lista.fim == NULL);
}

/**
 * 3. Alocar e desalocar Nó
 * [cite: 109]
 * Em C++, usamos 'new' para alocar e 'delete' para desalocar.
 * Esta função é um auxiliar para criar um nó já com o valor.
 */
No* criarNo(int valor) {
    No* novo = new No;
    if (novo) {
        novo->valor = valor;
        novo->proximo = NULL;
    }
    return novo;
}


/**
 * 4. Inserir no Início
 * [cite: 111]
 */
void inserirInicio(LCSE &lista, int valor) {
    No* novo = criarNo(valor);
    if (novo == NULL) { // Falha ao alocar memória
        cout << "Erro: Falha ao alocar memoria." << endl;
        return;
    }

    if (estaVazia(lista)) {
        lista.fim = novo;       // Se é o primeiro nó, o fim é ele mesmo
        novo->proximo = novo;   // E ele aponta para si mesmo
    } else {
        novo->proximo = lista.fim->proximo; // Novo aponta para o antigo início
        lista.fim->proximo = novo;          // Fim aponta para o novo início
    }
    cout << "Inserido no inicio: " << valor << endl;
}

/**
 * 5. Inserir no Fim
 * [cite: 111]
 */
void inserirFim(LCSE &lista, int valor) {
    No* novo = criarNo(valor);
    if (novo == NULL) {
        cout << "Erro: Falha ao alocar memoria." << endl;
        return;
    }

    if (estaVazia(lista)) {
        lista.fim = novo;
        novo->proximo = novo;
    } else {
        novo->proximo = lista.fim->proximo; // Novo aponta para o início
        lista.fim->proximo = novo;          // Antigo fim aponta para o novo
        lista.fim = novo;                   // Atualiza o ponteiro do fim
    }
    cout << "Inserido no fim: " << valor << endl;
}

/**
 * 6. Remover no Início
 * [cite: 112]
 */
void removerInicio(LCSE &lista) {
    if (estaVazia(lista)) {
        cout << "Erro: Lista vazia." << endl;
        return;
    }

    No* noRemover = lista.fim->proximo; // O início é o próximo do fim
    int valorRemovido = noRemover->valor;

    if (lista.fim == noRemover) { // Se só tem um elemento
        lista.fim = NULL;
    } else {
        lista.fim->proximo = noRemover->proximo; // Fim aponta para o novo início
    }

    delete noRemover; // Desaloca o nó [cite: 109]
    cout << "Removido do inicio: " << valorRemovido << endl;
}

/**
 * 7. Remover no Fim
 * [cite: 112]
 */
void removerFim(LCSE &lista) {
    if (estaVazia(lista)) {
        cout << "Erro: Lista vazia." << endl;
        return;
    }

    No* noRemover = lista.fim;
    int valorRemovido = noRemover->valor;

    if (lista.fim == lista.fim->proximo) { // Se só tem um elemento
        lista.fim = NULL;
    } else {
        // Precisamos achar o nó ANTERIOR ao fim
        No* anterior = lista.fim->proximo; // Começa no início
        while (anterior->proximo != lista.fim) {
            anterior = anterior->proximo;
        }
        anterior->proximo = lista.fim->proximo; // Anterior aponta para o início
        lista.fim = anterior;                   // Atualiza o fim
    }

    delete noRemover; // Desaloca o nó [cite: 109]
    cout << "Removido do fim: " << valorRemovido << endl;
}

/**
 * 8. Buscar Elemento
 * [cite: 113]
 */
No* buscar(LCSE &lista, int valor) {
    if (estaVazia(lista)) {
        return NULL;
    }

    No* atual = lista.fim->proximo; 
    do {
        if (atual->valor == valor) {
            cout << "Encontrado: " << valor << endl;
            return atual;
        }
        atual = atual->proximo;
    } while (atual != lista.fim->proximo); 

    cout << "Nao encontrado: " << valor << endl;
    return NULL; 
}

/**
 * 9. Imprimir Lista
 * [cite: 114]
 */
void imprimir(LCSE &lista) {
    if (estaVazia(lista)) {
        cout << "Lista: (vazia)" << endl;
        return;
    }

    No* atual = lista.fim->proximo;
    cout << "Lista: INICIO -> ";
    do {
        cout << "[" << atual->valor << "] -> ";
        atual = atual->proximo;
    } while (atual != lista.fim->proximo); 
    
    cout << "FIM(-> INICIO)" << endl;
}



int main() {
    LCSE minhaLista;

    // Testando Inicializar [cite: 108]
    inicializar(minhaLista);

    // Testando Imprimir [cite: 114] e Vazia [cite: 110]
    imprimir(minhaLista);
    cout << "Esta vazia? " << (estaVazia(minhaLista) ? "Sim" : "Nao") << endl;
    cout << "---" << endl;

    // Testando Inserir Inicio [cite: 111]
    inserirInicio(minhaLista, 10);
    imprimir(minhaLista);
    inserirInicio(minhaLista, 5);
    imprimir(minhaLista);
    cout << "---" << endl;

    // Testando Inserir Fim [cite: 111]
    inserirFim(minhaLista, 20);
    imprimir(minhaLista);
    inserirFim(minhaLista, 30);
    imprimir(minhaLista);
    cout << "---" << endl;

    // Testando Buscar [cite: 113]
    buscar(minhaLista, 20);
    buscar(minhaLista, 99);
    cout << "---" << endl;

    // Testando Remover Inicio [cite: 112]
    removerInicio(minhaLista);
    imprimir(minhaLista);
    cout << "---" << endl;

    // Testando Remover Fim [cite: 112]
    removerFim(minhaLista);
    imprimir(minhaLista);
    cout << "---" << endl;

    // Esvaziando a lista
    removerFim(minhaLista);
    removerInicio(minhaLista);
    imprimir(minhaLista);
    cout << "Esta vazia? " << (estaVazia(minhaLista) ? "Sim" : "Nao") << endl;

    return 0;
}
