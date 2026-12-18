/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file           : main.c
 * @brief          : Main program body
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2026 STMicroelectronics.
 * All rights reserved.
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 * If no LICENSE file comes with this software, it is provided AS-IS.
 *
 ******************************************************************************
 */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "FreeRTOS.h"
#include "cmsis_os2.h"
#include "mbedtls.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "FreeRTOS.h"
#include "cmsis_os2.h"
#include "data.h"
#include "ethernetif.h"
#include "logger.h"
#include "lwip.h"
#include "mqtt_client.h"
#include "mqtt_service.h"
#include "mqtt_topics.h"
#include "network.h"
#include "physical.h"
#include <stdio.h>

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* DUAL_CORE_BOOT_SYNC_SEQUENCE: Define for dual core boot synchronization    */
/*                             demonstration code based on hardware semaphore */
/* This define is present in both CM7/CM4 projects                            */
/* To comment when developping/debugging on a single core                     */
#define DUAL_CORE_BOOT_SYNC_SEQUENCE

#if defined(DUAL_CORE_BOOT_SYNC_SEQUENCE)
#ifndef HSEM_ID_0
#define HSEM_ID_0 (0U) /* HW semaphore 0*/
#endif
#endif /* DUAL_CORE_BOOT_SYNC_SEQUENCE */

/* Synthetic telemetry limits; SOC uses a linear demo model, not a battery curve. */
#define SIM_CELL_MIN_V 3.0
#define SIM_CELL_MAX_V 4.2
#define SIM_CURRENT_MIN_A (-5.0)
#define SIM_CURRENT_MAX_A 5.0
#define SIM_SOH_MIN_PERCENT 50.0
#define SIM_SOH_MAX_PERCENT 100.0

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

I2C_HandleTypeDef hi2c4;

RNG_HandleTypeDef hrng;

SPI_HandleTypeDef hspi2;

UART_HandleTypeDef huart1;
UART_HandleTypeDef huart2;
UART_HandleTypeDef huart3;

/* Definitions for defaultTask */
osThreadId_t defaultTaskHandle;
const osThreadAttr_t defaultTask_attributes = {
    .name = "defaultTask",
    .stack_size = 1024 * 4,
    .priority = (osPriority_t)osPriorityNormal,
};
/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MPU_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART3_UART_Init(void);
static void MX_USART1_UART_Init(void);
static void MX_SPI2_Init(void);
static void MX_I2C4_Init(void);
static void MX_USART2_UART_Init(void);
static void MX_RNG_Init(void);
void StartDefaultTask(void *argument);

/* USER CODE BEGIN PFP */

void StartTask1(void *argument);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* Keep a private fallback generator if the hardware RNG is busy/unavailable. */
static double simulation_random(double minimum, double maximum) {
    static uint32_t state;
    uint32_t value;
    if (HAL_RNG_GenerateRandomNumber(&hrng, &value) == HAL_OK) {
        state = value;
    } else {
        if (state == 0U) {
            state = HAL_GetTick() ^ 0xA5366B4DU;
        }
        state = state * 1664525U + 1013904223U;
        value = state;
    }
    /* Quantize samples to the same two decimal places sent in JSON. */
    uint32_t steps = (uint32_t)((maximum - minimum) * 100.0 + 0.5);
    return minimum + (double)(value % (steps + 1U)) / 100.0;
}

void StartTask1(void *argument) {
    for (;;) {
        LOG_INFO("Task 1");
        osDelay(500);
    }
}

void StartTask2(void *argument) {
    for (;;) {
        LOG_INFO("Task 2");

        osDelay(1000);
    }
}

typedef struct __attribute__((packed)) {
    uint16_t temperatura;
    uint16_t umidade;
    uint32_t contador;

} SensorData;

SensorData sensor;

void ESP32_ReadSensor(void) {
    HAL_StatusTypeDef status;

    status = HAL_I2C_Master_Receive(&hi2c4,
                                    0x42 << 1, // endereço I2C + bit R/W
                                    (uint8_t *)&sensor, sizeof(sensor),
                                    HAL_MAX_DELAY);
    (void)status;

    // if(status == HAL_OK)
    // {
    //     LOG_ERROR("Temperature: %.1f C\n",
    //            sensor.temperatura / 10.0);

    //     LOG_ERROR("Humidity: %.1f %%\n",
    //            sensor.umidade / 10.0);

    //     LOG_ERROR("Counter: %lu\n",
    //            sensor.contador);

    //     LOG_INFO("Raw temperature: %u", sensor.temperatura);
    //     LOG_INFO("Raw humidity: %u", sensor.umidade);
    //     LOG_INFO("Counter: %lu", sensor.contador);
    // }
    // else
    // {
    //     LOG_ERROR("I2C error: %d\n", status);
    // }
}

