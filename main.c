#include <stdio.h>
#include <stdlib.h>

// Inclua aqui os cabeçalhos necessários das etapas anteriores e da atual
#include "bestiario.h"
#include "personagem.h"
#include "grupo.h"
#include "encontro.h"

static void exibeMenu(void)
{
    printf("\n=== Gerador de Encontros ===\n");
    printf("1 - Selecionar personagens do grupo\n");
    printf("2 - Informar terreno, periodo e dificuldade\n");
    printf("3 - Exibir grupo e poder total\n");
    printf("4 - Exibir monstros elegiveis\n");
    printf("5 - Gerar tres propostas\n");
    printf("6 - Escolher proposta do Mestre\n");
    printf("7 - Exibir encontro escolhido\n");
    printf("0 - Encerrar\n");
    printf("Escolha uma opcao: ");
}

int main(void)
{
    int opcao;

    // TODO: Inicializar o gerador de números pseudoaleatórios (srand)
    // TODO: Inicializar e carregar o CadastroPersonagens (Etapa 1)
    // TODO: Inicializar e carregar o Bestiario (Etapa 2)
    // TODO: Inicializar o GrupoAventura, ContextoEncontro e ConjuntoPropostas

    do
    {
        exibeMenu();

        if (scanf("%d", &opcao) != 1)
        {
            int caractere;
            while ((caractere = getchar()) != '\n' && caractere != EOF) {}
            if (caractere == EOF) break;
            
            printf("Entrada invalida. Digite um numero entre 0 e 7.\n");
            continue;
        }

        switch (opcao)
        {
        case 0:
            printf("Encerrando o gerador de encontros.\n");
            break;
        case 1:
            printf("\n-- Selecionar personagens do grupo --\n");
            // Lógica para adicionar ou remover IDs no GrupoAventura
            break;
        case 2:
            printf("\n-- Informar terreno, periodo e dificuldade --\n");
            // Lógica para ler e preencher a struct ContextoEncontro
            break;
        case 3:
            printf("\n-- Exibir grupo e poder total --\n");
            // Chama exibeGrupo()
            break;
        case 4:
            printf("\n-- Exibir monstros elegiveis --\n");
            // Filtra os candidatos e os exibe (finalidade didática/depuração)
            break;
        case 5:
            printf("\n-- Gerar tres propostas --\n");
            // Chama geraPropostas() e exibe o resultado
            break;
        case 6:
            printf("\n-- Escolher proposta do Mestre --\n");
            // Lê o índice e chama escolheProposta()
            break;
        case 7:
            printf("\n-- Exibir encontro escolhido --\n");
            // Chama exibeEncontro() passando a proposta selecionada
            break;
        default:
            printf("Opcao invalida. Digite um numero entre 0 e 7.\n");
            break;
        }
    } while (opcao != 0);

    return 0;
}