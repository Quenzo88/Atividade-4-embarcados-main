#include "MKL25Z4.h"
void init_LEDs(void)
{
    SIM->SCGC5 |= SIM_SCGC5_PORTB_MASK | SIM_SCGC5_PORTD_MASK;
//Liga a energia (Clock) das Portas B e D ao mesmo tempo.
    PORTB->PCR[19] = PORT_PCR_MUX(1);
// Configura o pino 19 da Porta B (geralmente o LED Verde) como GPIO (Alternativa 1, pino comum de entrada/saída)
    PORTD->PCR[1] = PORT_PCR_MUX(1);
//Configura o pino 1 da Porta D (geralmente o LED Azul ou Vermelho) também como GPIO. 
    GPIOB->PDDR |= (1 << 19);
// Define o pino 19 da Porta B como Saída.
    GPIOD->PDDR |= (1 << 1);
//Define o pino 1 da Porta D como Saída.
    GPIOB->PSOR |= (1 << 19);
// O registrador PSOR (Port Set Output Register) serve especificamente para forçar o pino a 1 (Nível Alto). Como os LEDs são invertidos, jogar 1 garante que o LED B comece apagado.
    GPIOD->PSOR |= (1 << 1);
// Garante que o LED D também comece apagado.
}
void init_ADC(void)
{
    SIM->SCGC6 |= SIM_SCGC6_ADC0_MASK;
//Liga a energia (Clock) do módulo ADC0 (o conversor analógico-digital).   
    SIM->SCGC5 |= SIM_SCGC5_PORTE_MASK;
//Liga a energia da Porta E, pois o pino analógico que vamos usar está lá.
    PORTE->PCR[20] &= ~PORT_PCR_MUX_MASK;
//Limpa a configuração MUX do Pino 20 da Porta E. Quando o MUX é 0, o pino atua em sua função analógica padrão (vira uma "antena" para ler a voltagem).
    ADC0->CFG1 = ADC_CFG1_MODE(1);
//Configura a resolução do ADC. O MODE(1) na família Kinetis geralmente configura o ADC para 12 bits. Isso significa que ele vai ler a voltagem de 0V a 3.3V e transformar em um número proporcional de 0 a 4095
}

uint16_t read_ADC(uint8_t channel)
//Cria a função que recebe qual "canal" analógico ler e retorna um número inteiro de 16 bits sem sinal (uint16_t).
{
    ADC0->SC1[0] = channel;
//Escrever o número do canal neste registrador faz o ADC "dar a partida" e iniciar a conversão da voltagem daquele canal em um número
    while (!(ADC0->SC1[0] & ADC_SC1_COCO_MASK))
        ;
//Este é um loop de espera. O ADC leva alguns microssegundos para calcular o valor. O chip levanta uma "bandeira" chamada COCO (Conversion Complete / Conversão Concluída) quando termina. Essa linha trava o programa até que essa bandeira apareça.
    return ADC0->R[0];
//Pega o resultado da conversão (um número de 0 a 4095) que está guardado no registrador de Resultados (R) e o devolve para o programa principal.
}

int main(void)
{
    uint16_t valor_adc;

    init_LEDs();
    init_ADC();
// funcoes criadas
    for (;;)
    {
        valor_adc = read_ADC(0);
//Manda ler o Canal Analógico 0 
        if (valor_adc > 3800) // voltagem no max
        {
            GPIOD->PCOR |= (1 << 1);// acende o led D
            GPIOB->PSOR |= (1 << 19); //Isso APAGA o LED B.
        }
        else if (valor_adc < 300)
        {
            GPIOB->PCOR |= (1 << 19);// oposto
            GPIOD->PSOR |= (1 << 1);
        }
        else
        {
            GPIOB->PSOR |= (1 << 19);
            GPIOD->PSOR |= (1 << 1);
        }
    }

    return 0;
}


