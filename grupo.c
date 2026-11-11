#include "grupo.h"
#include <stddef.h> // Para uso do NULL

void inicializaGrupo(GrupoAventura *grupo) {
    if (grupo == NULL) return;
    
    grupo->quantidade = 0;
    grupo->poderTotal = 0;
    
    // Zera os IDs por segurança
    for (int i = 0; i < MAX_PERSONAGENS_GRUPO; i++) {
        grupo->idsPersonagens[i] = 0;
    }
}

int adicionaPersonagemGrupo(GrupoAventura *grupo, const CadastroPersonagens *cadastro, int idPersonagem) {
    if (grupo == NULL) return 0;

    // Impede adição se a capacidade máxima (6) já foi atingida[cite: 16, 23]
    if (grupo->quantidade >= MAX_PERSONAGENS_GRUPO) return 0;

    // Impede repetição verificando se o ID já existe no vetor[cite: 16, 23, 24]
    for (int i = 0; i < grupo->quantidade; i++) {
        if (grupo->idsPersonagens[i] == idPersonagem) {
            return 0; // Falha: personagem repetido
        }
    }

    /* 
     * NOTA DE INTEGRAÇÃO (Etapa 1):
     * O enunciado exige lidar com "personagem inexistente"[cite: 24].
     * Se a interface da sua Etapa 1 tiver uma função de busca (ex: buscaPersonagemPorId),
     * você deve usá-la aqui validando com o ponteiro 'cadastro'. Exemplo:
     * if (buscaPersonagemPorId(cadastro, idPersonagem) == NULL) return 0;
     */

    // Adiciona na próxima posição livre e incrementa a quantidade
    grupo->idsPersonagens[grupo->quantidade] = idPersonagem;
    grupo->quantidade++;

    return 1; // Sucesso
}

int removePersonagemGrupo(GrupoAventura *grupo, int idPersonagem) {
    if (grupo == NULL || grupo->quantidade == 0) return 0;

    int indiceRemocao = -1;

    // Localiza o índice do personagem a ser removido
    for (int i = 0; i < grupo->quantidade; i++) {
        if (grupo->idsPersonagens[i] == idPersonagem) {
            indiceRemocao = i;
            break;
        }
    }

    // Retorna falha se o personagem não estiver no grupo
    if (indiceRemocao == -1) return 0;

    // Desloca os IDs posteriores para a esquerda, mantendo o vetor contíguo
    for (int i = indiceRemocao; i < grupo->quantidade - 1; i++) {
        grupo->idsPersonagens[i] = grupo->idsPersonagens[i + 1];
    }

    // Decrementa a quantidade após o deslocamento
    grupo->quantidade--;

    return 1; // Sucesso
}