#include "stats_tracker.h"
#include <stdio.h>
#include <string.h>
#include <time.h>

#define MAX_ITEMS 50
#define NAME_LEN 32

// Estrutura para os Timers
typedef struct {
    char name[NAME_LEN];
    clock_t start_tick;
    int active;
} Timer;

// Estrutura para os Contadores
typedef struct {
    char name[NAME_LEN];
    int count;
} Counter;

// Arrays estáticos para guardar os dados (evita malloc)
static Timer timers[MAX_ITEMS];
static int total_timers = 0;

static Counter counters[MAX_ITEMS];
static int total_counters = 0;

void stats_init(void) {
    total_timers = 0;
    total_counters = 0;
}

// --- LOGICA DOS TIMERS ---

void timer_start(const char *name) {
    // Procura se o timer já existe
    for (int i = 0; i < total_timers; i++) {
        if (strcmp(timers[i].name, name) == 0) {
            timers[i].start_tick = clock();
            timers[i].active = 1;
            return;
        }
    }

    // Se não existe, cria um novo se houver espaço
    if (total_timers < MAX_ITEMS) {
        strncpy(timers[total_timers].name, name, NAME_LEN - 1);
        timers[total_timers].start_tick = clock();
        timers[total_timers].active = 1;
        total_timers++;
    } else {
        printf("[ERRO] Limite máximo de timers atingido!\n");
    }
}

void timer_stop(const char *name) {
    clock_t end_tick = clock();

    for (int i = 0; i < total_timers; i++) {
        if (strcmp(timers[i].name, name) == 0) {
            if (!timers[i].active) {
                printf("[AVISO] O timer '%s' já estava parado.\n", name);
                return;
            }
            
            // Calcula o tempo em milissegundos
            double time_spent = ((double)(end_tick - timers[i].start_tick) / CLOCKS_PER_SEC) * 1000.0;
            printf("[BENCHMARK] '%s' levou: %.2f ms\n", timers[i].name, time_spent);
            timers[i].active = 0;
            return;
        }
    }
    printf("[ERRO] Timer '%s' não encontrado.\n", name);
}

// --- LOGICA DOS CONTADORES ---

void counter_increment(const char *name) {
    // Se o contador já existe, incrementa
    for (int i = 0; i < total_counters; i++) {
        if (strcmp(counters[i].name, name) == 0) {
            counters[i].count++;
            return;
        }
    }

    // Se não existe, cria um novo
    if (total_counters < MAX_ITEMS) {
        strncpy(counters[total_counters].name, name, NAME_LEN - 1);
        counters[total_counters].count = 1;
        total_counters++;
    } else {
        printf("[ERRO] Limite máximo de contadores atingido!\n");
    }
}

int counter_get(const char *name) {
    for (int i = 0; i < total_counters; i++) {
        if (strcmp(counters[i].name, name) == 0) {
            return counters[i].count;
        }
    }
    return 0; // Retorna 0 se não encontrar
}

void counter_print_all(void) {
    printf("\n=== RELATÓRIO DE CONTADORES ===\n");
    if (total_counters == 0) {
        printf("Nenhum contador registrado.\n");
    }
    for (int i = 0; i < total_counters; i++) {
        printf(" -> %s: %d\n", counters[i].name, counters[i].count);
    }
    printf("===============================\n\n");
}