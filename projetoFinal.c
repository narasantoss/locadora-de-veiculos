#include <stdio.h>
#include <string.h>

#define MAX_VEICULOS 100
#define MAX_CLIENTES 100
#define MAX_LOCACOES 100

// ---------- STRUCTS E VETORES GLOBAIS ----------

struct Veiculo {
    char placa[10];
    char modelo[30];
    char marca[30];
    int ano;
    float valorDiaria;
    int status; // 1 = disponivel, 0 = alugado
};

struct Cliente {
    char nome[50];
    char cnh[15];
    char telefone[15];
};

struct Locacao {
    char placa[10];
    char cnh[15];
    int dias;
    float valorTotal;
    int ativa; // 1 = ativa, 0 = encerrada
};

struct Veiculo veiculos[MAX_VEICULOS];
int totalVeiculos = 0;

struct Cliente clientes[MAX_CLIENTES];
int totalClientes = 0;

struct Locacao locacoes[MAX_LOCACOES];
int totalLocacoes = 0;

void salvarDados() {
    FILE *f;

    f = fopen("veiculos.dat", "wb");
    if (f != NULL) {

        fwrite(&totalVeiculos, sizeof(int), 1, f);

        fwrite(veiculos, sizeof(struct Veiculo),
               totalVeiculos, f);

        fclose(f);
    }


    f = fopen("clientes.dat", "wb");
    if (f != NULL) {

        fwrite(&totalClientes, sizeof(int), 1, f);

        fwrite(clientes, sizeof(struct Cliente),
               totalClientes, f);

        fclose(f);
    }


    f = fopen("locacoes.dat", "wb");
    if (f != NULL) {

        fwrite(&totalLocacoes, sizeof(int), 1, f);

        fwrite(locacoes, sizeof(struct Locacao),
               totalLocacoes, f);

        fclose(f);
    }


    f = fopen("registro_sistema.txt", "a");
    if (f != NULL) {

        fprintf(f, "Dados salvos com sucesso!\n");
        fprintf(f, "Veiculos: %d\n", totalVeiculos);
        fprintf(f, "Clientes: %d\n", totalClientes);
        fprintf(f, "Locacoes: %d\n\n", totalLocacoes);

        fclose(f);
    }
}


// ---------- CARREGAR DADOS DOS ARQUIVO ---------- //

void carregarDados() {
    FILE *f;
    int quantidade;
    int lidos;


    f = fopen("veiculos.dat", "rb");
    if (f != NULL) {

        fseek(f, 0, SEEK_SET);

        if (fread(&quantidade, sizeof(int), 1, f) == 1) {

            if (quantidade >= 0 &&
                quantidade <= MAX_VEICULOS) {

                totalVeiculos = 0;
                lidos = 0;

                while (!feof(f) && lidos < quantidade) {

                    if (fread(&veiculos[lidos],
                        sizeof(struct Veiculo), 1, f) != 1) {
                        break;
                    }

                    lidos++;
                }

                totalVeiculos = lidos;
            }
        }

        fclose(f);
    }


    f = fopen("clientes.dat", "rb");
    if (f != NULL) {

        fseek(f, 0, SEEK_SET);

        if (fread(&quantidade, sizeof(int), 1, f) == 1) {

            if (quantidade >= 0 &&
                quantidade <= MAX_CLIENTES) {

                totalClientes = 0;
                lidos = 0;

                while (!feof(f) && lidos < quantidade) {

                    if (fread(&clientes[lidos],
                        sizeof(struct Cliente), 1, f) != 1) {
                        break;
                    }

                    lidos++;
                }

                totalClientes = lidos;
            }
        }

        fclose(f);
    }


    f = fopen("locacoes.dat", "rb");
    if (f != NULL) {

        fseek(f, 0, SEEK_SET);

        if (fread(&quantidade, sizeof(int), 1, f) == 1) {

            if (quantidade >= 0 &&
                quantidade <= MAX_LOCACOES) {

                totalLocacoes = 0;
                lidos = 0;

                while (!feof(f) && lidos < quantidade) {

                    if (fread(&locacoes[lidos],
                        sizeof(struct Locacao), 1, f) != 1) {
                        break;
                    }

                    lidos++;
                }

                totalLocacoes = lidos;
            }
        }

        fclose(f);
    }

    printf("\nDados carregados com sucesso!\n");
}
// ---------- MODULO 1: VEICULOS ----------

