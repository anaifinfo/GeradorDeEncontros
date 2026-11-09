#ifndef GRUPO_H
#define GRUPO_H

#define MAX_PERSONAGENS_GRUPO 6

// Declaração opaca para o compilador reconhecer o tipo que virá da Etapa 1
typedef struct CadastroPersonagens CadastroPersonagens;

typedef struct {
    int idsPersonagens[MAX_PERSONAGENS_GRUPO];
    int quantidade;
    int poderTotal;
} GrupoAventura;

// Protótipos obrigatórios
void inicializaGrupo(GrupoAventura *grupo);
int adicionaPersonagemGrupo(GrupoAventura *grupo, const CadastroPersonagens *cadastro, int idPersonagem);
int removePersonagemGrupo(GrupoAventura *grupo, int idPersonagem);
int calculaPoderGrupo(GrupoAventura *grupo, const CadastroPersonagens *cadastro);
void exibeGrupo(const GrupoAventura *grupo, const CadastroPersonagens *cadastro);

#endif // GRUPO_H