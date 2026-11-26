#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "bestiario.h"
#include "personagem.h"
#include "grupo.h"
#include "encontro.h"

static void cadastraPersonagensDemonstracao(CadastroPersonagens *cadastro) {
    const Personagem personagens[] = {
        {
            .id = 1,
            .nome = "Bruna Marteloferro",
            .raca = ANAO,
            .classe = GUERREIRO,
            .nivel = 4,
            .vidaMaxima = 42,
            .hp = 42,
            .ataque = 12,
            .defesa = 16,
            .iniciativa = 1,
            .poder = 35
        },
        {
            .id = 2,
            .nome = "Liriel Ventoclaro",
            .raca = ELFO,
            .classe = MAGO,
            .nivel = 4,
            .vidaMaxima = 24,
            .hp = 24,
            .ataque = 5,
            .defesa = 11,
            .iniciativa = 4,
            .poder = 45
        },
        {
            .id = 3,
            .nome = "Caio Valeverde",
            .raca = HUMANO,
            .classe = CLERIGO,
            .nivel = 4,
            .vidaMaxima = 34,
            .hp = 34,
            .ataque = 9,
            .defesa = 14,
            .iniciativa = 2,
            .poder = 40
        }
    };

    for (size_t i = 0; i < sizeof(personagens) / sizeof(personagens[0]); i++) {
        Estado estado = cadastrarPersonagem(cadastro, personagens[i]);
        if (estado != SUCESSO) {
            fprintf(stderr, "Erro ao cadastrar personagem de demonstracao (ID %d, estado %d).\n",
                    personagens[i].id, estado);
        }
    }
}