/* USER CODE END 0 */

/**
 * @brief  The application entry point.
 * @retval int
 */
int main(void) {

    /* USER CODE BEGIN 1 */

    /* USER CODE END 1 */
/* USER CODE BEGIN Boot_Mode_Sequence_0 */
#if defined(DUAL_CORE_BOOT_SYNC_SEQUENCE)
    int32_t timeout;
#endif /* DUAL_CORE_BOOT_SYNC_SEQUENCE */
       /* USER CODE END Boot_Mode_Sequence_0 */

    /* MPU
     * Configuration--------------------------------------------------------*/
    MPU_Config();

/* USER CODE BEGIN Boot_Mode_Sequence_1 */
#if defined(DUAL_CORE_BOOT_SYNC_SEQUENCE)
    /* Wait until CPU2 boots and enters in stop mode or timeout*/
    timeout = 0xFFFF;
    while ((__HAL_RCC_GET_FLAG(RCC_FLAG_D2CKRDY) != RESET) && (timeout-- > 0))
        ;
    if (timeout < 0) {
        Error_HandlerAt(__FILE__, __LINE__, __func__);
    }
#endif /* DUAL_CORE_BOOT_SYNC_SEQUENCE */
       /* USER CODE END Boot_Mode_Sequence_1 */
    /* MCU
     * Configuration--------------------------------------------------------*/

    /* Reset of all peripherals, Initializes the Flash interface and the
     * Systick. */
    HAL_Init();

    /* USER CODE BEGIN Init */

    /* USER CODE END Init */

    /* Configure the system clock */
    SystemClock_Config();
    /* USER CODE BEGIN Boot_Mode_Sequence_2 */
    /* Release CM4 in StartDefaultTask, after all CM7 peripheral GPIOs,
     * including Ethernet, are configured. HAL GPIO register updates are
     * read-modify-write and must not race CM4's peripheral initialization. */
    /* USER CODE END Boot_Mode_Sequence_2 */

    /* USER CODE BEGIN SysInit */

    /* USER CODE END SysInit */

    /* Initialize all configured peripherals */
    MX_GPIO_Init();
    MX_USART3_UART_Init();
    MX_USART1_UART_Init();
    MX_SPI2_Init();
    MX_I2C4_Init();
    MX_USART2_UART_Init();
    MX_RNG_Init();
    /* Call PreOsInit function */
    MX_MBEDTLS_Init();
    /* USER CODE BEGIN 2 */
    /* Ethernet owns D2 SRAM1 and initializes before CM4 leaves STOP. */
    __HAL_RCC_D2SRAM1_CLK_ENABLE();

    /* USER CODE END 2 */

    /* Init scheduler */
    osKernelInitialize();

    /* USER CODE BEGIN RTOS_MUTEX */
    /* add mutexes, ... */
    /* USER CODE END RTOS_MUTEX */

    /* USER CODE BEGIN RTOS_SEMAPHORES */
    /* add semaphores, ... */
    /* USER CODE END RTOS_SEMAPHORES */

    /* USER CODE BEGIN RTOS_TIMERS */
    /* start timers, add new ones, ... */
    /* USER CODE END RTOS_TIMERS */

    /* USER CODE BEGIN RTOS_QUEUES */
    /* add queues, ... */
    /* USER CODE END RTOS_QUEUES */

    /* Create the thread(s) */
    /* creation of defaultTask */
    defaultTaskHandle =
        osThreadNew(StartDefaultTask, NULL, &defaultTask_attributes);

    /* USER CODE BEGIN RTOS_THREADS */
    /* add threads, ... */
    /* USER CODE END RTOS_THREADS */

    /* USER CODE BEGIN RTOS_EVENTS */
    /* add events, ... */
    /* USER CODE END RTOS_EVENTS */

    /* Start scheduler */
    osKernelStart();

    /* We should never get here as control is now taken by the scheduler */

    /* Infinite loop */
    /* USER CODE BEGIN WHILE */
    while (1) {
        /* USER CODE END WHILE */

        /* USER CODE BEGIN 3 */
    }
    /* USER CODE END 3 */
}

/**
 * @brief System Clock Configuration
 * @retval None
 */
