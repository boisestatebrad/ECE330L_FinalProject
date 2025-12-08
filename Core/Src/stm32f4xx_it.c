/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    stm32f4xx_it.c
  * @brief   Interrupt Service Routines.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2022 STMicroelectronics.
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
#include "stm32f4xx_it.h"
#include "seg7.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN TD */

/* USER CODE END TD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN PFP */

extern void Update_Display(int index);

/* USER CODE END PFP */


/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/* External variables --------------------------------------------------------*/
extern HCD_HandleTypeDef hhcd_USB_OTG_FS;
extern TIM_HandleTypeDef htim7;
/* USER CODE BEGIN EV */

/* USER CODE END EV */

/******************************************************************************/
/*           Cortex-M4 Processor Interruption and Exception Handlers          */
/******************************************************************************/
/**
  * @brief This function handles Non maskable interrupt.
  */
void NMI_Handler(void)
{
  /* USER CODE BEGIN NonMaskableInt_IRQn 0 */

  /* USER CODE END NonMaskableInt_IRQn 0 */
  /* USER CODE BEGIN NonMaskableInt_IRQn 1 */
  while (1)
  {
  }
  /* USER CODE END NonMaskableInt_IRQn 1 */
}

/**
  * @brief This function handles Hard fault interrupt.
  */
void HardFault_Handler(void)
{
  /* USER CODE BEGIN HardFault_IRQn 0 */

  /* USER CODE END HardFault_IRQn 0 */
  while (1)
  {
    /* USER CODE BEGIN W1_HardFault_IRQn 0 */
    /* USER CODE END W1_HardFault_IRQn 0 */
  }
}

/**
  * @brief This function handles Memory management fault.
  */
void MemManage_Handler(void)
{
  /* USER CODE BEGIN MemoryManagement_IRQn 0 */

  /* USER CODE END MemoryManagement_IRQn 0 */
  while (1)
  {
    /* USER CODE BEGIN W1_MemoryManagement_IRQn 0 */
    /* USER CODE END W1_MemoryManagement_IRQn 0 */
  }
}

/**
  * @brief This function handles Pre-fetch fault, memory access fault.
  */
void BusFault_Handler(void)
{
  /* USER CODE BEGIN BusFault_IRQn 0 */

  /* USER CODE END BusFault_IRQn 0 */
  while (1)
  {
    /* USER CODE BEGIN W1_BusFault_IRQn 0 */
    /* USER CODE END W1_BusFault_IRQn 0 */
  }
}

/**
  * @brief This function handles Undefined instruction or illegal state.
  */
void UsageFault_Handler(void)
{
  /* USER CODE BEGIN UsageFault_IRQn 0 */

  /* USER CODE END UsageFault_IRQn 0 */
  while (1)
  {
    /* USER CODE BEGIN W1_UsageFault_IRQn 0 */
    /* USER CODE END W1_UsageFault_IRQn 0 */
  }
}

/**
  * @brief This function handles System service call via SWI instruction.
  */
void SVC_Handler(void)
{
  /* USER CODE BEGIN SVCall_IRQn 0 */

  /* USER CODE END SVCall_IRQn 0 */
  /* USER CODE BEGIN SVCall_IRQn 1 */

  /* USER CODE END SVCall_IRQn 1 */
}

/**
  * @brief This function handles Debug monitor.
  */
void DebugMon_Handler(void)
{
  /* USER CODE BEGIN DebugMonitor_IRQn 0 */

  /* USER CODE END DebugMonitor_IRQn 0 */
  /* USER CODE BEGIN DebugMonitor_IRQn 1 */

  /* USER CODE END DebugMonitor_IRQn 1 */
}

/**
  * @brief This function handles Pendable request for system service.
  */
void PendSV_Handler(void)
{
  /* USER CODE BEGIN PendSV_IRQn 0 */

  /* USER CODE END PendSV_IRQn 0 */
  /* USER CODE BEGIN PendSV_IRQn 1 */

  /* USER CODE END PendSV_IRQn 1 */
}

/**
  * @brief This function handles System tick timer.
  */
void SysTick_Handler(void)
{
    COUNT++;         // Increment note duration counter
    Vibrato_Count++; // Increment the note vibrato effect counter
    if (Score_Display_Time > 0) {
    	--Score_Display_Time;
    	if (Score_Display_Time == 0) {
    		Animate_On = 0;
    		Music_ON = 1;
    	}
    }

    /* This code applies vibrato to the current note that is playing  */
    if (Vibrato_Count >= Vibrato_Rate)
    {
        Vibrato_Count = 0;
        if (Song[INDEX].note > 0)
        {
            Song[INDEX].note += Vibrato_Depth;
            if (Song[INDEX].note > (Save_Note + Vibrato_Depth))
            {
                Song[INDEX].note = Save_Note - Vibrato_Depth;
            }
        }
    }

    // Handle 7-seg animation / scrolling (startup / game over text)
    if (Animate_On > 0)
    {
        Delay_counter++;
        if (Delay_counter > Delay_msec)
        {
        	Delay_counter = 0;

            // Write 8 chars to the 7-seg display
            Seven_Segment_Digit(7, *(Message_Pointer),   0);
            Seven_Segment_Digit(6, *(Message_Pointer+1), 0);
            Seven_Segment_Digit(5, *(Message_Pointer+2), 0);
            Seven_Segment_Digit(4, *(Message_Pointer+3), 0);
            Seven_Segment_Digit(3, *(Message_Pointer+4), 0);
            Seven_Segment_Digit(2, *(Message_Pointer+5), 0);
            Seven_Segment_Digit(1, *(Message_Pointer+6), 0);
            Seven_Segment_Digit(0, *(Message_Pointer+7), 0);

            // Move window one character to the right in the message
            Message_Pointer++;

            // If we've reached the end (minus 8 chars), wrap back to the start
            if ((Message_Pointer - Save_Pointer) >= (Message_Length - 8))
            {
                Message_Pointer = Save_Pointer;
            }
        }
    }

    // GAME MODE: refresh display every SysTick using current paddle + note
    if (Started && (Animate_On == 0))
    {
    	Update_Display(INDEX);
    }

    HAL_IncTick();
}


