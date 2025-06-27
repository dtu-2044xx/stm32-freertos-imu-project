/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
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
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include "fixedPoint.h"
#include "serialAPI.h"
#include "sensorAPI.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
I2C_HandleTypeDef hi2c1;

UART_HandleTypeDef huart2;

/* Definitions for computeTask */
osThreadId_t computeTaskHandle;
const osThreadAttr_t computeTask_attributes = {
  .name = "computeTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for calibrationTask */
osThreadId_t calibrationTaskHandle;
const osThreadAttr_t calibrationTask_attributes = {
  .name = "calibrationTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityHigh,
};
/* Definitions for rxTask */
osThreadId_t rxTaskHandle;
const osThreadAttr_t rxTask_attributes = {
  .name = "rxTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityHigh,
};
/* Definitions for txTask */
osThreadId_t txTaskHandle;
const osThreadAttr_t txTask_attributes = {
  .name = "txTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityAboveNormal,
};
/* Definitions for sensorReadingQ */
osMessageQueueId_t sensorReadingQHandle;
const osMessageQueueAttr_t sensorReadingQ_attributes = {
  .name = "sensorReadingQ"
};
/* Definitions for txQueue */
osMessageQueueId_t txQueueHandle;
const osMessageQueueAttr_t txQueue_attributes = {
  .name = "txQueue"
};
/* Definitions for rxQueue */
osMessageQueueId_t rxQueueHandle;
const osMessageQueueAttr_t rxQueue_attributes = {
  .name = "rxQueue"
};
/* Definitions for commStateMTX */
osMutexId_t commStateMTXHandle;
const osMutexAttr_t commStateMTX_attributes = {
  .name = "commStateMTX"
};
/* Definitions for calibrationSemaphore */
osSemaphoreId_t calibrationSemaphoreHandle;
const osSemaphoreAttr_t calibrationSemaphore_attributes = {
  .name = "calibrationSemaphore"
};

osSemaphoreId_t txSema;

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART2_UART_Init(void);
static void MX_I2C1_Init(void);
void startComputeTask(void *argument);
void calibrateSensorTask(void *argument);
void StartRxTask(void *argument);
void StartTxTask(void *argument);

/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
int _write(int file, char *ptr, int len) {
    HAL_UART_Transmit(&huart2, (uint8_t*) ptr, len, HAL_MAX_DELAY);
    return len;
}


// Communication state-machine with mutex
CSM_MTX_t csmMTX;

// Latest quartenion with mutex
quatMTX_t quatMTX;

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_USART2_UART_Init();
  MX_I2C1_Init();
  /* USER CODE BEGIN 2 */
  initStateMachine(&csmMTX.csm);

  printf("Wait until sensor has started\r\n");
  HAL_Delay(500);
  printf("Done waiting\r\n");

  setUpSensor(&hi2c1);
  serialOpen((SerialHandle_t*) &huart2, NULL, 0);
  /* USER CODE END 2 */

  /* Init scheduler */
  osKernelInitialize();
  /* Create the mutex(es) */
  /* creation of commStateMTX */
  csmMTX.mutex = osMutexNew(&commStateMTX_attributes);
  
  /* creation of Quaternion mutex */
  quatMTX.quatMutex = osMutexNew(NULL);
  quatMTX.quat.w = 1;
  quatMTX.quat.x = 0;
  quatMTX.quat.y = 0;
  quatMTX.quat.z = 0;

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* Create the semaphores(s) */
  /* creation of calibrationSemaphore */
  calibrationSemaphoreHandle = osSemaphoreNew(1, 0, &calibrationSemaphore_attributes);

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  txSema = osSemaphoreNew(1, 0, NULL);
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* Create the queue(s) */
  /* creation of sensorReadingQ */
  sensorReadingQHandle = osMessageQueueNew (16, sizeof(sensorReading_t), &sensorReadingQ_attributes);

  /* creation of txQueue */
  txQueueHandle = osMessageQueueNew (16, sizeof(Message_t), &txQueue_attributes);

  /* creation of rxQueue */
  rxQueueHandle = osMessageQueueNew (32, sizeof(uint8_t), &rxQueue_attributes);

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of computeTask */
  
  computeTaskHandle = osThreadNew(startComputeTask, NULL, &computeTask_attributes);

  /* creation of calibrationTask */
  calibrationTaskHandle = osThreadNew(calibrateSensorTask, NULL, &calibrationTask_attributes);

  /* creation of rxTask */
  rxTaskHandle = osThreadNew(StartRxTask, NULL, &rxTask_attributes);

  /* creation of txTask */
  txTaskHandle = osThreadNew(StartTxTask, &quatMTX, &txTask_attributes);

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
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
  RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL16;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
  PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_I2C1;
  PeriphClkInit.I2c1ClockSelection = RCC_I2C1CLKSOURCE_HSI;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief I2C1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C1_Init(void)
{

  /* USER CODE BEGIN I2C1_Init 0 */

  /* USER CODE END I2C1_Init 0 */

  /* USER CODE BEGIN I2C1_Init 1 */

  /* USER CODE END I2C1_Init 1 */
  hi2c1.Instance = I2C1;
  hi2c1.Init.Timing = 0x2000090E;
  hi2c1.Init.OwnAddress1 = 0;
  hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c1.Init.OwnAddress2 = 0;
  hi2c1.Init.OwnAddress2Masks = I2C_OA2_NOMASK;
  hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Analogue filter
  */
  if (HAL_I2CEx_ConfigAnalogFilter(&hi2c1, I2C_ANALOGFILTER_ENABLE) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Digital filter
  */
  if (HAL_I2CEx_ConfigDigitalFilter(&hi2c1, 0) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C1_Init 2 */

  /* USER CODE END I2C1_Init 2 */

}

/**
  * @brief USART2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART2_UART_Init(void)
{

  /* USER CODE BEGIN USART2_Init 0 */

  /* USER CODE END USART2_Init 0 */

  /* USER CODE BEGIN USART2_Init 1 */

  /* USER CODE END USART2_Init 1 */
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 921600;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
  huart2.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  huart2.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  if (HAL_UART_Init(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART2_Init 2 */

  /* USER CODE END USART2_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
/* USER CODE BEGIN MX_GPIO_Init_1 */
/* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOF_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(LD2_GPIO_Port, LD2_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin : B1_Pin */
  GPIO_InitStruct.Pin = B1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(B1_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : LD2_Pin */
  GPIO_InitStruct.Pin = LD2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(LD2_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : PA10 */
  GPIO_InitStruct.Pin = GPIO_PIN_10;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /* EXTI interrupt init*/
  HAL_NVIC_SetPriority(EXTI15_10_IRQn, 5, 0);
  HAL_NVIC_EnableIRQ(EXTI15_10_IRQn);

/* USER CODE BEGIN MX_GPIO_Init_2 */
/* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin) {
  if (GPIO_Pin == GPIO_PIN_10) {
    sensorReading_t reading;
    getGyroSample(&reading);
    getAccelSample(&reading);
    osMessageQueuePut(sensorReadingQHandle, &reading, 0, 0);
  }
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart) {
  // USART2 is used for the USB communication with a an external PC
	if (huart->Instance == USART2) {
    uint8_t byte;
    serialRead(&byte, 1, 0);
		osMessageQueuePut(rxQueueHandle, &byte, 0, 0);
	}
}

void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart) {
  // USART2 is used for the USB communication with a an external PC
	if (huart->Instance == USART2) {
    // Release this semaphore to let the Tx task know that the bytes were sent
    osSemaphoreRelease(txSema);
  }
}
/* USER CODE END 4 */

/* USER CODE BEGIN Header_startComputeTask */
/**
* @brief Function implementing the computeTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_startComputeTask */
void startComputeTask(void *argument)
{
  /* USER CODE BEGIN 5 */
  /* Infinite loop */
  osSemaphoreAcquire(calibrationSemaphoreHandle, osWaitForever);
  osStatus_t status;
  sensorReading_t reading;
  struct mahonyData mahonyData = {1 << FIX12_SHIFT, 0, 0, 0, 0, 0};
  for(;;) {
    status = osMessageQueueGet(sensorReadingQHandle, &reading, NULL, osWaitForever);
    if (status == osOK) {
      scaleAndCalibrateSensorReading(&reading);
      struct sensorData sensorData = {
        .accelerometerX = reading.ax,
        .accelerometerY = reading.ay,
        .accelerometerZ = reading.az,
        .gyroscopeX = reading.gx,
        .gyroscopeY = reading.gy,
        .gyroscopeZ = reading.gz,
        .magnetometerX = 0,
        .magnetometerY = 0,
        .magnetometerZ = 0,
      };

      mahony(sensorData, &mahonyData);
      osMutexAcquire(quatMTX.quatMutex, osWaitForever);
      quatMTX.quat.w = mahonyData.w;
      quatMTX.quat.x = mahonyData.x;
      quatMTX.quat.y = mahonyData.y;
      quatMTX.quat.z = mahonyData.z;
      osMutexRelease(quatMTX.quatMutex);
    }
  }
  osThreadExit();
  /* USER CODE END 5 */
}

/* USER CODE BEGIN Header_calibrateSensorTask */
/**
* @brief Function implementing the calibrationTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_calibrateSensorTask */
void calibrateSensorTask(void *argument)
{
  /* USER CODE BEGIN calibrateSensorTask */
  sensorReading_t reading;
  int32_t x = 0, y = 0, z = 0;
  uint8_t q = 6;
  resetSensorInterrupt();
  for (uint8_t i = 0; i < 1 << q; i++) {
    if (osMessageQueueGet(sensorReadingQHandle, &reading, NULL, osWaitForever) != osOK) {
      i--;
      continue;
    }
    x += reading.gx;
    y += reading.gy;
    z += reading.gz;
  }
  x >>= q;
  y >>= q;
  z >>= q;
  reading.gx = x;
  reading.gy = y;
  reading.gz = z;
  scaleAndCalibrateSensorReading(&reading);
  setCalibration(reading.gx, reading.gy, reading.gz);
  osSemaphoreRelease(calibrationSemaphoreHandle);
  osThreadExit();
  /* Infinite loop */
  /* USER CODE END calibrateSensorTask */
}

/* USER CODE BEGIN Header_StartRxTask */
/**
* @brief Function implementing the rxTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartRxTask */
void StartRxTask(void *argument)
{
  /* USER CODE BEGIN StartRxTask */
  uint8_t receivedByte;
  osStatus_t status;

  printf("Rx started\r\n");
  /* Infinite loop */
  for(;;)
  {
    status = osMessageQueueGet(rxQueueHandle, &receivedByte, NULL, 2000);

    if (status == osErrorTimeout) {
      osMutexAcquire(csmMTX.mutex, osWaitForever);
      initStateMachine(&csmMTX.csm);
      osMutexRelease(csmMTX.mutex);
    } else if (status == osOK) {
      osMutexAcquire(csmMTX.mutex, osWaitForever);
      uint8_t res = updateStateMachine(&csmMTX.csm, receivedByte);
      osMutexRelease(csmMTX.mutex);

      if (res == 3) {
        powerDownSensor();
      } else if (res == 2) {
        setUpSensor(&hi2c1);
      }
    }
  }
  /* USER CODE END StartRxTask */
}

/* USER CODE BEGIN Header_StartTxTask */
/**
* @brief Function implementing the txTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartTxTask */
void StartTxTask(void *argument)
{
  /* USER CODE BEGIN StartTxTask */
  uint8_t nul[1] = {CommNULL};
  size_t bytesToSend;
  CommState state;
  printf("TxTask started\r\n");
  /* Infinite loop */
  for(;;)
  {
    osDelay(16);
    
    
    if (serialWrite(nul, sizeof(nul)) == 0) {
      osSemaphoreAcquire(txSema, osWaitForever);
    }
    
    osMutexAcquire(csmMTX.mutex, osWaitForever);
    state = csmMTX.csm.state;
    osMutexRelease(csmMTX.mutex);
    
    if (state == RUNNING) {
      osMutexAcquire(quatMTX.quatMutex,osWaitForever);
      Message_t msg = {
        .type = QUATERNIONS_TYPE,
        .payload = {
            .quaternions = {quatMTX.quat.w, quatMTX.quat.x, quatMTX.quat.y, quatMTX.quat.z},
        }
      };
      osMutexRelease(quatMTX.quatMutex);

      uint8_t packet[4 * 4 + HEADERSIZE];
      bytesToSend = sizeof(packet);
      packMessage(&msg, packet, bytesToSend);
      if (serialWrite(packet, bytesToSend) == 0) {
        // Wait until the bytes have been sent
        osSemaphoreAcquire(txSema, osWaitForever);
      HAL_GPIO_TogglePin(LD2_GPIO_Port, LD2_Pin);
      }
    }
  }
  /* USER CODE END StartTxTask */
}

/**
  * @brief  Period elapsed callback in non blocking mode
  * @note   This function is called  when TIM6 interrupt took place, inside
  * HAL_TIM_IRQHandler(). It makes a direct call to HAL_IncTick() to increment
  * a global variable "uwTick" used as application time base.
  * @param  htim : TIM handle
  * @retval None
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  /* USER CODE BEGIN Callback 0 */

  /* USER CODE END Callback 0 */
  if (htim->Instance == TIM6) {
    HAL_IncTick();
  }
  /* USER CODE BEGIN Callback 1 */

  /* USER CODE END Callback 1 */
}

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