// procura o veiculo pela placa e devolve a posicao ou -1
int buscarVeiculo(char placa[]) {
    int i;
    for (i = 0; i < totalVeiculos; i++) {
        if (strcmp(veiculos[i].placa, placa) == 0) {
            return i;
        }
    }
    return -1;
}

void cadastrarVeiculo() {
    struct Veiculo novo;

    if (totalVeiculos >= MAX_VEICULOS) {
        printf("Limite de veiculos atingido!\n");
        return;
    }

    printf("Placa: ");
    scanf("%9s", novo.placa);

    if (buscarVeiculo(novo.placa) != -1) {
        printf("Placa ja cadastrada!\n");
        return;
    }

    printf("Marca: ");
    scanf(" %29[^\n]", novo.marca);
    printf("Modelo: ");
    scanf(" %29[^\n]", novo.modelo);
    printf("Ano: ");
    scanf("%d", &novo.ano);
    printf("Valor da diaria: ");
    scanf("%f", &novo.valorDiaria);

    novo.status = 1; // comeca disponivel

    veiculos[totalVeiculos] = novo;
    totalVeiculos++;
    salvarDados();
    printf("Veiculo cadastrado!\n");
}

void listarVeiculos() {
    int i;

    if (totalVeiculos == 0) {
        printf("Nenhum veiculo cadastrado.\n");
        return;
    }

    printf("\n--- VEICULOS ---\n");
    for (i = 0; i < totalVeiculos; i++) {
        printf("%d) %s | %s %s (%d) | R$ %.2f/dia | ", i + 1,
               veiculos[i].placa, veiculos[i].marca, veiculos[i].modelo,
               veiculos[i].ano, veiculos[i].valorDiaria);

        if (veiculos[i].status == 1) {
            printf("Disponivel\n");
        } else {
            printf("Alugado\n");
        }
    }
}

void consultarVeiculo() {
    char placa[10];
    int pos;

    printf("Digite a placa: ");
    scanf("%9s", placa);

    pos = buscarVeiculo(placa);

    if (pos == -1) {
        printf("Veiculo nao encontrado.\n");
    } else {
        printf("Placa: %s\n", veiculos[pos].placa);
        printf("Marca/Modelo: %s %s\n", veiculos[pos].marca, veiculos[pos].modelo);
        printf("Ano: %d\n", veiculos[pos].ano);
        printf("Diaria: R$ %.2f\n", veiculos[pos].valorDiaria);
        printf("Status: %s\n", veiculos[pos].status == 1 ? "Disponivel" : "Alugado");
    }
}

void menuVeiculos() {
    int opcao;

    do {
        printf("\n=== VEICULOS ===\n");
        printf("1 - Cadastrar veiculo\n");
        printf("2 - Listar veiculos\n");
        printf("3 - Buscar veiculo por placa\n");
        printf("0 - Voltar\n");
        printf("Opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1: cadastrarVeiculo(); break;
            case 2: listarVeiculos(); break;
            case 3: consultarVeiculo(); break;
            case 0: printf("Voltando...\n"); break;
            default: printf("Opcao invalida!\n");
        }
    } while (opcao != 0);
}

// ---------- MODULO 2: CLIENTES E RELATORIOS ----------

// procura o cliente pela CNH e devolve a posicao ou -1
int buscarCliente(char cnh[]) {
    int i;
    for (i = 0; i < totalClientes; i++) {
        if (strcmp(clientes[i].cnh, cnh) == 0) {
            return i;
        }
    }
    return -1;
}

