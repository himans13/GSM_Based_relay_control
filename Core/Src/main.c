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

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "stdio.h"
#include "string.h"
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
UART_HandleTypeDef huart1;
UART_HandleTypeDef huart3;

/* USER CODE BEGIN PV */
#define RX_BUF_SIZE 256
uint8_t rxBuf[RX_BUF_SIZE];

#define API_URL "http://89.203.250.49/relaybox_api/poll.php"

//const char jsonData[] =
//"{\"api_key\":\"H6#xZNCrn.v&{gg84wlodp&6e^4K*\","
// "\"mac\":\"AA:BB:CC:DD:EE:FF\","
// "\"relay_count\":3}";
#define JSON_BUF_SIZE 256

#define API_KEY "H6#xZNCrn.v&{gg84wlodp&6e^4K*"

char json[JSON_BUF_SIZE];

uint8_t relay1_state = 0;
uint8_t relay2_state = 0;
uint8_t relay3_state = 0;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART1_UART_Init(void);
static void MX_USART3_UART_Init(void);
/* USER CODE BEGIN PFP */
void clear_rxbuf(void);
void send_at_cmd(const char *cmd, uint32_t timeout);
void parse_relay_status(char *rxBuf);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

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
  MX_USART1_UART_Init();
  MX_USART3_UART_Init();
  /* USER CODE BEGIN 2 */

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  char httpDataCmd[32];

  snprintf(json, sizeof(json),
      "{"
      "\"api_key\":\"%s\","
      "\"mac\":\"%s\","
      "\"fw_version\":\"%s\","
      "\"hostname\":\"%s\","
      "\"device_name\":\"%s\","
      "\"relay_count\":%d"
      "}",
      API_KEY,
      "test_mac",
      "1.0.0",
      "test",
      "RelayBox R3 LTE",
      3
  );

int  json_len = strlen(json);
  /* Send AT command */
