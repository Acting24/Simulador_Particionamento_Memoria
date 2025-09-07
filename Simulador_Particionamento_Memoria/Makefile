# Makefile para o Simulador de Particionamento de Memória
# Semana 5 - Sistemas Computacionais

# Compilador e flags
CC = gcc
CFLAGS = -Wall -Wextra -std=c99

# Nomes dos executáveis
SIMULADOR = simulador_memoria
DEMO = demonstracao

# Arquivos fonte
SRC_SIMULADOR = simulador_memoria.c
SRC_DEMO = demonstracao.c

# Regra padrão
all: $(SIMULADOR) $(DEMO)

# Compilar o simulador principal
$(SIMULADOR): $(SRC_SIMULADOR)
	$(CC) $(CFLAGS) -o $(SIMULADOR).exe $(SRC_SIMULADOR)
	@echo "Simulador compilado com sucesso!"

# Compilar a demonstracao
$(DEMO): $(SRC_DEMO)
	$(CC) $(CFLAGS) -o $(DEMO).exe $(SRC_DEMO)
	@echo "Demonstracao compilada com sucesso!"

# Executar o simulador
run-simulador: $(SIMULADOR)
	./$(SIMULADOR).exe

# Executar a demonstração
run-demo: $(DEMO)
	./$(DEMO).exe

# Compilar e executar a comparação completa
test: $(SIMULADOR)
	@echo "Executando teste completo..."
	@echo "3" | ./$(SIMULADOR).exe

# Limpar arquivos compilados
clean:
	rm -f *.exe
	@echo "Arquivos executáveis removidos!"

# Mostrar ajuda
help:
	@echo "Comandos disponíveis:"
	@echo "  make all         - Compilar tudo"
	@echo "  make simulador   - Compilar apenas o simulador"
	@echo "  make demo        - Compilar apenas a demonstração"
	@echo "  make run-simulador - Executar o simulador"
	@echo "  make run-demo    - Executar a demonstração"
	@echo "  make test        - Teste automático de comparação"
	@echo "  make clean       - Remover executáveis"
	@echo "  make help        - Mostrar esta ajuda"

# Criar um arquivo zip do projeto
package:
	zip -r Simulador_Particionamento_Memoria.zip *.c *.md Makefile
	@echo "Projeto empacotado em Simulador_Particionamento_Memoria.zip"

.PHONY: all clean help run-simulador run-demo test package