// recebe o endereco do cliente (ponteiro) e preenche os dados
void lerCliente(struct Cliente *c) {
    printf("Nome: ");
    scanf(" %49[^\n]", c->nome);
    printf("CNH: ");
    scanf("%14s", c->cnh);
    printf("Telefone: ");
    scanf("%14s", c->telefone);
}

void cadastrarCliente() {
    struct Cliente novo;

    if (totalClientes >= MAX_CLIENTES) {
        printf("Limite de clientes atingido!\n");
        return;
    }

    lerCliente(&novo);

    if (buscarCliente(novo.cnh) != -1) {
        printf("CNH ja cadastrada!\n");
        return;
    }

    clientes[totalClientes] = novo;
    totalClientes++;
    salvarDados();
    printf("Cliente cadastrado!\n");
}

void listarClientes() {
    int i;

    if (totalClientes == 0) {
        printf("Nenhum cliente cadastrado.\n");
        return;
    }

    printf("\n--- CLIENTES ---\n");
    for (i = 0; i < totalClientes; i++) {
        printf("%d) %s | CNH: %s | Tel: %s\n", i + 1,
               clientes[i].nome, clientes[i].cnh, clientes[i].telefone);
    }
}

void consultarCliente() {
    char cnh[15];
    int pos;

    printf("Digite a CNH: ");
    scanf("%s", cnh);

    pos = buscarCliente(cnh);

    if (pos == -1) {
        printf("Cliente nao encontrado.\n");
    } else {
        printf("Nome: %s\n", clientes[pos].nome);
        printf("CNH: %s\n", clientes[pos].cnh);
        printf("Telefone: %s\n", clientes[pos].telefone);
    }
}

void relatorioVeiculosDisponiveis() {
    int i;
    int achou = 0;

    printf("\n--- VEICULOS DISPONIVEIS ---\n");
    for (i = 0; i < totalVeiculos; i++) {
        if (veiculos[i].status == 1) {
            printf("%s | %s %s | %d | R$ %.2f por dia\n",
                   veiculos[i].placa,
                   veiculos[i].marca,
                   veiculos[i].modelo,
                   veiculos[i].ano,
                   veiculos[i].valorDiaria);
            achou = 1;
        }
    }

    if (achou == 0) {
        printf("Nenhum veiculo disponivel.\n");
    }
}

void relatorioLocacoesAtivas() {
    int i, pos;
    int achou = 0;

    printf("\n--- LOCACOES ATIVAS ---\n");
    for (i = 0; i < totalLocacoes; i++) {
        if (locacoes[i].ativa == 1) {
            pos = buscarCliente(locacoes[i].cnh);

            printf("Placa: %s | ", locacoes[i].placa);
            if (pos != -1) {
                printf("Cliente: %s | ", clientes[pos].nome);
            } else {
                printf("Cliente: nao encontrado | ");
            }
            printf("Dias: %d | Total: R$ %.2f\n",
                   locacoes[i].dias, locacoes[i].valorTotal);
            achou = 1;
        }
    }

    if (achou == 0) {
        printf("Nenhuma locacao ativa.\n");
    }
}

void menuClientes() {
    int opcao;

    do {
        printf("\n=== CLIENTES E RELATORIOS ===\n");
        printf("1 - Cadastrar cliente\n");
        printf("2 - Listar clientes\n");
        printf("3 - Buscar cliente por CNH\n");
        printf("4 - Veiculos disponiveis\n");
        printf("5 - Locacoes ativas\n");
        printf("0 - Voltar\n");
        printf("Opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1: cadastrarCliente(); break;
            case 2: listarClientes(); break;
            case 3: consultarCliente(); break;
            case 4: relatorioVeiculosDisponiveis(); break;
            case 5: relatorioLocacoesAtivas(); break;
            case 0: printf("Voltando...\n"); break;
            default: printf("Opcao invalida!\n");
        }
    } while (opcao != 0);
}

// ---------- MODULO 3: LOCACOES ----------