//     char cmd[] = "AT\r\n";
//     HAL_UART_Transmit(&huart1, (uint8_t *)cmd, strlen(cmd), 1000);
//
//     /* Receive response (blocking) */
//     HAL_UART_Receive(&huart1, rxBuf, RX_BUF_SIZE, 3000);
//
//     HAL_UART_Transmit(&huart3, (uint8_t*)rxBuf, sizeof(rxBuf), 100);
//
//
//         char cmd4[] = "AT+CPIN?\r\n";
//            HAL_UART_Transmit(&huart1, (uint8_t *)cmd4, strlen(cmd4), 1000);
//
//            /* Receive response (blocking) */
//            HAL_UART_Receive(&huart1, rxBuf, RX_BUF_SIZE, 3000);
//
//            HAL_UART_Transmit(&huart3, (uint8_t*)rxBuf, sizeof(rxBuf), 100);
//
//
//
//         char cmd1[] = "AT+CFUN?\r\n";
//         HAL_UART_Transmit(&huart1, (uint8_t *)cmd1, strlen(cmd1), 1000);
//
//         /* Receive response (blocking) */
//         HAL_UART_Receive(&huart1, rxBuf, RX_BUF_SIZE, 3000);
//
//         HAL_UART_Transmit(&huart3, (uint8_t*)rxBuf, sizeof(rxBuf), 100);
//
//
//
//         char cmd3[] = "AT+CEREG=1\r\n";
//         HAL_UART_Transmit(&huart1, (uint8_t *)cmd3, strlen(cmd3), 1000);
//
//         /* Receive response (blocking) */
//         HAL_UART_Receive(&huart1, rxBuf, RX_BUF_SIZE, 30000);
//
//         HAL_UART_Transmit(&huart3, (uint8_t*)rxBuf, sizeof(rxBuf), 100);


         HAL_Delay(3000);   // Modem power-up delay

         /* ================= MODEM BASIC ================= */
         send_at_cmd("AT\r\n", 2000);
         send_at_cmd("ATE0\r\n", 2000);
         send_at_cmd("AT+CFUN=1\r\n", 5000);
         send_at_cmd("AT+CPIN?\r\n", 5000);

         /* Wait for network */
         send_at_cmd("AT+CEREG=1\r\n", 2000);
         send_at_cmd("AT+CEREG?\r\n", 5000);

         /* ================= APN SETUP ================= */
         send_at_cmd("AT+CGDCONT=1,\"IP\",\"airtelgprs.com\"\r\n", 3000);
         send_at_cmd("AT+CGACT=1,1\r\n", 10000);
         send_at_cmd("AT+CGPADDR=1\r\n", 3000);

         HAL_Delay(5000);

         /* ================= HTTP POST ================= */
         send_at_cmd("AT+CNMI=0,0,0,0,0\r\n", 2000);   // Disable SMS URC

         send_at_cmd("AT+HTTPINIT\r\n", 3000);
         send_at_cmd("AT+HTTPPARA=\"CID\",1\r\n", 2000);

         send_at_cmd(
             "AT+HTTPPARA=\"URL\",\"http://89.203.250.49/relaybox_api/poll.php\"\r\n",
             5000
         );

         send_at_cmd(
             "AT+HTTPPARA=\"CONTENT\",\"application/json\"\r\n",
             2000
         );

         snprintf(httpDataCmd, sizeof(httpDataCmd),
                  "AT+HTTPDATA=%d,10000\r\n",
                  json_len);

         send_at_cmd(httpDataCmd, 5000);
         send_at_cmd(json, 10000);

         /* ---- HTTP ACTION ---- */
         send_at_cmd("AT+HTTPACTION=1\r\n", 30000);

         /* ---- Parse HTTPACTION from rxBuf ---- */
         int http_method = 0;
         int http_status = 0;
         int http_len    = 0;

         char *p = strstr(rxBuf, "+HTTPACTION:");

         if (p &&
             sscanf(p, "+HTTPACTION: %d,%d,%d",
                    &http_method, &http_status, &http_len) == 3)
         {
             if (http_status == 200 && http_len > 0)
             {
                 char httpReadCmd[32];

                 snprintf(httpReadCmd, sizeof(httpReadCmd),
                          "AT+HTTPREAD=0,%d\r\n",
                          http_len);

                 send_at_cmd(httpReadCmd, 5000);

                 /* ---- THIS WILL NOW WORK ---- */
                 parse_relay_status(rxBuf);
             }
         }



     //

  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
	  HAL_Delay(1000);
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

  /** Configure the main internal regulator output voltage
  */
  if (HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_MSI;
  RCC_OscInitStruct.MSIState = RCC_MSI_ON;
  RCC_OscInitStruct.MSICalibrationValue = 0;
  RCC_OscInitStruct.MSIClockRange = RCC_MSIRANGE_6;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_MSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief USART1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART1_UART_Init(void)
{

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
  if (HAL_UART_Init(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_SetTxFifoThreshold(&huart1, UART_TXFIFO_THRESHOLD_1_8) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_SetRxFifoThreshold(&huart1, UART_RXFIFO_THRESHOLD_1_8) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_DisableFifoMode(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART1_Init 2 */

  /* USER CODE END USART1_Init 2 */

}

/**
  * @brief USART3 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART3_UART_Init(void)
{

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
  if (HAL_UART_Init(&huart3) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_SetTxFifoThreshold(&huart3, UART_TXFIFO_THRESHOLD_1_8) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_SetRxFifoThreshold(&huart3, UART_RXFIFO_THRESHOLD_1_8) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_DisableFifoMode(&huart3) != HAL_OK)
  {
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
static void MX_GPIO_Init(void)
{
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
/* ================= HELPER FUNCTIONS ================= */

void clear_rxbuf(void)
{
    memset(rxBuf, 0, RX_BUF_SIZE);
}

void send_at_cmd(const char *cmd, uint32_t timeout)
{
    clear_rxbuf();

    /* Send to modem */
    HAL_UART_Transmit(&huart1, (uint8_t *)cmd, strlen(cmd), 1000);

    /* Receive response (blocking) */
    HAL_UART_Receive(&huart1, (uint8_t *)rxBuf, RX_BUF_SIZE, timeout);

    /* Print response to debug UART */
    HAL_UART_Transmit(&huart3, (uint8_t *)rxBuf, strlen(rxBuf), 1000);
}

void parse_relay_status(char *rxBuf)
{
    char *json_start = strchr(rxBuf, '{');
    char *json_end   = strrchr(rxBuf, '}');

    if (!json_start || !json_end || json_end <= json_start)
        return;

    *(json_end + 1) = '\0';

    if (strstr(json_start, "\"status\":\"ok\"") == NULL)
        return;

    uint8_t relay1_state = 0;
    uint8_t relay2_state = 0;
    uint8_t relay3_state = 0;

    char *r1 = strstr(json_start, "\"relay1\":");
    char *r2 = strstr(json_start, "\"relay2\":");
    char *r3 = strstr(json_start, "\"relay3\":");

    if (r1) relay1_state = atoi(r1 + 9);
    if (r2) relay2_state = atoi(r2 + 9);
    if (r3) relay3_state = atoi(r3 + 9);

    /* DEBUG CONFIRMATION */
    char dbg[64];
    snprintf(dbg, sizeof(dbg),
             "R1=%d R2=%d R3=%d\r\n",
             relay1_state, relay2_state, relay3_state);
    HAL_UART_Transmit(&huart3, (uint8_t*)dbg, strlen(dbg), 1000);

//    /* APPLY TO GPIO */
//    HAL_GPIO_WritePin(RELAY1_GPIO_Port, RELAY1_Pin,
//                      relay1_state ? GPIO_PIN_SET : GPIO_PIN_RESET);
//    HAL_GPIO_WritePin(RELAY2_GPIO_Port, RELAY2_Pin,
//                      relay2_state ? GPIO_PIN_SET : GPIO_PIN_RESET);
//    HAL_GPIO_WritePin(RELAY3_GPIO_Port, RELAY3_Pin,
//                      relay3_state ? GPIO_PIN_SET : GPIO_PIN_RESET);
}


/* USER CODE END 4 */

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
#ifdef USE_FULL_ASSERT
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