void SystemClock_Config(void) {
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

    /** Supply configuration update enable
     */
    HAL_PWREx_ConfigSupply(PWR_DIRECT_SMPS_SUPPLY);

    /** Configure the main internal regulator output voltage
     */
    __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE2);

    while (!__HAL_PWR_GET_FLAG(PWR_FLAG_VOSRDY)) {
    }

    /** Initializes the RCC Oscillators according to the specified parameters
     * in the RCC_OscInitTypeDef structure.
     */
    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI48 |
                                       RCC_OSCILLATORTYPE_HSI |
                                       RCC_OSCILLATORTYPE_HSE;
    RCC_OscInitStruct.HSEState = RCC_HSE_BYPASS;
    RCC_OscInitStruct.HSIState = RCC_HSI_DIV1;
    RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
    RCC_OscInitStruct.HSI48State = RCC_HSI48_ON;
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
    RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
    RCC_OscInitStruct.PLL.PLLM = 23;
    RCC_OscInitStruct.PLL.PLLN = 177;
    RCC_OscInitStruct.PLL.PLLP = 2;
    RCC_OscInitStruct.PLL.PLLQ = 4;
    RCC_OscInitStruct.PLL.PLLR = 4;
    RCC_OscInitStruct.PLL.PLLRGE = RCC_PLL1VCIRANGE_0;
    RCC_OscInitStruct.PLL.PLLVCOSEL = RCC_PLL1VCOWIDE;
    RCC_OscInitStruct.PLL.PLLFRACN = 0;
    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK) {
        Error_Handler();
    }

    /** Initializes the CPU, AHB and APB buses clocks
     */
    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK |
                                  RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2 |
                                  RCC_CLOCKTYPE_D3PCLK1 | RCC_CLOCKTYPE_D1PCLK1;
    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
    RCC_ClkInitStruct.SYSCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_HCLK_DIV1;
    RCC_ClkInitStruct.APB3CLKDivider = RCC_APB3_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_APB1_DIV1;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_APB2_DIV1;
    RCC_ClkInitStruct.APB4CLKDivider = RCC_APB4_DIV1;

    if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_1) != HAL_OK) {
        Error_Handler();
    }
}

/**
 * @brief I2C4 Initialization Function
 * @param None
 * @retval None
 */
static void MX_I2C4_Init(void) {

    /* USER CODE BEGIN I2C4_Init 0 */

    /* USER CODE END I2C4_Init 0 */

    /* USER CODE BEGIN I2C4_Init 1 */

    /* USER CODE END I2C4_Init 1 */
    hi2c4.Instance = I2C4;
    hi2c4.Init.Timing = 0x10707DBC;
    hi2c4.Init.OwnAddress1 = 0;
    hi2c4.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
    hi2c4.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
    hi2c4.Init.OwnAddress2 = 0;
    hi2c4.Init.OwnAddress2Masks = I2C_OA2_NOMASK;
    hi2c4.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
    hi2c4.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
    if (HAL_I2C_Init(&hi2c4) != HAL_OK) {
        Error_Handler();
    }

    /** Configure Analogue filter
     */
    if (HAL_I2CEx_ConfigAnalogFilter(&hi2c4, I2C_ANALOGFILTER_ENABLE) !=
        HAL_OK) {
        Error_Handler();
    }

    /** Configure Digital filter
     */
    if (HAL_I2CEx_ConfigDigitalFilter(&hi2c4, 0) != HAL_OK) {
        Error_Handler();
    }
    /* USER CODE BEGIN I2C4_Init 2 */

    /* USER CODE END I2C4_Init 2 */
}

/**
 * @brief RNG Initialization Function
 * @param None
 * @retval None
 */
static void MX_RNG_Init(void) {

    /* USER CODE BEGIN RNG_Init 0 */

    /* USER CODE END RNG_Init 0 */

    /* USER CODE BEGIN RNG_Init 1 */

    /* USER CODE END RNG_Init 1 */
    hrng.Instance = RNG;
    hrng.Init.ClockErrorDetection = RNG_CED_ENABLE;
    if (HAL_RNG_Init(&hrng) != HAL_OK) {
        Error_Handler();
    }
    /* USER CODE BEGIN RNG_Init 2 */

    /* USER CODE END RNG_Init 2 */
}

/**
 * @brief SPI2 Initialization Function
 * @param None
 * @retval None
 */
