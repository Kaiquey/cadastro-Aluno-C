#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#include <unistd.h>
#include <ctype.h>
#include <assert.h>

#define MAX 50 // const MAX=50;

typedef struct
{
    int matricula; // 4 bytes
    char nome[20]; // 1 * 20 bytes
    float nota1;   // 4 bytes
    float nota2;   // 4 bytes
    float media;   // 4 bytes
} Aluno;           // 36 bytes

Aluno turma[MAX];
int quant_al = 0;
char opcao;

/**
 *  a -> Struct Aluno
 * returns -> void
 *
 * A função calcula média aritmética das notas do aluno
 *
 */
void calcularMedia(Aluno *a)
{
    a->media = (a->nota1 + a->nota2) / 2;
}

void print_aluno(Aluno *turma, int i)
{
    printf("Índice: %d\n", i);
    printf("Matricula: %d \n", (turma + i)->matricula);
    printf("Nome: %s \n", (turma + i)->nome);
    printf("Média: %.2f \n", (turma + i)->media);
    printf("----------------------------\n");
}
void cor()
{
    int opc;
    printf("************************\n");
    printf("* 0 - Reset            *\n");
    printf("* 1 - Vermelho         *\n");
    printf("* 2 - Verde            *\n");
    printf("* 3 - Amarelo          *\n");
    printf("* 4 - Azul             *\n");
    printf("* 5 - Roxo             *\n");
    printf("* 6 - Ciano            *\n");
    printf("************************\n");
    printf("Escolha a cor: ");
    scanf("%d", &opc);
    system("clear");
    switch (opc)
    {
    case 0:
        printf("\033[0m");
        break;
    case 1:
        printf("\033[1;31m");
        break;
    case 2:
        printf("\033[1;32m");
        break;
    case 3:
        printf("\033[1;33m");
        break;
    case 4:
        printf("\033[1;34m");
        break;
    case 5:
        printf("\033[1;35m");
        break;
    case 6:
        printf("\033[1;36m");
        break;
    }
}

void menu()
{
    system("clear");
    printf("***********************************\n");
    printf("*          MENU PRINCIPAL         *\n");
    printf("***********************************\n");
    printf("*                                 *\n");
    printf("*   1 - CADASTRAR                 *\n");
    printf("*   2 - CONSULTAR                 *\n");
    printf("*   3 - ALTERAR                   *\n");
    printf("*   4 - EXCLUIR                   *\n");
    printf("*   5 - ORDENAR CRESCENTE         *\n");
    printf("*   6 - ORDENAR DECRESCENTE       *\n");
    printf("*   7 - IMPRIMIR                  *\n");
    printf("*   8 - COR DA TELA               *\n");
    printf("*   9 - FINALIZAR                 *\n");
    printf("*                                 *\n");
    printf("***********************************\n");
}

void cadastrar()
{
    char continuar;
    // Este laço possibilita que o programa possa cadastrar múltiplos alunos sem a necessidade de redigitar as funções
    for (int i = 0; i < MAX; i++)
    {

        system("clear");

        printf("Digite a matricula: ");
        scanf("%d", &(turma[i].matricula));
        // O getchar ele limpa o buffer a pula entrada do Enter.
        getchar();

        printf("Digite o nome do aluno: ");
        // É essencial o uso do fgets para que o aluno possa inserir o nome completo com espaço, o que seria inviavel utilizando scanf
        fgets(
            (turma[i].nome),
            sizeof(turma[i].nome),
            stdin);

        printf("Digite a nota 1: ");
        scanf("%f", &(turma[i].nota1));
        printf("Digite a nota 2: ");
        scanf("%f", &(turma[i].nota2));
        // Enquanto o usuário não digitar Enter (representado por \n), o getchar continuara armazenando os caracteres, parando até o Enter.
        while (getchar() != '\n')
            ;

        calcularMedia(&turma[i]);

        do
        {

            printf("\n Gostaria de continuar cadastrando? (s/n)");
            scanf(" %c", &continuar);
            while (getchar() != '\n')
                ;

            continuar = tolower(continuar); // Se a resposta for S ou N, será transformad no minúsculo
            // Essa condição não permite que a resposta seja diferente de S ou N, resultando numa falha e desconsiderando a resposta
            if (continuar != 's' && continuar != 'n')
            {
                printf("Opção inválida! Aceitamos somente 'S' ou 'N'.");
                sleep(2);
                system("clear");
            }

        } while (continuar != 's' && continuar != 'n');
        // Essa função é uma espécie de contador que contabiliza a quantidade de cadastros feitos, começando por 0 e parando até que se responda N.
        quant_al += 1;

        if (continuar == 'n')
        {
            // Leva até o menu principal.
            break;
        }
    }
}

