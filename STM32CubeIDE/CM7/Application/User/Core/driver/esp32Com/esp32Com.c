/*
* esp32Com.c
 *
 *  Created on: May 11, 2025
 *      Author: wisse
 */

#include "esp32Com.h"
#include "main.h"
#include "stm32h7xx_hal_gpio.h"
#include <stdbool.h>
#include <string.h>
#include <stdint.h>

static void UART8_Init(void);
static void uart_gpio(void);
static bool _esp32Com_fillinbuffer(uint8_t data);
static void add_speed_to_queue(uint8_t data);
static void add_level_to_queue(uint8_t data);
static void add_timedata_to_queue(uint8_t data);
UART_HandleTypeDef huart8;

uint8_t dataReadedfrom_esp32_IT[1];

#define esp32Com_start_Code 0xA0
#define Max_size 100

struct {
    enum {
        waite_startCode = 0,
        get_speed,
        get_battry_level,
		get_timedata
    } RX_statue;

    struct {
        uint8_t speeddata[Max_size];
        uint8_t firstIndex;
        uint8_t size;
    } speed;

    struct {
        uint8_t battdata[Max_size];
        uint8_t firstIndex;
        uint8_t size;
    } barttery_levl;


    struct {
        uint8_t timedata[Max_size];
        uint8_t firstIndex;
        uint8_t size;
    } time; // Corrigé de 'barttery_levl' à 'time'
} esp32Com_struct;

void init_esp32Com(void) {
    UART8_Init();
    esp32Com_struct.RX_statue = waite_startCode;

    esp32Com_struct.speed.size = 0;
    esp32Com_struct.speed.firstIndex = 0;
    memset(esp32Com_struct.speed.speeddata, 0, Max_size);

    esp32Com_struct.barttery_levl.firstIndex = 0;
    esp32Com_struct.barttery_levl.size = 0;
    memset(esp32Com_struct.barttery_levl.battdata, 0, Max_size);

    esp32Com_struct.time.firstIndex = 0;
    esp32Com_struct.time.size = 0;
    memset(esp32Com_struct.time.timedata, 0, Max_size); // Corrigé 'battdata' à 'timedata'
}

static void UART8_Init(void) {
    __HAL_RCC_UART8_FORCE_RESET();
    __HAL_RCC_UART8_RELEASE_RESET();

    HAL_GPIO_DeInit(GPIOJ, GPIO_PIN_8);
    HAL_GPIO_DeInit(GPIOJ, GPIO_PIN_9);

    huart8.Instance = UART8;

    HAL_UART_DeInit(&huart8);
    uart_gpio();

    HAL_NVIC_SetPriority(UART8_IRQn, 5, 0);
    HAL_NVIC_EnableIRQ(UART8_IRQn);

    huart8.Init.BaudRate = 115200;
    huart8.Init.WordLength = UART_WORDLENGTH_8B;
    huart8.Init.StopBits = UART_STOPBITS_1;
    huart8.Init.Parity = UART_PARITY_NONE;
    huart8.Init.Mode = UART_MODE_RX;
    huart8.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    huart8.Init.OverSampling = UART_OVERSAMPLING_16;
    huart8.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
    huart8.Init.ClockPrescaler = UART_PRESCALER_DIV1;
    huart8.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
    if (HAL_MultiProcessor_Init(&huart8, 0, UART_WAKEUPMETHOD_IDLELINE) != HAL_OK) {
        Error_Handler();
    }
    if (HAL_UARTEx_SetTxFifoThreshold(&huart8, UART_TXFIFO_THRESHOLD_1_8) != HAL_OK) {
        Error_Handler();
    }
    if (HAL_UARTEx_SetRxFifoThreshold(&huart8, UART_RXFIFO_THRESHOLD_1_8) != HAL_OK) {
        Error_Handler();
    }
    if (HAL_UARTEx_DisableFifoMode(&huart8) != HAL_OK) {
        Error_Handler();
    }
}

static void uart_gpio(void) {
    __HAL_RCC_UART8_CLK_ENABLE();
    __HAL_RCC_GPIOJ_CLK_ENABLE();

    GPIO_InitTypeDef gpio_config = {0};

    gpio_config.Pin = GPIO_PIN_8 | GPIO_PIN_9;
    gpio_config.Mode = GPIO_MODE_AF_OD;
    gpio_config.Pull = GPIO_NOPULL;
    gpio_config.Speed = GPIO_SPEED_FREQ_LOW;
    gpio_config.Alternate = GPIO_AF8_UART8;

    HAL_GPIO_Init(GPIOJ, &gpio_config);
}