static void MX_SPI2_Init(void) {

    /* USER CODE BEGIN SPI2_Init 0 */

    /* USER CODE END SPI2_Init 0 */

    /* USER CODE BEGIN SPI2_Init 1 */

    /* USER CODE END SPI2_Init 1 */
    /* SPI2 parameter configuration*/
    hspi2.Instance = SPI2;
    hspi2.Init.Mode = SPI_MODE_MASTER;
    hspi2.Init.Direction = SPI_DIRECTION_2LINES;
    hspi2.Init.DataSize = SPI_DATASIZE_8BIT;
    hspi2.Init.CLKPolarity = SPI_POLARITY_LOW;
    hspi2.Init.CLKPhase = SPI_PHASE_1EDGE;
    hspi2.Init.NSS = SPI_NSS_SOFT;
    hspi2.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_2;
    hspi2.Init.FirstBit = SPI_FIRSTBIT_MSB;
    hspi2.Init.TIMode = SPI_TIMODE_DISABLE;
    hspi2.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
    hspi2.Init.CRCPolynomial = 0x0;
    hspi2.Init.NSSPMode = SPI_NSS_PULSE_ENABLE;
    hspi2.Init.NSSPolarity = SPI_NSS_POLARITY_LOW;
    hspi2.Init.FifoThreshold = SPI_FIFO_THRESHOLD_01DATA;
    hspi2.Init.TxCRCInitializationPattern =
        SPI_CRC_INITIALIZATION_ALL_ZERO_PATTERN;
    hspi2.Init.RxCRCInitializationPattern =
        SPI_CRC_INITIALIZATION_ALL_ZERO_PATTERN;
    hspi2.Init.MasterSSIdleness = SPI_MASTER_SS_IDLENESS_00CYCLE;
    hspi2.Init.MasterInterDataIdleness = SPI_MASTER_INTERDATA_IDLENESS_00CYCLE;
    hspi2.Init.MasterReceiverAutoSusp = SPI_MASTER_RX_AUTOSUSP_DISABLE;
    hspi2.Init.MasterKeepIOState = SPI_MASTER_KEEP_IO_STATE_DISABLE;
    hspi2.Init.IOSwap = SPI_IO_SWAP_DISABLE;
    if (HAL_SPI_Init(&hspi2) != HAL_OK) {
        Error_Handler();
    }
    /* USER CODE BEGIN SPI2_Init 2 */

    /* USER CODE END SPI2_Init 2 */
}

/**
 * @brief USART1 Initialization Function
 * @param None
 * @retval None
 */
static void MX_USART1_UART_Init(void) {

    /* USER CODE BEGIN USART1_Init 0 */

    /* USER CODE END USART1_Init 0 */

    /* USER CODE BEGIN USART1_Init 1 */

    /* USER CODE END USART1_Init 1 */
    huart1.Instance = USART1;
    huart1.Init.BaudRate = 115200;
    huart1.Init.WordLength = UART_WORDLENGTH_8B;
    huart1.Init.StopBits = UART_STOPBITS_1;
    huart1.Init.Parity = UART_PARITY_NONE;
    huart1.Init.Mode = UART_MODE_TX_RX;
    huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    huart1.Init.OverSampling = UART_OVERSAMPLING_16;
    huart1.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
    huart1.Init.ClockPrescaler = UART_PRESCALER_DIV1;
    huart1.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
    if (HAL_UART_Init(&huart1) != HAL_OK) {
        Error_Handler();
    }
    if (HAL_UARTEx_SetTxFifoThreshold(&huart1, UART_TXFIFO_THRESHOLD_1_8) !=
        HAL_OK) {
        Error_Handler();
    }
    if (HAL_UARTEx_SetRxFifoThreshold(&huart1, UART_RXFIFO_THRESHOLD_1_8) !=
        HAL_OK) {
        Error_Handler();
    }
    if (HAL_UARTEx_DisableFifoMode(&huart1) != HAL_OK) {
        Error_Handler();
    }
    /* USER CODE BEGIN USART1_Init 2 */

    /* USER CODE END USART1_Init 2 */
}

/**
 * @brief USART2 Initialization Function
 * @param None
 * @retval None
 */
static void MX_USART2_UART_Init(void) {

    /* USER CODE BEGIN USART2_Init 0 */

    /* USER CODE END USART2_Init 0 */

    /* USER CODE BEGIN USART2_Init 1 */

    /* USER CODE END USART2_Init 1 */
    huart2.Instance = USART2;
    huart2.Init.BaudRate = 115200;
    huart2.Init.WordLength = UART_WORDLENGTH_8B;
    huart2.Init.StopBits = UART_STOPBITS_1;
    huart2.Init.Parity = UART_PARITY_NONE;
    huart2.Init.Mode = UART_MODE_TX_RX;
    huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    huart2.Init.OverSampling = UART_OVERSAMPLING_16;
    huart2.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
    huart2.Init.ClockPrescaler = UART_PRESCALER_DIV1;
    huart2.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
    if (HAL_RS485Ex_Init(&huart2, UART_DE_POLARITY_HIGH, 0, 0) != HAL_OK) {
        Error_Handler();
    }
    if (HAL_UARTEx_SetTxFifoThreshold(&huart2, UART_TXFIFO_THRESHOLD_1_8) !=
        HAL_OK) {
        Error_Handler();
    }
    if (HAL_UARTEx_SetRxFifoThreshold(&huart2, UART_RXFIFO_THRESHOLD_1_8) !=
        HAL_OK) {
        Error_Handler();
    }
    if (HAL_UARTEx_DisableFifoMode(&huart2) != HAL_OK) {
        Error_Handler();
    }
    /* USER CODE BEGIN USART2_Init 2 */

    /* USER CODE END USART2_Init 2 */
}