void _print(int low, int high)
{
    // Imprime os dados dos alunos dentro de um intervalo de índices do vetor.

    for (int i = low; i < high + 1; i++)
    {
        // Evita posoções vazias do vetor.
        if ((turma + i)->matricula != 0)
        {

            print_aluno(turma, i);
        }
    }
    printf("Terminou os alunos\n");
    sleep(5);
}
// Analisa a validade de informações de cada reposta.
int auth_index(int ind)
{
    // Impede o acesso de informações fora do vetor.
    if (ind < 0 || ind > quant_al)
    {
        printf("ERROR: Indice inválido \n");
        return 1;
    }
    // Matrícula 0 indica que não há aluno cadastrado ali.
    if (turma[ind].matricula == 0)
    {
        printf("ERROR: Aluno não existente \n");
        return 1;
    }
    return 0;
}

void consultar()
{

    // Verifica se o scanf funcionou corretamente
    int flag = 0;
    int i = 0;

    do
    {

    consult:
        printf("Digite qual aluno você deseja consultar: ");
        flag = scanf("%d", &i); // vai dar certo
        while (getchar() != '\n')
            ;

        // 1 == errado, 0 == certo
    } while (flag != 1); //

    if (auth_index(i))
    {
        char a;
    error:
        printf("Deseja continuar?(s, n): ");
        flag = scanf("%c", &a);
        getchar();
        // Se a leitura falhar, volta para error
        if (flag != 1)
            goto error;
        if ('s' == a)
            // Se o usuário digitar 's', volta para pedir outro índice.
            goto consult;
        if ('n' == a)
        {
            // Se digitar 'n', volta ao menu e encerra a função.
            printf("Retornando para menu...");
            // Espera 3 segundos
            sleep(3);
            menu();
            return;
        }
        // Qualquer outra entrada inválida, repete a pergunta.
        goto error;
    };
    print_aluno(turma, i);

    sleep(3);
    char r;
    printf("Deseja continuar consultando?");
    scanf("%c", &r);
    // Converte a resposta para minúsculo caso esteja em maiúsculo
    r = tolower(r);

    // Se 's', volta para consultar outro aluno, caso contrário, volta ao menu e encerra a função.
    if (r == 's')
        goto consult;
    menu();
    return;
}

void alterar()
{
    char alter;
    _print(0, 49);

    do
    {
        printf("Deseja alterar alguma informação de aluno? (s/n)");
        scanf(" %c", &alter);

        alter = tolower(alter);

        if (alter != 's' && alter != 'n')
        {
            printf("Opção inválida! Aceitamos somente 's' ou 'n'");
        }
    } while (alter != 's' && alter != 'n');

    if (alter == 'n')
    {
        printf("Voltando ao menu...\n");
        sleep(2);
        menu();
        return;
    }

    int localiza;
    int flag;
    do
    {
        printf("Digite qual índice do aluno que você deseja alterar (0 a %d): ", MAX - 1);
        flag = scanf("%d", &localiza);
        while (getchar() != '\n')
            ;

    } while (flag != 1 || auth_index(localiza) != 0);

    printf("Novo nome: ");
    fgets(turma[localiza].nome, sizeof((turma)[localiza].nome), stdin);

    printf("Nova nota1: ");
    scanf("%f", &(turma[localiza].nota1));

    printf("Nova nota2: ");
    scanf("%f", &(turma[localiza].nota2));
    while (getchar() != '\n')
        ;

    calcularMedia(&(turma[localiza]));

    printf("\n Informações atualizadas com sucesso!\n");
}

