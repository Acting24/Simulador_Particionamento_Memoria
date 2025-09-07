#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_PARTICOES 10
#define MAX_PROCESSOS 20
#define TAMANHO_INSTRUCAO 50

// Estrutura para representar um processo (job)
typedef struct {
    int id;
    char instrucao[TAMANHO_INSTRUCAO];
    int tamanho;
    bool alocado;
    int particao_alocada;
} Processo;

// Estrutura para partição com tamanho fixo (estratégia original)
typedef struct {
    int id;
    int tamanho;
    bool ocupada;
    int processo_id;
} ParticaoFixa;

// Estrutura para partição com tamanho variável (desafio)
typedef struct {
    int id;
    int tamanho;
    bool ocupada;
    int processo_id;
    int fragmentacao_interna; // espaço desperdiçado dentro da partição
} ParticaoVariavel;

// Estruturas globais
ParticaoFixa particoes_fixas[MAX_PARTICOES];
ParticaoVariavel particoes_variaveis[MAX_PARTICOES];
Processo processos[MAX_PROCESSOS];
int num_particoes_fixas = 0;
int num_particoes_variaveis = 0;
int num_processos = 0;

// Protótipos das funções
void inicializar_particoes_fixas();
void inicializar_particoes_variaveis();
void inicializar_processos_exemplo();
void mostrar_estado_memoria_fixa();
void mostrar_estado_memoria_variavel();
bool alocar_processo_fixo(int processo_id);
bool alocar_processo_variavel(int processo_id);
void liberar_particao_fixa(int particao_id);
void liberar_particao_variavel(int particao_id);
void simular_particionamento_fixo();
void simular_particionamento_variavel();
void comparar_estrategias();
void menu_principal();

int main() {
    printf("=== SIMULADOR DE PARTICIONAMENTO DE MEMORIA ===\n");
    printf("Baseado na Semana 5 - Sistemas Computacionais\n\n");
    
    // Inicializar dados
    inicializar_particoes_fixas();
    inicializar_particoes_variaveis();
    inicializar_processos_exemplo();
    
    menu_principal();
    
    return 0;
}

void inicializar_particoes_fixas() {
    // Partições de tamanho fixo (como na videoaula original)
    int tamanhos_fixos[] = {100, 100, 100, 200, 200, 300};
    num_particoes_fixas = sizeof(tamanhos_fixos) / sizeof(tamanhos_fixos[0]);
    
    for (int i = 0; i < num_particoes_fixas; i++) {
        particoes_fixas[i].id = i + 1;
        particoes_fixas[i].tamanho = tamanhos_fixos[i];
        particoes_fixas[i].ocupada = false;
        particoes_fixas[i].processo_id = -1;
    }
    
    printf("Particoes fixas inicializadas: %d particoes\n", num_particoes_fixas);
}

void inicializar_particoes_variaveis() {
    // Partições de tamanhos variáveis (desafio)
    int tamanhos_variaveis[] = {50, 80, 120, 150, 180, 250, 300, 400};
    num_particoes_variaveis = sizeof(tamanhos_variaveis) / sizeof(tamanhos_variaveis[0]);
    
    for (int i = 0; i < num_particoes_variaveis; i++) {
        particoes_variaveis[i].id = i + 1;
        particoes_variaveis[i].tamanho = tamanhos_variaveis[i];
        particoes_variaveis[i].ocupada = false;
        particoes_variaveis[i].processo_id = -1;
        particoes_variaveis[i].fragmentacao_interna = 0;
    }
    
    printf("Particoes variaveis inicializadas: %d particoes\n", num_particoes_variaveis);
}

