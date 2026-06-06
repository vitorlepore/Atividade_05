#include "hcsr04.h"
#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <pwm_z42.h>

// Mapeamento de Hardware
#define TPM_IRQ_LINE TPM1_IRQn
#define TPM_IRQ_PRIORITY 1

#define CAPTURE_TIMER TPM1
#define CAPTURE_CH    0
#define CAPTURE_PORT  GPIOE
#define CAPTURE_PIN   20

#define TRIGGER_TIMER TPM2
#define TRIGGER_CH    0
#define TRIGGER_PORT  GPIOB
#define TRIGGER_PIN   2

// Variáveis internas
volatile uint16_t tempo_subida = 0;
volatile uint16_t tempo_descida = 0;
volatile uint16_t largura_pulso_ticks = 0;
volatile bool nova_leitura = false;

// Tratador da Interrupção
void tpm1_isr(void *arg) {
    CAPTURE_TIMER->CONTROLS[CAPTURE_CH].CnSC |= TPM_CnSC_CHF_MASK;
    uint16_t valor_capturado = CAPTURE_TIMER->CONTROLS[CAPTURE_CH].CnV;

    if (PTE->PDIR & (1 << CAPTURE_PIN)) {
        tempo_subida = valor_capturado;
    } else {
        tempo_descida = valor_capturado;
        if (tempo_descida >= tempo_subida) {
            largura_pulso_ticks = tempo_descida - tempo_subida;
        } else {
            largura_pulso_ticks = (50000 - tempo_subida) + tempo_descida;
        }
        nova_leitura = true;
    }
}

void hcsr04_init(void) {
    // Conectando a interrupção no Zephyr
    IRQ_CONNECT(TPM_IRQ_LINE, TPM_IRQ_PRIORITY, tpm1_isr, NULL, 0);
    irq_enable(TPM_IRQ_LINE);

    // Configurando o TPM1 (Input Capture)
    pwm_tpm_Init(CAPTURE_TIMER, TPM_OSCERCLK, 50000, TPM_CLK, PS_16, EDGE_PWM);
    pwm_tpm_Ch_Init(CAPTURE_TIMER, CAPTURE_CH, TPM_INPUT_CAPTURE_BOTH | TPM_CHANNEL_INTERRUPT, CAPTURE_PORT, CAPTURE_PIN);

    // Configurando o TPM2 (PWM Trigger)
    pwm_tpm_Init(TRIGGER_TIMER, TPM_OSCERCLK, 50000, TPM_CLK, PS_16, EDGE_PWM);
    pwm_tpm_Ch_Init(TRIGGER_TIMER, TRIGGER_CH, TPM_PWM_H, TRIGGER_PORT, TRIGGER_PIN);
    
    // Inicia o Trigger de 20us contínuo
    pwm_tpm_CnV(TRIGGER_TIMER, TRIGGER_CH, 10);
}

bool hcsr04_tem_nova_leitura(void) {
    return nova_leitura;
}

uint32_t hcsr04_ler_distancia_cm(void) {
    nova_leitura = false; // Limpa a flag
    uint32_t tempo_microssegundos = largura_pulso_ticks * 2;
    return tempo_microssegundos / 58; 
}