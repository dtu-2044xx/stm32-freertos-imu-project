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
#include "ansi.h"
#include "sensorFusion.h"
#include "fixedPoint.h"
#include "communication.h"
#include "serial.h"
#include "timer.h"
#include "sensorAPI.h"
#include "sensorHAL.h"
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
// Contains the most recently received byte
uint8_t g_uart_rx_byte;
typedef struct {
  CommStateMachine_t csm;
  osMutexId_t mutex;
} CSM_MTX_t;
CSM_MTX_t csmMTX;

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

  clrscr();
  printf("Wait until sensor has started\r\n");
  HAL_Delay(500);
  printf("Done waiting\r\n");

  setUpSensor(&hi2c1);
  /* USER CODE END 2 */

  /* Init scheduler */
  osKernelInitialize();
  /* Create the mutex(es) */
  /* creation of commStateMTX */
  csmMTX.mutex = osMutexNew(&commStateMTX_attributes);

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* Create the semaphores(s) */
  /* creation of calibrationSemaphore */
  calibrationSemaphoreHandle = osSemaphoreNew(1, 0, &calibrationSemaphore_attributes);

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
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
  static computeQuaternionsArguments_t computeQuaternionsArguments;
  computeQuaternionsArguments.calibrationSemaphoreID = calibrationSemaphoreHandle;
  computeQuaternionsArguments.sensorReadingQueueID = sensorReadingQHandle;
  computeQuaternionsArguments.transmitterQueueID = txQueueHandle;
  computeQuaternionsArguments.quatMutex = osMutexNew(NULL);
  computeQuaternionsArguments.quat.w = 1;
  computeQuaternionsArguments.quat.x = 0;
  computeQuaternionsArguments.quat.y = 0;
  computeQuaternionsArguments.quat.z = 0;
  computeTaskHandle = osThreadNew(startComputeTask, &computeQuaternionsArguments, &computeTask_attributes);

  /* creation of calibrationTask */
  static calibrateSensorArguments_t calibrateSensorArguments;
  calibrateSensorArguments.messageQueueID = sensorReadingQHandle;
  calibrateSensorArguments.semaphoreID = calibrationSemaphoreHandle;
  calibrationTaskHandle = osThreadNew(calibrateSensorTask, &calibrateSensorArguments, &calibrationTask_attributes);

  /* creation of rxTask */
  rxTaskHandle = osThreadNew(StartRxTask, NULL, &rxTask_attributes);

  /* creation of txTask */
  txTaskHandle = osThreadNew(StartTxTask, &computeQuaternionsArguments, &txTask_attributes);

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
    readGyro(&reading);
    readAccel(&reading);
    osMessageQueuePut(sensorReadingQHandle, &reading, 0, 0);
  }
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart) {
  // USART2 is used for the USB communication with a an external PC
	if (huart->Instance == USART2) {
    // The UART peripheral has placed the byte in g_uart_rx_byte, put its value into the Rx queue
		osMessageQueuePut(rxQueueHandle, &g_uart_rx_byte, 0, 0);
    // Tell the UART peripheral that the Nucleo is ready for the next byte
		HAL_UART_Receive_IT(&huart2, &g_uart_rx_byte, 1);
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
  computeQuaternionsArguments_t* arguments = (computeQuaternionsArguments_t*) argument;
  /* Infinite loop */
  osSemaphoreAcquire(arguments->calibrationSemaphoreID, osWaitForever);
  osStatus_t status;
  sensorReading_t reading;
  struct mahonyData md = {1 << FIX12_SHIFT, 0, 0, 0, 0, 0};
  for(;;) {
    status = osMessageQueueGet(arguments->sensorReadingQueueID, &reading, NULL, osWaitForever);
    if (status == osOK) {
      scaleAndCalibrateSensorReading(&reading);

      //printReadings(reading);
      struct sensorData sd = {
        .accelerometerX = reading.ax >> 4,
        .accelerometerY = reading.ay >> 4,
        .accelerometerZ = reading.az >> 4,
        .gyroscopeX = (reading.gx >> 4) / DEG_TO_RAD,
        .gyroscopeY = (reading.gy >> 4) / DEG_TO_RAD,
        .gyroscopeZ = (reading.gz >> 4) / DEG_TO_RAD,
        .magnemometerX = 0 >> 4,
        .magnemometerY = 0 >> 4,
        .magnemometerZ = 0 >> 4,
      };
      //printSensorData(sd);
      mahony(sd, &md);
      //printQuaternion(md);
      osMutexAcquire(arguments->quatMutex, osWaitForever);
      arguments->quat.w = md.w;
      arguments->quat.x = md.x;
      arguments->quat.y = md.y;
      arguments->quat.z = md.z;
      osMutexRelease(arguments->quatMutex);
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
  calibrateSensorArguments_t* arguments = (calibrateSensorArguments_t*) argument;
  sensorReading_t reading;
  int32_t x = 0, y = 0, z = 0;
  uint8_t q = 6;
  clearInterruptFlag();
  for (uint8_t i = 0; i < 1 << q; i++) {
    if (osMessageQueueGet(arguments->messageQueueID, &reading, NULL, osWaitForever) != osOK) {
      i--;
      continue;
    }
    x += reading.gx >> q;
    y += reading.gy >> q;
    z += reading.gz >> q;
  }
  setCalibration(x, y, z);
  osSemaphoreRelease(arguments->semaphoreID);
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

  // Tell the UART peripheral that the Nucleo is ready for the next byte
  HAL_UART_Receive_IT(&huart2, &g_uart_rx_byte, 1);
  printf("Rx started\r\n");
  /* Infinite loop */
  for(;;)
  {
    status = osMessageQueueGet(rxQueueHandle, &receivedByte, NULL, osWaitForever);

    if (status == osOK) {
      osMutexAcquire(csmMTX.mutex, osWaitForever);
      updateStateMachine(&csmMTX.csm, receivedByte);
      osMutexRelease(csmMTX.mutex);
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
  computeQuaternionsArguments_t* args = (computeQuaternionsArguments_t*) argument;
  osStatus_t status;
  uint8_t nul[1] = {CommNULL};
  uint8_t fct[1] = {CommFCT};
  Message_t msg;
  uint8_t counter = 0;
  size_t bytesToSend;
  CommState state;
  printf("TxTask started\r\n");
  /* Infinite loop */
  for(;;)
  {
    osDelay(32);

    serialWrite(&huart2, nul, sizeof(nul));
    serialWrite(&huart2, fct, sizeof(fct));

    osMutexAcquire(csmMTX.mutex, osWaitForever);
    state = csmMTX.csm.state;
    osMutexRelease(csmMTX.mutex);
    
    if (state == RUNNING) {
      osMutexAcquire(args->quatMutex,osWaitForever);
      Message_t msg = {
        .type = QUATERNIONS_TYPE,
        .payload = {
            .quaternions = {args->quat.w, args->quat.x, args->quat.y, args->quat.z},
        }
      };
      osMutexRelease(args->quatMutex);

      uint8_t packet[4 * 4 + HEADERSIZE];
      bytesToSend = sizeof(packet);
      packMessage(&msg, packet, bytesToSend);
      serialWrite(&huart2, packet, bytesToSend);
      HAL_GPIO_TogglePin(LD2_GPIO_Port, LD2_Pin);
    }

    /*
    status = osMessageQueueGet(txQueueHandle, &msg, NULL, 1000); 
    
    if (status == osErrorTimeout || counter == 3) {
      counter = 0;
      serialWrite(&huart2, nul, sizeof(nul));
      serialWrite(&huart2, fct, sizeof(fct));
    } else if (status == osOK) {
      // Calculate packet size
      uint8_t packet[4 * 4 + HEADERSIZE];
      bytesToSend = sizeof(packet);
      // size_t availableFCT = 0;
      
      // Wait until enough FCT
      printf("Tx waiting for FCT\r\n");
      while (availableFCT*8 < bytesToSend){
        osMutexAcquire(csmMTX.mutex, osWaitForever);
        availableFCT = csmMTX.csm.destinationTokens;
        osMutexRelease(csmMTX.mutex);
      }
      
      // Deduct FCT
      osMutexAcquire(csmMTX.mutex, osWaitForever);
      csmMTX.csm.destinationTokens -= bytesToSend/8;
      osMutexRelease(csmMTX.mutex);
      
      // Pack and send message
      packMessage(&msg, packet, bytesToSend);
      serialWrite(&huart2, packet, bytesToSend);
      HAL_GPIO_TogglePin(LD2_GPIO_Port, LD2_Pin);
      counter++;
    }
    */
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