void inicializar_processos_exemplo() {
    // Processos de exemplo com diferentes tamanhos
    char instrucoes[][TAMANHO_INSTRUCAO] = {
        "LOAD A, 100",
        "ADD A, B",
        "STORE A, MEM[200]",
        "JUMP 150",
        "MULT A, 5",
        "SUB A, C",
        "CALL FUNCTION_X",
        "RETURN"
    };
    
    int tamanhos[] = {45, 75, 95, 110, 140, 170, 220, 280};
    num_processos = sizeof(tamanhos) / sizeof(tamanhos[0]);
    
    for (int i = 0; i < num_processos; i++) {
        processos[i].id = i + 1;
        strcpy(processos[i].instrucao, instrucoes[i]);
        processos[i].tamanho = tamanhos[i];
        processos[i].alocado = false;
        processos[i].particao_alocada = -1;
    }
    
    printf("Processos inicializados: %d processos\n\n", num_processos);
}

void mostrar_estado_memoria_fixa() {
    printf("\n=== ESTADO DA MEMORIA - PARTICOES FIXAS ===\n");
    printf("ID\tTamanho\tStatus\t\tProcesso\n");
    printf("--\t-------\t------\t\t--------\n");
    
    for (int i = 0; i < num_particoes_fixas; i++) {
        printf("%d\t%d\t%s\t\t", 
               particoes_fixas[i].id, 
               particoes_fixas[i].tamanho,
               particoes_fixas[i].ocupada ? "OCUPADA" : "LIVRE");
        
        if (particoes_fixas[i].ocupada) {
            printf("P%d", particoes_fixas[i].processo_id);
        } else {
            printf("-");
        }
        printf("\n");
    }
    printf("\n");
}

void mostrar_estado_memoria_variavel() {
    printf("\n=== ESTADO DA MEMORIA - PARTICOES VARIAVEIS ===\n");
    printf("ID\tTamanho\tStatus\t\tProcesso\tFrag.Int.\n");
    printf("--\t-------\t------\t\t--------\t---------\n");
    
    for (int i = 0; i < num_particoes_variaveis; i++) {
        printf("%d\t%d\t%s\t\t", 
               particoes_variaveis[i].id, 
               particoes_variaveis[i].tamanho,
               particoes_variaveis[i].ocupada ? "OCUPADA" : "LIVRE");
        
        if (particoes_variaveis[i].ocupada) {
            printf("P%d\t\t%d", 
                   particoes_variaveis[i].processo_id,
                   particoes_variaveis[i].fragmentacao_interna);
        } else {
            printf("-\t\t-");
        }
        printf("\n");
    }
    printf("\n");
}

bool alocar_processo_fixo(int processo_id) {
    int indice_processo = processo_id - 1;
    
    if (processos[indice_processo].alocado) {
        printf("Processo P%d ja esta alocado!\n", processo_id);
        return false;
    }
    
    // Procura primeira partição livre que caiba o processo (First Fit)
    for (int i = 0; i < num_particoes_fixas; i++) {
        if (!particoes_fixas[i].ocupada && 
            particoes_fixas[i].tamanho >= processos[indice_processo].tamanho) {
            
            // Aloca o processo na partição
            particoes_fixas[i].ocupada = true;
            particoes_fixas[i].processo_id = processo_id;
            processos[indice_processo].alocado = true;
            processos[indice_processo].particao_alocada = i + 1;
            
            int fragmentacao = particoes_fixas[i].tamanho - processos[indice_processo].tamanho;
            
            printf("Processo P%d (tamanho %d) alocado na particao %d (tamanho %d)\n", 
                   processo_id, processos[indice_processo].tamanho,
                   i + 1, particoes_fixas[i].tamanho);
            printf("Fragmentacao interna: %d\n", fragmentacao);
            
            return true;
        }
    }
    
    printf("Nao foi possivel alocar processo P%d (tamanho %d) - sem espaco!\n", 
           processo_id, processos[indice_processo].tamanho);
    return false;
}

