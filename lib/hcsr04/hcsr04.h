#ifndef HCSR04_H
#define HCSR04_H

#include <stdint.h>
#include <stdbool.h>

// Inicializa os Timers, Pinos e Interrupções para o Sensor
void hcsr04_init(void);

// Verifica se uma nova leitura de pulso já foi finalizada pelo hardware
bool hcsr04_tem_nova_leitura(void);

// Retorna a distância calculada em centímetros e limpa a flag de leitura
uint32_t hcsr04_ler_distancia_cm(void);

#endif // HCSR04_H