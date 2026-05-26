#ifndef STATS_TRACKER_H
#define STATS_TRACKER_H

// Inicializa a biblioteca (zera os contadores e timers)
void stats_init(void);

// --- FUNÇÕES DE BENCHMARK (TEMPO) ---
// Inicia um cronômetro com um nome específico
void timer_start(const char *name);

// Para o cronômetro e exibe o tempo decorrido em milissegundos
void timer_stop(const char *name);


// --- FUNÇÕES DE CONTADOR ---
// Incrementa em +1 o contador com o nome especificado
void counter_increment(const char *name);

// Retorna o valor atual de um contador
int counter_get(const char *name);

// Exibe no terminal o relatório de todos os contadores
void counter_print_all(void);

#endif // STATS_TRACKER_H