bool alocar_processo_variavel(int processo_id) {
    int indice_processo = processo_id - 1;
    
    if (processos[indice_processo].alocado) {
        printf("Processo P%d ja esta alocado!\n", processo_id);
        return false;
    }
    
    int melhor_particao = -1;
    int menor_desperdicio = 999999;
    
    // Algoritmo Best Fit: procura a menor partição que caiba o processo
    for (int i = 0; i < num_particoes_variaveis; i++) {
        if (!particoes_variaveis[i].ocupada && 
            particoes_variaveis[i].tamanho >= processos[indice_processo].tamanho) {
            
            int desperdicio = particoes_variaveis[i].tamanho - processos[indice_processo].tamanho;
            
            if (desperdicio < menor_desperdicio) {
                menor_desperdicio = desperdicio;
                melhor_particao = i;
            }
        }
    }
    
    if (melhor_particao != -1) {
        // Aloca o processo na melhor partição encontrada
        particoes_variaveis[melhor_particao].ocupada = true;
        particoes_variaveis[melhor_particao].processo_id = processo_id;
        particoes_variaveis[melhor_particao].fragmentacao_interna = menor_desperdicio;
        processos[indice_processo].alocado = true;
        processos[indice_processo].particao_alocada = melhor_particao + 1;
        
        printf("Processo P%d (tamanho %d) alocado na particao %d (tamanho %d) - Best Fit\n", 
               processo_id, processos[indice_processo].tamanho,
               melhor_particao + 1, particoes_variaveis[melhor_particao].tamanho);
        printf("Fragmentacao interna: %d\n", menor_desperdicio);
        
        return true;
    }
    
    printf("Nao foi possivel alocar processo P%d (tamanho %d) - sem espaco adequado!\n", 
           processo_id, processos[indice_processo].tamanho);
    return false;
}

void liberar_particao_fixa(int particao_id) {
    int indice = particao_id - 1;
    
    if (indice >= 0 && indice < num_particoes_fixas && particoes_fixas[indice].ocupada) {
        int processo_liberado = particoes_fixas[indice].processo_id;
        
        particoes_fixas[indice].ocupada = false;
        particoes_fixas[indice].processo_id = -1;
        processos[processo_liberado - 1].alocado = false;
        processos[processo_liberado - 1].particao_alocada = -1;
        
        printf("Particao fixa %d liberada (processo P%d removido)\n", 
               particao_id, processo_liberado);
    } else {
        printf("Particao fixa %d nao esta ocupada ou nao existe!\n", particao_id);
    }
}

void liberar_particao_variavel(int particao_id) {
    int indice = particao_id - 1;
    
    if (indice >= 0 && indice < num_particoes_variaveis && particoes_variaveis[indice].ocupada) {
        int processo_liberado = particoes_variaveis[indice].processo_id;
        
        particoes_variaveis[indice].ocupada = false;
        particoes_variaveis[indice].processo_id = -1;
        particoes_variaveis[indice].fragmentacao_interna = 0;
        processos[processo_liberado - 1].alocado = false;
        processos[processo_liberado - 1].particao_alocada = -1;
        
        printf("Particao variavel %d liberada (processo P%d removido)\n", 
               particao_id, processo_liberado);
    } else {
        printf("Particao variavel %d nao esta ocupada ou nao existe!\n", particao_id);
    }
}

void simular_particionamento_fixo() {
    printf("\n=== SIMULACAO: PARTICIONAMENTO FIXO ===\n");
    
    // Resetar estado
    for (int i = 0; i < num_particoes_fixas; i++) {
        particoes_fixas[i].ocupada = false;
        particoes_fixas[i].processo_id = -1;
    }
    for (int i = 0; i < num_processos; i++) {
        processos[i].alocado = false;
        processos[i].particao_alocada = -1;
    }
    
    mostrar_estado_memoria_fixa();
    
    // Tentar alocar todos os processos
    printf("Tentando alocar todos os processos...\n\n");
    int processos_alocados = 0;
    int fragmentacao_total = 0;
    
    for (int i = 0; i < num_processos; i++) {
        printf("--- Alocando processo P%d ---\n", i + 1);
        if (alocar_processo_fixo(i + 1)) {
            processos_alocados++;
            // Calcular fragmentação
            int indice_particao = processos[i].particao_alocada - 1;
            fragmentacao_total += particoes_fixas[indice_particao].tamanho - processos[i].tamanho;
        }
        printf("\n");
    }
    
    mostrar_estado_memoria_fixa();
    
    printf("RESULTADO PARTICIONAMENTO FIXO:\n");
    printf("Processos alocados: %d/%d\n", processos_alocados, num_processos);
    printf("Fragmentacao interna total: %d\n", fragmentacao_total);
    printf("Taxa de utilizacao: %.2f%%\n", (float)processos_alocados / num_processos * 100);
}