void esp32Com_read(void) {
    HAL_UART_Receive_IT(&huart8, dataReadedfrom_esp32_IT, 1);
}

void UART8_IRQHandler(void) {
    HAL_UART_IRQHandler(&huart8);
}

bool dataRecivedNot_NULL(void) {
    return true; // Le tableau dataReadedfrom_esp32_IT existe toujours
}

void PUSH_data_recived_from_esp32Com(void) {
    _esp32Com_fillinbuffer(dataReadedfrom_esp32_IT[0]);
}

static bool _esp32Com_fillinbuffer(uint8_t data) {
    switch (esp32Com_struct.RX_statue) {
        case waite_startCode:
            if (data == esp32Com_start_Code) {
                esp32Com_struct.RX_statue = get_speed;
            }
            break;
        case get_speed:
            add_speed_to_queue(data);
            esp32Com_struct.RX_statue = get_battry_level;
            break;
        case get_battry_level:
            add_level_to_queue(data);
            esp32Com_struct.RX_statue = get_timedata;
            break;
        case get_timedata:
        			add_timedata_to_queue(data);
                    esp32Com_struct.RX_statue = waite_startCode;
                    break;
        default:
            break;
    }
    return true; // Retour par défaut
}
static void add_timedata_to_queue(uint8_t data) {
    uint8_t index = 0;

    if (esp32Com_struct.time.size < (Max_size - 1)) {
        index = (esp32Com_struct.time.firstIndex + esp32Com_struct.time.size) % Max_size;
        esp32Com_struct.time.timedata[index] = data;
        esp32Com_struct.time.size++;
    } else {
        esp32Com_struct.time.timedata[0] = data;
        esp32Com_struct.time.firstIndex = 0;
        esp32Com_struct.time.size = 1;
    }
}

static void add_speed_to_queue(uint8_t data) {
    uint8_t index = 0;

    if (esp32Com_struct.speed.size < (Max_size - 1)) {
        index = (esp32Com_struct.speed.firstIndex + esp32Com_struct.speed.size) % Max_size;
        esp32Com_struct.speed.speeddata[index] = data;
        esp32Com_struct.speed.size++;
    } else {
        esp32Com_struct.speed.speeddata[0] = data;
        esp32Com_struct.speed.firstIndex = 0;
        esp32Com_struct.speed.size = 1;
    }
}

uint8_t get_speed_from_queue(void) {
    uint8_t val = 0;

    if (esp32Com_struct.speed.size != 0) {
        val = esp32Com_struct.speed.speeddata[esp32Com_struct.speed.firstIndex];
        esp32Com_struct.speed.firstIndex = (esp32Com_struct.speed.firstIndex + 1) % Max_size;
        esp32Com_struct.speed.size--;
    }
    return val;
}

static void add_level_to_queue(uint8_t data) {
    uint8_t index = 0;

    if (esp32Com_struct.barttery_levl.size < (Max_size - 1)) {
        index = (esp32Com_struct.barttery_levl.firstIndex + esp32Com_struct.barttery_levl.size) % Max_size;
        esp32Com_struct.barttery_levl.battdata[index] = data;
        esp32Com_struct.barttery_levl.size++;
    } else {
        esp32Com_struct.barttery_levl.battdata[0] = data;
        esp32Com_struct.barttery_levl.firstIndex = 0;
        esp32Com_struct.barttery_levl.size = 1;
    }
}

uint8_t get_bat_level_from_queue(void) {
    uint8_t val = 0;

    if (esp32Com_struct.barttery_levl.size != 0) {
        val = esp32Com_struct.barttery_levl.battdata[esp32Com_struct.barttery_levl.firstIndex];
        esp32Com_struct.barttery_levl.firstIndex = (esp32Com_struct.barttery_levl.firstIndex + 1) % Max_size;
        esp32Com_struct.barttery_levl.size--;
    }
    return val;
}

uint8_t get_timedata_from_queue(void) {
    uint8_t val = 0;

    if (esp32Com_struct.time.size != 0) {
        val = esp32Com_struct.time.timedata[esp32Com_struct.time.firstIndex];
        esp32Com_struct.time.firstIndex = (esp32Com_struct.time.firstIndex + 1) % Max_size;
        esp32Com_struct.time.size--;
    }
    return val;
}

int get_GPS_value(void) {
    return get_timedata_from_queue(); // Placeholder pour GPS (à ajuster)
}