/******************************************************************************/
/* STM32F4xx Peripheral Interrupt Handlers                                    */
/* Add here the Interrupt Handlers for the used peripherals.                  */
/* For the available peripheral interrupt handler names,                      */
/* please refer to the startup file (startup_stm32f4xx.s).                    */
/******************************************************************************/

/**
  * @brief This function handles TIM7 global interrupt.
  */
void TIM7_IRQHandler(void)
{
  /* USER CODE BEGIN TIM7_IRQn 0 */

	/* Increment TONE counter and dimming ramp counter */
	TONE++;
	ramp++;

	/* This code plays the song from the song array structure */
	if ((Music_ON > 0) && (Song[INDEX].note > 0) && (COUNT < Play_Duration))
	{

		if (Song[INDEX].note <= TONE)
		{
			GPIOD->ODR ^= 1 & Hit_Note;
			TONE = 0;
		}
	}
	else if ((Music_ON > 0) && COUNT >= Duration)
	{
	    COUNT = 0;
	    TONE  = 0;
	    if (!(Song[INDEX].end))
	    {
	        INDEX++;
	        SetupDuration();
	        Save_Note = Song[INDEX].note;

	        // Update Guitar Hero display for current + next 3 notes
	        Game_Score += Hit_Note;
	        Misses += !Hit_Note;
	        Update_Display(INDEX);
	    } else {
	    	INDEX = 0;
	    	Play_Speed -= 0.1f;
	    	if (Play_Speed < 0.33f) {
	    		Play_Speed = 0.33f;
	    	}
	    	COUNT     = 0;
	    	TONE      = 0;
	    	Save_Note = Song[0].note;
	    	Music_ON = 0;
	    	Score_Display_Time = 5000;

	    	Animate_On = 1;
        Delay_counter   = 200;     // reset counter
	    	Delay_msec      = 200;   // scroll speed


	    	static char msg[] = {SPACE, SPACE, SPACE, SPACE, SPACE, SPACE, SPACE, CHAR_S, CHAR_C, CHAR_O, CHAR_R, CHAR_E, SPACE, SPACE, SPACE, SPACE, SPACE, SPACE, SPACE, SPACE, SPACE, SPACE, SPACE, SPACE};
	    	int score_base = 13;


	    	if (Misses > MISSMAX) {
	    		  Score_Display_Time = -1;
	    		  msg[5] = CHAR_G;
	    		  msg[6] = CHAR_A;
	    		  msg[7] = CHAR_M;
	    		  msg[8] = CHAR_E;
	    		  msg[9] = SPACE;
	    		  msg[10] = CHAR_O;
	    		  msg[11] = CHAR_V;
	    		  msg[12] = CHAR_E;
	    		  msg[13] = CHAR_R;
	    		  score_base = 15;
	      }
	    	msg[score_base + 0] = (Game_Score / 1000) % 10;
	    		    	msg[score_base + 1] = (Game_Score / 100) % 10;
	    		    	msg[score_base + 2] = (Game_Score / 10) % 10;
	    		    	msg[score_base + 3] = (Game_Score / 1) % 10;
	    	Misses = -1;
	    	Message_Pointer = msg;
	    	Save_Pointer    = msg;
	    	Message_Length  = sizeof(msg);
	    }
	}
	else if (Music_ON == 0)
		{
			TONE = 0;
			COUNT = 0;
		}


	/* This code dims the RGB LEDs using PWM */
	if (DIM_Enable > 0)
	{
		if (RED_BRT <= ramp)
		{
			GPIOD->ODR |= (1 << 15);
		}
		else
		{
			GPIOD->ODR &= ~(1 << 15);
		}
		if (BLUE_BRT <= ramp)
		{
			GPIOD->ODR |= (1 << 14);
		}
		else
		{
			GPIOD->ODR &= ~(1 << 14);
		}
		if (GREEN_BRT <= ramp)
		{
			GPIOD->ODR |= (1 << 13);
		}
		else
		{
			GPIOD->ODR &= ~(1 << 13);
		}
	}
  /* USER CODE END TIM7_IRQn 0 */
  HAL_TIM_IRQHandler(&htim7);
  /* USER CODE BEGIN TIM7_IRQn 1 */

  /* USER CODE END TIM7_IRQn 1 */
}

/**
  * @brief This function handles USB On The Go FS global interrupt.
  */
void OTG_FS_IRQHandler(void)
{
  /* USER CODE BEGIN OTG_FS_IRQn 0 */

  /* USER CODE END OTG_FS_IRQn 0 */
  HAL_HCD_IRQHandler(&hhcd_USB_OTG_FS);
  /* USER CODE BEGIN OTG_FS_IRQn 1 */

  /* USER CODE END OTG_FS_IRQn 1 */
}

/* USER CODE BEGIN 1 */

/* USER CODE END 1 */
