/* GRUPO 01 - AP3 de Lógica de Programação
    - Luis Eduardo Rodrigues
    - Maria Paula Rodrigues
    - Gysele Martins
    - Marcos Nogueira
    - Júlio César Lima

    Análise e Desenvolvimento de Sistemas - 1° Semestre
*/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_IMOVEIS 50

typedef struct {
    int codigo;
    char tipo[30];
    char endereco[100];
    float area;
    float valor_aluguel;
    int alugado;
} Imovel;

Imovel imoveis[MAX_IMOVEIS];
int totalCadastrados = 0;

void exibirMenu(void);
void cadastrarImovel(void);
void listarImoveis(void);
void marcarComoAlugado(void);
void limparBuffer(void);

int main() {
    int opcao;

    srand(time(NULL));

    printf("\n/////////////////// SISTEMA DE CADASTRO DE IMOVEIS ///////////////////\n");

    do {
        exibirMenu();

        printf("Digite uma opcao: ");
        scanf("%d", &opcao);
        limparBuffer();

        switch (opcao) {
            case 1:
                cadastrarImovel();
                break;

            case 2:
                listarImoveis();
                break;

            case 3:
                marcarComoAlugado();
                break;

            case 4:
                printf("\nSaindo do sistema....\n");
                break;

            default:
                printf("\nOpcao invalida!\n");
        }

    } while (opcao != 4);

    return 0;
}

void exibirMenu(void) {
    printf("\n---------------------------------\n");
    printf("[1] - Cadastrar Imovel\n");
    printf("[2] - Listar Imoveis\n");
    printf("[3] - Marcar Imovel como Alugado\n");
    printf("[4] - Sair\n");
    printf("---------------------------------\n");
}

void cadastrarImovel(void) {
    if (totalCadastrados >= MAX_IMOVEIS) {
        printf("\nErro: limite de cadastros atingido!\n");
        return;
    }

    Imovel *novo = &imoveis[totalCadastrados];

    printf("\n=== NOVO CADASTRO DE IMOVEL ===\n");

    novo->codigo = rand() % 900 + 100;

    printf("Digite o tipo de imovel (Casa, Apartamento, Terreno): ");
    fgets(novo->tipo, sizeof(novo->tipo), stdin);
    novo->tipo[strcspn(novo->tipo, "\n")] = '\0';

    printf("Digite o endereco completo do imovel: ");
    fgets(novo->endereco, sizeof(novo->endereco), stdin);
    novo->endereco[strcspn(novo->endereco, "\n")] = '\0';

    printf("Digite a area (m²): ");
    scanf("%f", &novo->area);
    limparBuffer();

    printf("Digite o valor do aluguel: ");
    scanf("%f", &novo->valor_aluguel);
    limparBuffer();

    novo->alugado = 0;

    totalCadastrados++;

    printf("\nImovel cadastrado com sucesso!\n");
}

void listarImoveis(void) {
    if (totalCadastrados == 0) {
        printf("\nNenhum imovel cadastrado.\n");
        return;
    }

    printf("\n=========== LISTA DE IMOVEIS ===========\n");

    for (int i = 0; i < totalCadastrados; i++) {
        printf("\nImovel %d\n", i + 1);
        printf("Codigo: %d\n", imoveis[i].codigo);
        printf("Tipo: %s\n", imoveis[i].tipo);
        printf("Endereco: %s\n", imoveis[i].endereco);
        printf("Area: %.2f m²\n", imoveis[i].area);
        printf("Valor do aluguel: R$ %.2f\n", imoveis[i].valor_aluguel);
        printf("Status: %s\n", imoveis[i].alugado ? "ALUGADO" : "DISPONIVEL");
        printf("---------------------------------\n");
    }
}

void marcarComoAlugado(void) {
    int codigo;
    int existe = 0;

    if (totalCadastrados == 0) {
        printf("\nNenhum imovel cadastrado.\n");
        return;
    }

    printf("\nDigite o codigo do imovel: ");
    scanf("%d", &codigo);
    limparBuffer();

    for (int i = 0; i < totalCadastrados; i++) {

        if (imoveis[i].codigo == codigo) {

            existe = 1;

            if (imoveis[i].alugado) {
                printf("\nERRO: Este imovel ja esta alugado!\n");
            } else {
                imoveis[i].alugado = 1;

                printf("\nImovel alugado com sucesso!\n");
                printf("Codigo: %d\n", imoveis[i].codigo);
                printf("Endereco: %s\n", imoveis[i].endereco);
            }

            break;
        }
    }

    if (!existe) {
        printf("\nNenhum imovel encontrado com esse codigo.\n");
    }
}

void limparBuffer(void) {
    int c;

    while ((c = getchar()) != '\n' && c != EOF);
}