/**
 * @brief USART3 Initialization Function
 * @param None
 * @retval None
 */
static void MX_USART3_UART_Init(void) {

    /* USER CODE BEGIN USART3_Init 0 */

    /* USER CODE END USART3_Init 0 */

    /* USER CODE BEGIN USART3_Init 1 */

    /* USER CODE END USART3_Init 1 */
    huart3.Instance = USART3;
    huart3.Init.BaudRate = 115200;
    huart3.Init.WordLength = UART_WORDLENGTH_8B;
    huart3.Init.StopBits = UART_STOPBITS_1;
    huart3.Init.Parity = UART_PARITY_NONE;
    huart3.Init.Mode = UART_MODE_TX_RX;
    huart3.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    huart3.Init.OverSampling = UART_OVERSAMPLING_16;
    huart3.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
    huart3.Init.ClockPrescaler = UART_PRESCALER_DIV1;
    huart3.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
    if (HAL_UART_Init(&huart3) != HAL_OK) {
        Error_Handler();
    }
    if (HAL_UARTEx_SetTxFifoThreshold(&huart3, UART_TXFIFO_THRESHOLD_1_8) !=
        HAL_OK) {
        Error_Handler();
    }
    if (HAL_UARTEx_SetRxFifoThreshold(&huart3, UART_RXFIFO_THRESHOLD_1_8) !=
        HAL_OK) {
        Error_Handler();
    }
    if (HAL_UARTEx_DisableFifoMode(&huart3) != HAL_OK) {
        Error_Handler();
    }
    /* USER CODE BEGIN USART3_Init 2 */

    /* USER CODE END USART3_Init 2 */
}

/**
 * @brief GPIO Initialization Function
 * @param None
 * @retval None
 */
static void MX_GPIO_Init(void) {
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    /* USER CODE BEGIN MX_GPIO_Init_1 */

    /* USER CODE END MX_GPIO_Init_1 */

    /* GPIO Ports Clock Enable */
    __HAL_RCC_GPIOD_CLK_ENABLE();
    __HAL_RCC_GPIOG_CLK_ENABLE();
    __HAL_RCC_GPIOI_CLK_ENABLE();
    __HAL_RCC_GPIOC_CLK_ENABLE();
    __HAL_RCC_GPIOE_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();
    __HAL_RCC_GPIOH_CLK_ENABLE();
    __HAL_RCC_GPIOA_CLK_ENABLE();

    /*Configure GPIO pin Output Level */
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12, GPIO_PIN_RESET);

    /*Configure GPIO pin : PB12 */
    GPIO_InitStruct.Pin = GPIO_PIN_12;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    /* USER CODE BEGIN MX_GPIO_Init_2 */

    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_4, GPIO_PIN_RESET);

    GPIO_InitStruct.Pin = GPIO_PIN_4;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;

    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
/* Preserve the failure location for inspection even if UART is unavailable. */
const char *volatile error_file;
const char *volatile error_function;
volatile uint32_t error_line;

void Error_HandlerAt(const char *file, uint32_t line, const char *function) {
    error_file = file;
    error_line = line;
    error_function = function;
    if (huart3.gState == HAL_UART_STATE_READY && __get_IPSR() == 0U &&
        __get_PRIMASK() == 0U && __get_BASEPRI() == 0U) {
        printf("Error_Handler: %s:%lu (%s)\r\n", file, (unsigned long)line,
               function);
    }
    __disable_irq();
    while (1) {
    }
}

/* USER CODE END 4 */

/* USER CODE BEGIN Header_StartDefaultTask */
/**
 * @brief  Function implementing the defaultTask thread.
 * @param  argument: Not used
 * @retval None
 */
