#include <stdio.h>
#include <stdlib.h>

// Programa simples para mostrar os resultados esperados do simulador
int main() {
    printf("=== DEMONSTRACAO DOS RESULTADOS DO SIMULADOR ===\n\n");
    
    printf("CONFIGURACAO DO SISTEMA:\n");
    printf("========================\n");
    printf("Particoes Fixas: [100, 100, 100, 200, 200, 300] KB\n");
    printf("Particoes Variaveis: [50, 80, 120, 150, 180, 250, 300, 400] KB\n");
    printf("Processos: [45, 75, 95, 110, 140, 170, 220, 280] KB\n\n");
    
    printf("PARTICIONAMENTO FIXO (First Fit):\n");
    printf("==================================\n");
    printf("P1 (45 KB)  -> Particao 1 (100 KB) - Fragmentacao: 55 KB\n");
    printf("P2 (75 KB)  -> Particao 2 (100 KB) - Fragmentacao: 25 KB\n");
    printf("P3 (95 KB)  -> Particao 3 (100 KB) - Fragmentacao: 5 KB\n");
    printf("P4 (110 KB) -> Particao 4 (200 KB) - Fragmentacao: 90 KB\n");
    printf("P5 (140 KB) -> Particao 5 (200 KB) - Fragmentacao: 60 KB\n");
    printf("P6 (170 KB) -> Particao 6 (300 KB) - Fragmentacao: 130 KB\n");
    printf("P7 (220 KB) -> NAO ALOCADO (sem espaco)\n");
    printf("P8 (280 KB) -> NAO ALOCADO (sem espaco)\n\n");
    printf("Resultado: 6/8 processos alocados (75%%)\n");
    printf("Fragmentacao interna total: 365 KB\n\n");
    
    printf("PARTICIONAMENTO VARIAVEL (Best Fit):\n");
    printf("====================================\n");
    printf("P1 (45 KB)  -> Particao 1 (50 KB)  - Fragmentacao: 5 KB\n");
    printf("P2 (75 KB)  -> Particao 2 (80 KB)  - Fragmentacao: 5 KB\n");
    printf("P3 (95 KB)  -> Particao 3 (120 KB) - Fragmentacao: 25 KB\n");
    printf("P4 (110 KB) -> Particao 4 (150 KB) - Fragmentacao: 40 KB\n");
    printf("P5 (140 KB) -> Particao 5 (180 KB) - Fragmentacao: 40 KB\n");
    printf("P6 (170 KB) -> Particao 6 (250 KB) - Fragmentacao: 80 KB\n");
    printf("P7 (220 KB) -> Particao 7 (300 KB) - Fragmentacao: 80 KB\n");
    printf("P8 (280 KB) -> Particao 8 (400 KB) - Fragmentacao: 120 KB\n\n");
    printf("Resultado: 8/8 processos alocados (100%%)\n");
    printf("Fragmentacao interna total: 395 KB\n\n");
    
    printf("ANALISE COMPARATIVA:\n");
    printf("====================\n");
    printf("• Particionamento Fixo:\n");
    printf("  - Taxa de alocacao: 75%% (6/8 processos)\n");
    printf("  - Fragmentacao total: 365 KB\n");
    printf("  - Simplicidade: Alta\n");
    printf("  - Desperdicio de memoria: Alto\n\n");
    
    printf("• Particionamento Variavel:\n");
    printf("  - Taxa de alocacao: 100%% (8/8 processos)\n");
    printf("  - Fragmentacao total: 395 KB*\n");
    printf("  - Simplicidade: Media\n");
    printf("  - Aproveitamento: Melhor\n\n");
    
    printf("* Embora a fragmentacao total seja maior no particionamento\n");
    printf("  variavel, TODOS os processos foram alocados com sucesso,\n");
    printf("  demonstrando melhor eficiencia no uso da memoria.\n\n");
    
    printf("VANTAGENS DO PARTICIONAMENTO VARIAVEL:\n");
    printf("======================================\n");
    printf("1. Maior taxa de sucesso na alocacao\n");
    printf("2. Melhor aproveitamento dos espacos disponiveis\n");
    printf("3. Algoritmo Best Fit reduz fragmentacao por processo\n");
    printf("4. Mais flexivel para diferentes tamanhos de processo\n\n");
    
    printf("Execute o simulador_memoria.exe para ver a simulacao interativa!\n");
    
    return 0;
}