static void limpaBufferEntrada(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

static int lerInteiro(const char *prompt, int *valor) {
    printf("%s", prompt);
    if (scanf("%d", valor) != 1) {
        limpaBufferEntrada();
        printf("Entrada invalida.\n");
        return 0;
    }
    limpaBufferEntrada();
    return 1;
}

static void exibeMenu(void) {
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

static void configuraContexto(ContextoEncontro *contexto) {
    int escolha = 0;

    printf("\nTerrenos disponiveis:\n");
    for (int i = 0; i < MAX_TERRENOS; i++) {
        printf("  %d - %s\n", i, terrenoParaTexto((Terreno)i));
    }
    if (lerInteiro("Escolha o terreno: ", &escolha)) {
        if (escolha >= 0 && escolha < MAX_TERRENOS) {
            contexto->terreno = (Terreno)escolha;
        } else {
            printf("Terreno invalido. Mantendo o anterior.\n");
        }
    }

    printf("\nPeriodos disponiveis:\n");
    printf("  0 - Dia\n");
    printf("  1 - Noite\n");
    if (lerInteiro("Escolha o periodo: ", &escolha)) {
        if (escolha == PERIODO_DIA || escolha == PERIODO_NOITE) {
            contexto->periodo = (Periodo)escolha;
        } else {
            printf("Periodo invalido. Mantendo o anterior.\n");
        }
    }

    printf("\nDificuldades disponiveis:\n");
    printf("  0 - Facil\n");
    printf("  1 - Media\n");
    printf("  2 - Dificil\n");
    if (lerInteiro("Escolha a dificuldade: ", &escolha)) {
        if (escolha == FACIL || escolha == MEDIA || escolha == DIFICIL) {
            contexto->dificuldade = (Dificuldade)escolha;
        } else {
            printf("Dificuldade invalida. Mantendo a anterior.\n");
        }
    }
}

static void gerenciaGrupoMenu(GrupoAventura *grupo, const CadastroPersonagens *cadastro) {
    int acao = 0;
    int idPersonagem = 0;

    printf("\nPersonagens cadastrados:\n");
    listarPersonagens(cadastro);

    printf("\n1 - Adicionar personagem ao grupo\n");
    printf("2 - Remover personagem do grupo\n");
    if (!lerInteiro("Escolha a acao: ", &acao)) {
        return;
    }

    if (acao == 1) {
        if (!lerInteiro("Informe o ID do personagem para adicionar: ", &idPersonagem)) {
            return;
        }
        if (adicionaPersonagemGrupo(grupo, cadastro, idPersonagem)) {
            printf("Personagem adicionado ao grupo com sucesso.\n");
        } else {
            printf("Nao foi possivel adicionar o personagem (ID inexistente, duplicado ou grupo cheio).\n");
        }
    } else if (acao == 2) {
        if (!lerInteiro("Informe o ID do personagem para remover: ", &idPersonagem)) {
            return;
        }
        if (removePersonagemGrupo(grupo, idPersonagem)) {
            calculaPoderGrupo(grupo, cadastro);
            printf("Personagem removido do grupo com sucesso.\n");
        } else {
            printf("Personagem nao encontrado no grupo.\n");
        }
    } else {
        printf("Acao invalida.\n");
    }
}

int main(void) {
    int opcao = -1;

    CadastroPersonagens cadastro;
    Bestiario bestiario;
    GrupoAventura grupo;
    ContextoEncontro contexto;
    ConjuntoPropostas propostas;

    srand((unsigned int)time(NULL));

    inicializarCadastro(&cadastro);
    cadastraPersonagensDemonstracao(&cadastro);
    inicializaBestiario(&bestiario);
    inicializaGrupo(&grupo);

    contexto.terreno = FLORESTA;
    contexto.periodo = PERIODO_DIA;
    contexto.dificuldade = MEDIA;

    propostas.quantidade = 0;
    propostas.indiceEscolhido = -1;

    if (!carregaBestiario(&bestiario, "bestiario.txt")) {
        fprintf(stderr,
                "Erro: nao foi possivel carregar monstros de bestiario.txt. "
                "Execute o programa no diretorio do projeto e verifique o arquivo.\n");
        return EXIT_FAILURE;
    }
    printf("Bestiario carregado: %d monstros.\n", bestiario.quantidade);

    do {
        exibeMenu();

        if (scanf("%d", &opcao) != 1) {
            int caractere;
            while ((caractere = getchar()) != '\n' && caractere != EOF) {
            }
            if (caractere == EOF) {
                break;
            }
            printf("Entrada invalida. Digite um numero entre 0 e 7.\n");
            continue;
        }
        limpaBufferEntrada();

        switch (opcao) {
            case 0:
                printf("Encerrando o gerador de encontros.\n");
                break;

            case 1:
                printf("\n-- Selecionar personagens do grupo --\n");
                gerenciaGrupoMenu(&grupo, &cadastro);
                break;

            case 2:
                printf("\n-- Informar terreno, periodo e dificuldade --\n");
                configuraContexto(&contexto);
                break;

            case 3:
                printf("\n-- Exibir grupo e poder total --\n");
                calculaPoderGrupo(&grupo, &cadastro);
                exibeGrupo(&grupo, &cadastro);
                break;

            case 4: {
                printf("\n-- Exibir monstros elegiveis --\n");
                ListaCandidatos candidatos;
                int total = filtraCandidatos(&bestiario, &contexto, &candidatos);
                const char *textoPeriodo = "Noite";
                if (contexto.periodo == PERIODO_DIA) {
                    textoPeriodo = "Dia";
                }
                printf("Candidatos encontrados (%s | %s): %d\n",
                       terrenoParaTexto(contexto.terreno),
                       textoPeriodo,
                       total);
                for (int i = 0; i < candidatos.quantidade; i++) {
                    const Monstro *m = candidatos.itens[i];
                    if (m != NULL) {
                        printf("  [%d] %s | Freq: %s | Poder contextual: %d\n",
                               m->id,
                               m->nome,
                               frequenciaParaTexto(m->frequencia),
                               poderIndividualContextual(m, &contexto));
                    }
                }
                break;
            }

            case 5: {
                printf("\n-- Gerar tres propostas --\n");
                calculaPoderGrupo(&grupo, &cadastro);
                int geradas = geraPropostas(&bestiario, &grupo, &contexto, &propostas);

                if (geradas <= 0) {
                    printf("Nao foi possivel gerar propostas com o grupo e contexto atuais.\n");
                } else {
                    int minPoder = 0;
                    int maxPoder = 0;
                    calculaFaixaDificuldade(grupo.poderTotal, contexto.dificuldade, &minPoder, &maxPoder);
                    printf("Faixa de poder alvo: %d a %d (Poder do grupo: %d)\n",
                           minPoder, maxPoder, grupo.poderTotal);

                    for (int i = 0; i < propostas.quantidade; i++) {
                        printf("\n>>> Proposta %d <<<\n", i + 1);
                        exibeEncontro(&propostas.propostas[i], &bestiario);
                    }
                }
                break;
            }

            case 6: {
                printf("\n-- Escolher proposta do Mestre --\n");
                if (propostas.quantidade <= 0) {
                    printf("Nenhuma proposta gerada ainda. Use a opcao 5 primeiro.\n");
                } else {
                    int escolha = 0;
                    printf("Propostas disponiveis: 1 a %d\n", propostas.quantidade);
                    if (lerInteiro("Digite o numero da proposta escolhida: ", &escolha)) {
                        int idx = escolha - 1;
                        if (escolheProposta(&propostas, idx)) {
                            printf("Proposta %d selecionada como encontro oficial.\n", escolha);
                        } else {
                            printf("Numero de proposta invalido.\n");
                        }
                    }
                }
                break;
            }

            case 7:
                printf("\n-- Exibir encontro escolhido --\n");
                if (propostas.indiceEscolhido < 0 || propostas.indiceEscolhido >= propostas.quantidade) {
                    printf("Nenhuma proposta foi escolhida ainda. Use a opcao 6.\n");
                } else {
                    exibeEncontro(&propostas.propostas[propostas.indiceEscolhido], &bestiario);
                }
                break;

            default:
                printf("Opcao invalida. Digite um numero entre 0 e 7.\n");
                break;
        }
    } while (opcao != 0);

    return 0;
}