# Simulador de Particionamento de Memória
## Semana 5 - Sistemas Computacionais

### Descrição do Projeto
Este simulador implementa duas estratégias de particionamento de memória:

1. **Particionamento Fixo (Estratégia Original)**: Partições com tamanhos fixos
2. **Particionamento Variável (Desafio)**: Partições com tamanhos variáveis usando algoritmo Best Fit

### Funcionalidades Implementadas

#### Estruturas de Dados
- **Processo**: Contém ID, instrução, tamanho, status de alocação e partição alocada
- **ParticaoFixa**: Partições com tamanho fixo (100, 100, 100, 200, 200, 300)
- **ParticaoVariavel**: Partições com tamanhos variáveis (50, 80, 120, 150, 180, 250, 300, 400)

#### Algoritmos de Alocação
- **First Fit**: Para particionamento fixo - encontra a primeira partição livre que caiba o processo
- **Best Fit**: Para particionamento variável - encontra a menor partição que caiba o processo (minimiza fragmentação)

#### Processos de Exemplo
O simulador inclui 8 processos com diferentes tamanhos:
- P1: 45 KB (LOAD A, 100)
- P2: 75 KB (ADD A, B)  
- P3: 95 KB (STORE A, MEM[200])
- P4: 110 KB (JUMP 150)
- P5: 140 KB (MULT A, 5)
- P6: 170 KB (SUB A, C)
- P7: 220 KB (CALL FUNCTION_X)
- P8: 280 KB (RETURN)

### Como Executar

1. Compile o programa:
   ```
   gcc -o simulador_memoria.exe simulador_memoria.c
   ```

2. Execute o programa:
   ```
   ./simulador_memoria.exe
   ```

3. Menu de Opções:
   - **1**: Simular apenas o Particionamento Fixo
   - **2**: Simular apenas o Particionamento Variável
   - **3**: Comparar ambas as estratégias lado a lado
   - **4**: Mostrar estado atual da memória
   - **5**: Reinicializar o sistema
   - **0**: Sair

### Resultados Esperados

#### Particionamento Fixo (First Fit)
- Implementação simples e rápida
- Pode gerar alta fragmentação interna
- Alguns processos podem não ser alocados por falta de espaço adequado

#### Particionamento Variável (Best Fit)
- Melhor aproveitamento da memória
- Reduz significativamente a fragmentação interna
- Maior complexidade computacional para encontrar a melhor partição

### Conceitos Demonstrados

1. **Fragmentação Interna**: Espaço desperdiçado dentro das partições
2. **Algoritmos de Alocação**: First Fit vs Best Fit
3. **Estruturas de Dados**: Uso de structs para representar processos e partições
4. **Gerenciamento de Memória**: Controle de alocação e liberação de espaços

### Análise Comparativa
O programa permite comparar diretamente as duas estratégias, mostrando:
- Número de processos alocados com sucesso
- Fragmentação interna total
- Taxa de utilização da memória
- Estado visual da memória

### Extensões Possíveis
- Implementar algoritmo Worst Fit
- Adicionar particionamento dinâmico
- Incluir simulação de fragmentação externa
- Implementar compactação de memória
