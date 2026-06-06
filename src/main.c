#include <zephyr/kernel.h>
#include <stdio.h>
#include <hcsr04.h> 

int main(void) {
    printf("=== Iniciando Sensor Ultrassonico HC-SR04 ===\n");
    
    // Inicializando o hardware 
    hcsr04_init();

    while (1) {
        if (hcsr04_tem_nova_leitura()) {
            
            uint32_t distancia = hcsr04_ler_distancia_cm();
            
            if (distancia > 2 && distancia < 400) {
                printf("Distancia: %d cm\n", distancia);
            } else {
                printf("Fora de alcance!\n");
            }
        }
        
        k_msleep(100); 
    }
    return 0;
}