/* USER CODE END Header_StartDefaultTask */
void StartDefaultTask(void *argument) {
    /* USER CODE BEGIN 5 */
    MX_LWIP_Init();

#if defined(DUAL_CORE_BOOT_SYNC_SEQUENCE)
    /* CM4 can now configure its own pins without overwriting concurrent
     * CM7 read-modify-write updates to the same GPIO port registers. */
    __DSB();
    __HAL_RCC_HSEM_CLK_ENABLE();
    if (HAL_HSEM_FastTake(HSEM_ID_0) != HAL_OK) {
        Error_HandlerAt(__FILE__, __LINE__, __func__);
    }
    HAL_HSEM_Release(HSEM_ID_0, 0);
    int32_t timeout = 0xFFFF;
    while ((__HAL_RCC_GET_FLAG(RCC_FLAG_D2CKRDY) == RESET) && (timeout-- > 0))
        ;
    if (timeout < 0) {
        Error_HandlerAt(__FILE__, __LINE__, __func__);
    }
#endif

    // PHYSICAL
    if (!f_phy_init()) {
        LOG_ERROR("Invalid PHY ID; check ETH clocks, MDC/MDIO "
                  "and PHY reset");
        osThreadExit();
        return;
    }
    f_phy_wait_for_link();
    f_phy_show_speed();

    // DATA
    f_data_init();
    f_data_show_mac();

    const uint8_t v_mac[6] = {0x02, 0xA7, 0x3C, 0x91, 0x5E, 0xB8};

    f_data_set_mac(v_mac);
    f_data_show_mac();

    // NETWORK
    network_config_t config = {
        .use_dhcp = false,
        .ip = "192.168.1.21",
        .netmask = "255.255.255.0",
        .gateway = "192.168.1.1",
        .dns = NULL,
    };

    f_network_init(NETWORK_MODE_LAN, &config);

    f_ping(PING_TARGET_IP);
    f_wait_ping(PING_TARGET_IP);

    f_network_checkout();

    // MQTT
    static const app_mqtt_config_t mqtt_config = {
        .broker_hostname = "192.168.1.10",
        .broker_port = APP_MQTT_PLAIN_BROKER_PORT,
        .client_id = "1",
        .keep_alive_s = APP_MQTT_KEEP_ALIVE_S,
        .on_message = f_bms_message,
    };

    int mqtt_result = f_mqtt_init(&mqtt_config);
    if (mqtt_result == APP_MQTT_OK) {
        mqtt_result = f_mqtt_connect();
    }
    if (mqtt_result == APP_MQTT_OK) {
        mqtt_result = f_mqtt_wait_connect();
    }

    f_add_publish_topics();

    f_subscribe_topics(f_bms_subscribe_done);

    /* bms/<bms_id>/cell/<cell_id>/status */
    for (size_t i = 0; i < CELL_COUNT && mqtt_result == APP_MQTT_OK; ++i) {
        char *topic = v_publish_topics[MQTT_PUB_CELL_TELEMETRY_FIRST +
                                       CELL_COUNT + CELL_COUNT / 2U + i];
        mqtt_result =
            f_mqtt_service_publishf(topic, f_bms_publish_done, topic,
                                    "{\"bms_id\":\"%s\",\"cell_id\":\"%s\","
                                    "\"connected\":true,"
                                    "\"charging\":true,"
                                    "\"on_error\":false,"
                                    "\"on_alarm\":true,"
                                    "\"alarm\":\"warning: message\"}",
                                    BMS_ID, v_cell_id_list[i]);
    }

    /* bms/<bms_id>/cell/<cell_id>/event */
    for (size_t i = 0; i < CELL_COUNT && mqtt_result == APP_MQTT_OK; ++i) {
        char *topic =
            v_publish_topics[MQTT_PUB_CELL_TELEMETRY_FIRST + CELL_COUNT +
                             CELL_COUNT / 2U + CELL_COUNT + i];
        mqtt_result = f_mqtt_service_publishf(
            topic, f_bms_publish_done, topic,
            "{\"bms_id\":\"%s\",\"cell_id\":\"%s\","
            "\"type\":\"critical_soh\","
            "\"severity\":\"critical\","
            "\"message\":\"SOH abaixo de 70%%. Bateria em estado crítico.\","
            "\"cycle\":%zu,"
            "\"date\":\"2026-08-26 20:04:24\"}",
            BMS_ID, v_cell_id_list[i], i + 1);
    }
    char *topic = v_publish_topics[MQTT_PUB_BMS_TELEMETRY_INDEX];

    /* bms/<bms_id> */
    mqtt_result = f_mqtt_service_publishf(
        topic, f_bms_publish_done, v_publish_topics[MQTT_PUB_BMS_INDEX],
        "{\"bms_id\":\"%s\",\"cell_count\":%u,\"new_cell\":true}", BMS_ID,
        (unsigned int)CELL_COUNT);

    /* bms/<bms_id>/ota/status */
    mqtt_result = f_mqtt_service_publishf(
        v_publish_topics[MQTT_PUB_BMS_OTA_STATUS_INDEX], f_bms_publish_done,
        v_publish_topics[MQTT_PUB_BMS_OTA_STATUS_INDEX],
        "{\"target_fw_version\":\"1.0.5\","
        "\"last_fw_version\":\"3.6.0\","
        "\"success\":false,"
        "\"message\":\"error during update\"}");

    /* bms/<bms_id>/ota/notify */
    mqtt_result = f_mqtt_service_publishf(
        v_publish_topics[MQTT_PUB_BMS_OTA_NOTIFY_INDEX], f_bms_publish_done,
        v_publish_topics[MQTT_PUB_BMS_OTA_NOTIFY_INDEX],
        "{\"bms_id\":\"%s\",\"ota_notify\":\"ready for download\"}", "BMS_001");

    /* bms/<bms_id>/temp */
    mqtt_result = f_mqtt_service_publishf(
        v_publish_topics[MQTT_PUB_BMS_TEMP_INDEX], f_bms_publish_done,
        v_publish_topics[MQTT_PUB_BMS_TEMP_INDEX],
        "{\"bms_id\":\"%s\","
        "\"cell_ids\":[\"Cell 001\",\"Cell 002\"],"
        "\"temp_id\":\"%s\","
        "\"current_avg_cells_c\":25.09,"
        "\"avg_samples_cells_c\":26.09,"
        "\"samples\":25}",
        BMS_ID, v_temp_id_list[0]);

    /* bms/<bms_id>/temp/<temp_id> */
    for (size_t i = 0; i < (CELL_COUNT / 2U) && mqtt_result == APP_MQTT_OK;
         ++i) {
        char temp_id_str[16];
        snprintf(temp_id_str, sizeof(temp_id_str), "Temp %03zu", i + 1);
        char *temp_topic =
            v_publish_topics[MQTT_PUB_CELL_TELEMETRY_FIRST + CELL_COUNT + i];
        mqtt_result = f_mqtt_service_publishf(
            temp_topic, f_bms_publish_done, temp_topic,
            "{\"bms_id\":\"%s\","
            "\"cell_ids\":[\"Cell %03zu\",\"Cell %03zu\"],"
            "\"temp_id\":\"%s\","
            "\"current_temp_c\":25.09,"
            "\"min_temp_c\":20.0,"
            "\"max_temp_c\":30.09,"
            "\"avg_samples_c\":25.04,"
            "\"samples\":25.00}",
            BMS_ID, i * 2 + 1, i * 2 + 2, temp_id_str);
    }

    /* bms/<bms_id>/config */
    mqtt_result = f_mqtt_service_publishf(
        v_publish_topics[MQTT_PUB_BMS_CONFIG_INDEX], f_bms_publish_done,
        v_publish_topics[MQTT_PUB_BMS_CONFIG_INDEX],
        "{\"overvoltage_protection_v\":5.000,"
        "\"undervoltage_protection_v\":5.000,"
        "\"charge_overcurrent_protection_a\":5.000,"
        "\"discharge_overcurrent_protection_a\":5.000,"
        "\"overtemperature_protection_c\":5.000,"
        "\"undertemperature_protection_c\":5.000}");

    /* USER CODE END 5 */
    while (1) {
        osDelay(2000);
        double voltage_sum = 0.0;
        double voltage_min = SIM_CELL_MAX_V;
        double voltage_max = SIM_CELL_MIN_V;
        double soc_sum = 0.0;
        double soh_sum = 0.0;
        size_t sample_count = 0U;
        /* bms/<bms_id>/cell/<cell_id>/telemetry */
        for (size_t i = 0; i < CELL_COUNT && mqtt_result == APP_MQTT_OK; ++i) {
            const double voltage = simulation_random(SIM_CELL_MIN_V, SIM_CELL_MAX_V);
            const double current = simulation_random(SIM_CURRENT_MIN_A, SIM_CURRENT_MAX_A);
            const double soh = simulation_random(SIM_SOH_MIN_PERCENT, SIM_SOH_MAX_PERCENT);
            const double raw_soc = 100.0 * (voltage - SIM_CELL_MIN_V) /
                                   (SIM_CELL_MAX_V - SIM_CELL_MIN_V);
            const double soc = (double)(uint32_t)(raw_soc * 100.0 + 0.5) / 100.0;
            voltage_sum += voltage;
            soc_sum += soc;
            soh_sum += soh;
            if (voltage < voltage_min) voltage_min = voltage;
            if (voltage > voltage_max) voltage_max = voltage;
            ++sample_count;
            char *topic = v_publish_topics[MQTT_PUB_CELL_TELEMETRY_FIRST + i];
            mqtt_result = f_mqtt_service_publishf(
                topic, f_bms_publish_done, topic,
                "{\"bms_id\":\"%s\",\"cell_id\":\"%s\","
                "\"cell_name\":\"BYD_CELL_FIRST\",\"voltage_v\":%.2f,"
                "\"current_a\":%.2f,\"soh_percent\":%.2f,"
                "\"soc_percent\":%.2f,\"status\":\"active\"}",
                BMS_ID, v_cell_id_list[i], voltage, current, soh, soc);
        }
        /* Publish aggregates only when every cell in this batch was accepted. */
        if (mqtt_result != APP_MQTT_OK || sample_count == 0U ||
            sample_count != CELL_COUNT) {
            continue;
        }
        /* bms/<bms_id>/telemetry */
        char *topic = v_publish_topics[MQTT_PUB_BMS_TELEMETRY_INDEX];
        mqtt_result = f_mqtt_service_publishf(
            topic, f_bms_publish_done, topic,
            "{\"bms_id\":\"%s\","
            "\"battery_specifications\":{\"chemistry\":\"lpf\","
            "\"nominal_voltage_v\":5.0,"
            "\"nominal_capacity_ah\":3.7625,"
            "\"nominal_energy_wh\":1280,"
            "\"max_charging_voltage_v\":5.0,"
            "\"min_charging_voltage_v\":5.0,"
            "\"max_charging_current_a\":5.0,"
            "\"min_charging_current_a\":5.0,"
            "\"countinuous_charging_current_a\":5.0,"
            "\"peak_charging_current_a\":6.0,"
            "\"peak_discharging_current_a\":6.0,"
            "\"max_power_kw\":5.0,"
            "\"internal_resistence_ohm\":6.0},"
            "\"battery_configuration\":{\"number_of_cells\":%u,"
            "\"cell_nominal_voltage_avg_v\":5.0,"
            "\"cell_nominal_capacity_avg_ah\":5.0,"
            "\"max_cell_voltage_avg_v\":%.2f,"
            "\"min_cell_voltage_avg_v\":%.2f,"
            "\"avg_cell_voltage_avg_v\":%.2f,"
            "\"cell_voltage_difference_avg_v\":%.2f},"
            "\"battery_status\":{\"soc\":%.2f,"
            "\"soh\":%.2f}}",
            BMS_ID, (unsigned int)CELL_COUNT,
            voltage_max, voltage_min, voltage_sum / (double)sample_count,
            voltage_max - voltage_min, soc_sum / (double)sample_count,
            soh_sum / (double)sample_count);
    }
}