void excluir()
{
start:
    int ind, flag = 0;

    printf("Deseja excluir qual aluno?(digite o indice): ");
    flag = scanf("%d", &ind);
    getchar();

    if (flag != 1)
        goto start;
    if (auth_index(ind))
        goto end;

    printf("Você está se referindo ao aluno: \n");
    printf("Nome: %s\n", (turma + ind)->nome);
    printf("Matricula:  %d\n", (turma + ind)->matricula);

middle:
    printf("Deseja realmente remover o aluno?\n");
    char c;
    flag = scanf("%c", &c);
    getchar();

    if (flag != 1)
        goto middle;
    if (c == 's')
    {
        (turma + ind)->nome[0] = '\0';
        *(turma + ind) = *(turma + quant_al);

        *(turma + quant_al) = (Aluno){0};
        quant_al -= 1;

        printf("Aluno removido \n");
        goto end;
    }
    if (c == 'n')
    {
    end:
        printf("Deseja excluir outro aluno?(s, n)");
        flag = scanf("%c", &c);
        getchar();
        if (flag != 1)
            goto end;
        if (c == 'n')
        {
            menu();
            return;
        }
        if (c == 's')
            goto start;
        goto end;
    }

    goto middle;
}

void _fill()
{ // Serve para evitar os erros de prenchimento referentes a estrutura
    for (int i = 0; i < MAX; i++)
    {
        *(turma + i) = (Aluno){0};
    }
}
void _fill_from(size_t low, size_t high)
{
    assert(high < MAX);
    assert(low >= 0);

    for (size_t i = low; i < high; i++)
    {
        quant_al += 1;

        *(turma + i) = (Aluno){
            .matricula = rand() % 100,
            .nome = "Carlos",
            .nota1 = 10,
            .nota2 = 10,
            .media = 10};
    }
}

int compare(const void *a, const void *b)
{
    return (((Aluno *)(a))->matricula) - (((Aluno *)(b))->matricula);
}
int uncompare(const void *a, const void *b)
{
    return (((Aluno *)(b))->matricula) - (((Aluno *)(a))->matricula);
}
void sort()
{
    qsort(turma, quant_al, sizeof(Aluno), compare);
    for (int i = 0; i < quant_al; i++)
    {
        printf("matricula: %d \n", turma[i].matricula);
        printf("------------------------\n");
    }
    sleep(5);
}
void unsort()
{
    qsort(turma, quant_al, sizeof(Aluno), uncompare);
    for (int i = 0; i < quant_al; i++)
    {
        printf("matricula: %d \n", turma[i].matricula);
        printf("------------------------\n");
    }
    sleep(5);
}

void main()
{
    setlocale(LC_ALL, "português");
    // _fill();
    // _fill_from(1, 49);
    do
    {
        menu();
        printf("Digite a opção Desejada: ");
        scanf(" %c", &opcao);
        system("clear");
        switch (opcao)
        {
        case '1':
            cadastrar();
            break;
        case '2':
            consultar();
            break;
        case '3':
            alterar();
            break;
        case '4':
            excluir();
            break;
        case '5':
            sort();
            break;

        case '6':
            unsort();
            break;
        case '7':
        handler:
            printf("Tem %d alunos, digite quantos alunos você quer listar: ", quant_al);
            int n;
            int flag = scanf("%d", &n);
            getchar();

            if (flag != 1)
                goto handler;

            _print(0, n);
            break;
        case '8':
            cor();
            break;
        case '9':
            printf("Obrigado! até logo");
            break;
        default:
            printf("Opção Inválida!");
        }

    } while (opcao != '9');
}