void simular_particionamento_variavel() {
    printf("\n=== SIMULACAO: PARTICIONAMENTO VARIAVEL ===\n");
    
    // Resetar estado
    for (int i = 0; i < num_particoes_variaveis; i++) {
        particoes_variaveis[i].ocupada = false;
        particoes_variaveis[i].processo_id = -1;
        particoes_variaveis[i].fragmentacao_interna = 0;
    }
    for (int i = 0; i < num_processos; i++) {
        processos[i].alocado = false;
        processos[i].particao_alocada = -1;
    }
    
    mostrar_estado_memoria_variavel();
    
    // Tentar alocar todos os processos
    printf("Tentando alocar todos os processos (Best Fit)...\n\n");
    int processos_alocados = 0;
    int fragmentacao_total = 0;
    
    for (int i = 0; i < num_processos; i++) {
        printf("--- Alocando processo P%d ---\n", i + 1);
        if (alocar_processo_variavel(i + 1)) {
            processos_alocados++;
            // Somar fragmentação
            int indice_particao = processos[i].particao_alocada - 1;
            fragmentacao_total += particoes_variaveis[indice_particao].fragmentacao_interna;
        }
        printf("\n");
    }
    
    mostrar_estado_memoria_variavel();
    
    printf("RESULTADO PARTICIONAMENTO VARIAVEL:\n");
    printf("Processos alocados: %d/%d\n", processos_alocados, num_processos);
    printf("Fragmentacao interna total: %d\n", fragmentacao_total);
    printf("Taxa de utilizacao: %.2f%%\n", (float)processos_alocados / num_processos * 100);
}

void comparar_estrategias() {
    printf("\n=== COMPARACAO DAS ESTRATEGIAS ===\n");
    
    // Simular ambas as estratégias e coletar estatísticas
    printf("Executando simulacao completa...\n\n");
    
    // Estratégia 1: Particionamento Fixo
    simular_particionamento_fixo();
    
    printf("\n==================================================\n");
    
    // Estratégia 2: Particionamento Variável
    simular_particionamento_variavel();
    
    printf("\n==================================================\n");
    printf("ANALISE COMPARATIVA:\n");
    printf("- Particionamento Fixo: Implementacao simples, mas pode ter alta fragmentacao\n");
    printf("- Particionamento Variavel: Melhor aproveitamento da memoria com Best Fit\n");
    printf("- A estrategia variavel tende a reduzir a fragmentacao interna\n");
    printf("- Ambas as estrategias podem sofrer de fragmentacao externa\n");
}

void menu_principal() {
    int opcao;
    
    do {
        printf("\n=== MENU PRINCIPAL ===\n");
        printf("1. Simular Particionamento Fixo\n");
        printf("2. Simular Particionamento Variavel\n");
        printf("3. Comparar Ambas as Estrategias\n");
        printf("4. Mostrar Estado Atual da Memoria\n");
        printf("5. Reinicializar Sistema\n");
        printf("0. Sair\n");
        printf("Escolha uma opcao: ");
        
        scanf("%d", &opcao);
        
        switch (opcao) {
            case 1:
                simular_particionamento_fixo();
                break;
            case 2:
                simular_particionamento_variavel();
                break;
            case 3:
                comparar_estrategias();
                break;
            case 4:
                mostrar_estado_memoria_fixa();
                mostrar_estado_memoria_variavel();
                break;
            case 5:
                inicializar_particoes_fixas();
                inicializar_particoes_variaveis();
                inicializar_processos_exemplo();
                printf("Sistema reinicializado!\n");
                break;
            case 0:
                printf("Encerrando simulador...\n");
                break;
            default:
                printf("Opcao invalida! Tente novamente.\n");
        }
    } while (opcao != 0);
}
