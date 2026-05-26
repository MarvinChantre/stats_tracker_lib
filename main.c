#include <stdio.h>
#include "stats_tracker.h"

// Função boba apenas para gastar tempo de processamento
void operacao_pesada(void) {
    volatile long long i;
    for (i = 0; i < 50000000; i++); 
}

int main(void) {
    // 1. Inicializa a biblioteca
    stats_init();

    printf("Iniciando testes...\n\n");

    // 2. Testando o Benchmark de Tempo
    timer_start("Carregamento de Dados");
    operacao_pesada(); // Simula o carregamento
    timer_stop("Carregamento de Dados");

    timer_start("Renderizacao de Graficos");
    operacao_pesada(); // Simula outra operação
    operacao_pesada();
    timer_stop("Renderizacao de Graficos");

    // 3. Testando os Contadores
    printf("\nSimulando eventos no sistema...\n");
    counter_increment("cliques_botao_login");
    counter_increment("erros_conexao");
    counter_increment("cliques_botao_login"); // incrementando de novo
    counter_increment("cliques_botao_login");

    // 4. Exibindo resultados dos contadores
    counter_print_all();

    // Pegando um contador específico
    int erros = counter_get("erros_conexao");
    printf("Verificacao individual -> Erros de conexao: %d\n", erros);

    return 0;
}