/* MPU Configuration */

void MPU_Config(void) {
    MPU_Region_InitTypeDef MPU_InitStruct = {0};

    /* Disables the MPU */
    HAL_MPU_Disable();

    /** Initializes and configures the Region and the memory to be protected
     */
    MPU_InitStruct.Enable = MPU_REGION_ENABLE;
    MPU_InitStruct.Number = MPU_REGION_NUMBER0;
    MPU_InitStruct.BaseAddress = 0x0;
    MPU_InitStruct.Size = MPU_REGION_SIZE_4GB;
    MPU_InitStruct.SubRegionDisable = 0x87;
    MPU_InitStruct.TypeExtField = MPU_TEX_LEVEL0;
    MPU_InitStruct.AccessPermission = MPU_REGION_NO_ACCESS;
    MPU_InitStruct.DisableExec = MPU_INSTRUCTION_ACCESS_DISABLE;
    MPU_InitStruct.IsShareable = MPU_ACCESS_SHAREABLE;
    MPU_InitStruct.IsCacheable = MPU_ACCESS_NOT_CACHEABLE;
    MPU_InitStruct.IsBufferable = MPU_ACCESS_NOT_BUFFERABLE;

    HAL_MPU_ConfigRegion(&MPU_InitStruct);
    /* Enables the MPU */
    HAL_MPU_Enable(MPU_HFNMI_PRIVDEF);
}

/**
 * @brief  This function is executed in case of error occurrence.
 * @retval None
 */
void Error_Handler(void) {
    /* USER CODE BEGIN Error_Handler_Debug */
    Error_HandlerAt("unknown", 0U, "Error_Handler");
    /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
 * @brief  Reports the name of the source file and the source line number
 *         where the assert_param error has occurred.
 * @param  file: pointer to the source file name
 * @param  line: assert_param error line source number
 * @retval None
 */
void assert_failed(uint8_t *file, uint32_t line) {
    /* USER CODE BEGIN 6 */
    /* User can add his own implementation to report the file name and line
       number, ex: printf("Wrong parameters value: file %s on line %d\r\n",
       file, line) */
    /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