void realizarLocacao() {
    struct Locacao nova;
    int posCliente, posVeiculo;

    if (totalLocacoes >= MAX_LOCACOES) {
        printf("Limite de locacoes atingido!\n");
        return;
    }

    printf("CNH do cliente: ");
    scanf("%s", nova.cnh);
    posCliente = buscarCliente(nova.cnh);

    if (posCliente == -1) {
        printf("Cliente nao encontrado! Cadastre o cliente primeiro.\n");
        return;
    }

    printf("Placa do veiculo: ");
    scanf("%s", nova.placa);
    posVeiculo = buscarVeiculo(nova.placa);

    if (posVeiculo == -1) {
        printf("Veiculo nao encontrado!\n");
        return;
    }

    if (veiculos[posVeiculo].status == 0) {
        printf("Este veiculo ja esta alugado!\n");
        return;
    }

    printf("Quantidade de dias: ");
    scanf("%d", &nova.dias);

    if (nova.dias <= 0) {
        printf("Quantidade de dias invalida!\n");
        return;
    }

    nova.valorTotal = nova.dias * veiculos[posVeiculo].valorDiaria;
    nova.ativa = 1;

    // marca o veiculo como alugado e registra a locacao
    veiculos[posVeiculo].status = 0;
    locacoes[totalLocacoes] = nova;
    totalLocacoes++;
    salvarDados();

    printf("Locacao realizada! Valor total: R$ %.2f\n", nova.valorTotal);
}

void devolverVeiculo() {
    char placa[10];
    int i, posVeiculo;
    int achou = 0;

    printf("Placa do veiculo a devolver: ");
    scanf("%9s", placa);

    for (i = 0; i < totalLocacoes; i++) {
        if (strcmp(locacoes[i].placa, placa) == 0 && locacoes[i].ativa == 1) {
            locacoes[i].ativa = 0; // encerra a locacao

            posVeiculo = buscarVeiculo(placa);
            if (posVeiculo != -1) {
                veiculos[posVeiculo].status = 1; // libera o veiculo
            }

            salvarDados();
            printf("Veiculo devolvido! Total pago: R$ %.2f\n", locacoes[i].valorTotal);
            achou = 1;
            break;
        }
    }

    if (achou == 0) {
        printf("Nenhuma locacao ativa encontrada para essa placa.\n");
    }
}

void listarLocacoes() {
    int i;

    if (totalLocacoes == 0) {
        printf("Nenhuma locacao registrada.\n");
        return;
    }

    printf("\n--- HISTORICO DE LOCACOES ---\n");
    for (i = 0; i < totalLocacoes; i++) {
        printf("%d) Placa: %s | CNH: %s | %d dias | R$ %.2f | %s\n",
               i + 1,
               locacoes[i].placa,
               locacoes[i].cnh,
               locacoes[i].dias,
               locacoes[i].valorTotal,
               locacoes[i].ativa == 1 ? "Ativa" : "Encerrada");
    }
}

void menuLocacoes() {
    int opcao;

    do {
        printf("\n=== LOCACOES ===\n");
        printf("1 - Nova locacao\n");
        printf("2 - Devolver veiculo\n");
        printf("3 - Historico de locacoes\n");
        printf("0 - Voltar\n");
        printf("Opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1: realizarLocacao(); break;
            case 2: devolverVeiculo(); break;
            case 3: listarLocacoes(); break;
            case 0: printf("Voltando...\n"); break;
            default: printf("Opcao invalida!\n");
        }
    } while (opcao != 0);
}

// ---------- MENU PRINCIPAL ----------

int main() {
    int opcao;

    carregarDados();

    do {
        printf("\n==============================\n");
        printf("     LOCADORA DE VEICULOS     \n");
        printf("==============================\n");
        printf("1 - Veiculos\n");
        printf("2 - Clientes e Relatorios\n");
        printf("3 - Locacoes\n");
        printf("0 - Sair\n");
        printf("Opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1: menuVeiculos(); break;
            case 2: menuClientes(); break;
            case 3: menuLocacoes(); break;
            case 0:
                salvarDados();
                printf("Dados salvos. Saindo...\n");
                break;
            default:
                printf("Opcao invalida!\n");
        }
    } while (opcao != 0);

    return 0;
}
