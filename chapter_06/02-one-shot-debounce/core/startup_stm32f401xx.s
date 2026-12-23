.syntax unified
.cpu cortex-m4
.fpu fpv4-sp-d16
.thumb

.extern SystemInit
.extern main

.global Reset_Handler

.section .isr_vector, "a", %progbits
.type g_pfnVectors, %object

g_pfnVectors:
    /* Cortex-M core exceptions */
    .word _estack
    .word Reset_Handler
    .word NMI_Handler                    /* NMI */
    .word HardFault_Handler              /* HardFault */
    .word MemManage_Handler              /* MemManage */
    .word BusFault_Handler               /* BusFault */
    .word UsageFault_Handler             /* UsageFault */
    .word 0                              /* Reserved */
    .word 0                              /* Reserved */
    .word 0                              /* Reserved */
    .word 0                              /* Reserved */
    .word SVC_Handler                    /* SVCall */
    .word DebugMon_Handler               /* DebugMonitor */
    .word 0                              /* Reserved */
    .word PendSV_Handler                 /* PendSV */
    .word SysTick_Handler                /* SysTick */

    /* External interrupts */
    .word WWDG_IRQHandler                /* 0  */
    .word PVD_IRQHandler                 /* 1  */
    .word TAMP_STAMP_IRQHandler          /* 2  */
    .word RTC_WKUP_IRQHandler            /* 3  */
    .word FLASH_IRQHandler               /* 4  */
    .word RCC_IRQHandler                 /* 5  */
    .word EXTI0_IRQHandler               /* 6  */
    .word EXTI1_IRQHandler               /* 7  */
    .word EXTI2_IRQHandler               /* 8  */
    .word EXTI3_IRQHandler               /* 9  */
    .word EXTI4_IRQHandler               /* 10 */
    .word DMA1_Stream0_IRQHandler        /* 11 */
    .word DMA1_Stream1_IRQHandler        /* 12 */
    .word DMA1_Stream2_IRQHandler        /* 13 */
    .word DMA1_Stream3_IRQHandler        /* 14 */
    .word DMA1_Stream4_IRQHandler        /* 15 */
    .word DMA1_Stream5_IRQHandler        /* 16 */
    .word DMA1_Stream6_IRQHandler        /* 17 */
    .word ADC_IRQHandler                 /* 18 */
    .word 0                              /* 19 Reserved */
    .word 0                              /* 20 Reserved */
    .word 0                              /* 21 Reserved */
    .word 0                              /* 22 Reserved */
    .word EXTI9_5_IRQHandler             /* 23 */
    .word TIM1_BRK_TIM9_IRQHandler       /* 24 */
    .word TIM1_UP_TIM10_IRQHandler       /* 25 */
    .word TIM1_TRG_COM_TIM11_IRQHandler  /* 26 */
    .word TIM1_CC_IRQHandler             /* 27 */
    .word TIM2_IRQHandler                /* 28 */
    .word TIM3_IRQHandler                /* 29 */
    .word TIM4_IRQHandler                /* 30 */
    .word I2C1_EV_IRQHandler             /* 31 */
    .word I2C1_ER_IRQHandler             /* 32 */
    .word I2C2_EV_IRQHandler             /* 33 */
    .word I2C2_ER_IRQHandler             /* 34 */
    .word SPI1_IRQHandler                /* 35 */
    .word SPI2_IRQHandler                /* 36 */
    .word USART1_IRQHandler              /* 37 */
    .word USART2_IRQHandler              /* 38 */
    .word 0                              /* 39 Reserved */
    .word EXTI15_10_IRQHandler           /* 40 */
    .word RTC_Alarm_IRQHandler           /* 41 */
    .word OTG_FS_WKUP_IRQHandler         /* 42 */
    .word 0                              /* 43 Reserved */
    .word 0                              /* 44 Reserved */
    .word 0                              /* 45 Reserved */
    .word 0                              /* 46 Reserved */
    .word DMA1_Stream7_IRQHandler        /* 47 */
    .word 0                              /* 48 Reserved */
    .word SDIO_IRQHandler                /* 49 */
    .word TIM5_IRQHandler                /* 50 */
    .word SPI3_IRQHandler                /* 51 */
    .word 0                              /* 52 Reserved */
    .word 0                              /* 53 Reserved */
    .word 0                              /* 54 Reserved */
    .word 0                              /* 55 Reserved */
    .word DMA2_Stream0_IRQHandler        /* 56 */
    .word DMA2_Stream1_IRQHandler        /* 57 */
    .word DMA2_Stream2_IRQHandler        /* 58 */
    .word DMA2_Stream3_IRQHandler        /* 59 */
    .word DMA2_Stream4_IRQHandler        /* 60 */
    .word 0                              /* 61 Reserved */
    .word 0                              /* 62 Reserved */
    .word 0                              /* 63 Reserved */
    .word 0                              /* 64 Reserved */
    .word 0                              /* 65 Reserved */
    .word 0                              /* 66 Reserved */
    .word OTG_FS_IRQHandler              /* 67 */
    .word DMA2_Stream5_IRQHandler        /* 68 */
    .word DMA2_Stream6_IRQHandler        /* 69 */
    .word DMA2_Stream7_IRQHandler        /* 70 */
    .word USART6_IRQHandler              /* 71 */
    .word I2C3_EV_IRQHandler             /* 72 */
    .word I2C3_ER_IRQHandler             /* 73 */
    .word 0                              /* 74 Reserved */
    .word 0                              /* 75 Reserved */
    .word 0                              /* 76 Reserved */
    .word 0                              /* 77 Reserved */
    .word 0                              /* 78 Reserved */
    .word 0                              /* 79 Reserved */
    .word 0                              /* 80 Reserved */
    .word FPU_IRQHandler                 /* 81 */
    .word 0                              /* 82 Reserved */
    .word 0                              /* 83 Reserved */
    .word SPI4_IRQHandler                /* 84 */

.size g_pfnVectors, . - g_pfnVectors

.section .text.Reset_Handler
.type Reset_Handler, %function

Reset_Handler:

    /* Copy .data from FLASH to RAM */
    ldr r0, =_sidata
    ldr r1, =_sdata
    ldr r2, =_edata

1:
    cmp r1, r2
    bge 2f

    ldr r3, [r0]
    str r3, [r1]

    adds r0, #4
    adds r1, #4

    b 1b

2:
    /* Zero-initialize .bss */
    ldr r1, =_sbss
    ldr r2, =_ebss
    movs r3, #0

3:
    cmp r1, r2
    bge 4f

    str r3, [r1]
    adds r1, #4

    b 3b

4:
    bl SystemInit
    bl main

5:
    b 5b

.size Reset_Handler, . - Reset_Handler

.section .text.Default_Handler
.type Default_Handler, %function

Default_Handler:

1:
    b 1b

.size Default_Handler, . - Default_Handler

/*
 * Every handler is a weak alias of Default_Handler. Defining a C function
 * with the same name overrides the alias at link time.
 */
.weak NMI_Handler
.thumb_set NMI_Handler, Default_Handler
.weak HardFault_Handler
.thumb_set HardFault_Handler, Default_Handler
.weak MemManage_Handler
.thumb_set MemManage_Handler, Default_Handler
.weak BusFault_Handler
.thumb_set BusFault_Handler, Default_Handler
.weak UsageFault_Handler
.thumb_set UsageFault_Handler, Default_Handler
.weak SVC_Handler
.thumb_set SVC_Handler, Default_Handler
.weak DebugMon_Handler
.thumb_set DebugMon_Handler, Default_Handler
.weak PendSV_Handler
.thumb_set PendSV_Handler, Default_Handler
.weak SysTick_Handler
.thumb_set SysTick_Handler, Default_Handler
.weak WWDG_IRQHandler
.thumb_set WWDG_IRQHandler, Default_Handler
.weak PVD_IRQHandler
.thumb_set PVD_IRQHandler, Default_Handler
.weak TAMP_STAMP_IRQHandler
.thumb_set TAMP_STAMP_IRQHandler, Default_Handler
.weak RTC_WKUP_IRQHandler
.thumb_set RTC_WKUP_IRQHandler, Default_Handler
.weak FLASH_IRQHandler
.thumb_set FLASH_IRQHandler, Default_Handler
.weak RCC_IRQHandler
.thumb_set RCC_IRQHandler, Default_Handler
.weak EXTI0_IRQHandler
.thumb_set EXTI0_IRQHandler, Default_Handler
.weak EXTI1_IRQHandler
.thumb_set EXTI1_IRQHandler, Default_Handler
.weak EXTI2_IRQHandler
.thumb_set EXTI2_IRQHandler, Default_Handler
.weak EXTI3_IRQHandler
.thumb_set EXTI3_IRQHandler, Default_Handler
.weak EXTI4_IRQHandler
.thumb_set EXTI4_IRQHandler, Default_Handler
.weak DMA1_Stream0_IRQHandler
.thumb_set DMA1_Stream0_IRQHandler, Default_Handler
.weak DMA1_Stream1_IRQHandler
.thumb_set DMA1_Stream1_IRQHandler, Default_Handler
.weak DMA1_Stream2_IRQHandler
.thumb_set DMA1_Stream2_IRQHandler, Default_Handler
.weak DMA1_Stream3_IRQHandler
.thumb_set DMA1_Stream3_IRQHandler, Default_Handler
.weak DMA1_Stream4_IRQHandler
.thumb_set DMA1_Stream4_IRQHandler, Default_Handler
.weak DMA1_Stream5_IRQHandler
.thumb_set DMA1_Stream5_IRQHandler, Default_Handler
.weak DMA1_Stream6_IRQHandler
.thumb_set DMA1_Stream6_IRQHandler, Default_Handler
.weak ADC_IRQHandler
.thumb_set ADC_IRQHandler, Default_Handler
.weak EXTI9_5_IRQHandler
.thumb_set EXTI9_5_IRQHandler, Default_Handler
.weak TIM1_BRK_TIM9_IRQHandler
.thumb_set TIM1_BRK_TIM9_IRQHandler, Default_Handler
.weak TIM1_UP_TIM10_IRQHandler
.thumb_set TIM1_UP_TIM10_IRQHandler, Default_Handler
.weak TIM1_TRG_COM_TIM11_IRQHandler
.thumb_set TIM1_TRG_COM_TIM11_IRQHandler, Default_Handler
.weak TIM1_CC_IRQHandler
.thumb_set TIM1_CC_IRQHandler, Default_Handler
.weak TIM2_IRQHandler
.thumb_set TIM2_IRQHandler, Default_Handler
.weak TIM3_IRQHandler
.thumb_set TIM3_IRQHandler, Default_Handler
.weak TIM4_IRQHandler
.thumb_set TIM4_IRQHandler, Default_Handler
.weak I2C1_EV_IRQHandler
.thumb_set I2C1_EV_IRQHandler, Default_Handler
.weak I2C1_ER_IRQHandler
.thumb_set I2C1_ER_IRQHandler, Default_Handler
.weak I2C2_EV_IRQHandler
.thumb_set I2C2_EV_IRQHandler, Default_Handler
.weak I2C2_ER_IRQHandler
.thumb_set I2C2_ER_IRQHandler, Default_Handler
.weak SPI1_IRQHandler
.thumb_set SPI1_IRQHandler, Default_Handler
.weak SPI2_IRQHandler
.thumb_set SPI2_IRQHandler, Default_Handler
.weak USART1_IRQHandler
.thumb_set USART1_IRQHandler, Default_Handler
.weak USART2_IRQHandler
.thumb_set USART2_IRQHandler, Default_Handler
.weak EXTI15_10_IRQHandler
.thumb_set EXTI15_10_IRQHandler, Default_Handler
.weak RTC_Alarm_IRQHandler
.thumb_set RTC_Alarm_IRQHandler, Default_Handler
.weak OTG_FS_WKUP_IRQHandler
.thumb_set OTG_FS_WKUP_IRQHandler, Default_Handler
.weak DMA1_Stream7_IRQHandler
.thumb_set DMA1_Stream7_IRQHandler, Default_Handler
.weak SDIO_IRQHandler
.thumb_set SDIO_IRQHandler, Default_Handler
.weak TIM5_IRQHandler
.thumb_set TIM5_IRQHandler, Default_Handler
.weak SPI3_IRQHandler
.thumb_set SPI3_IRQHandler, Default_Handler
.weak DMA2_Stream0_IRQHandler
.thumb_set DMA2_Stream0_IRQHandler, Default_Handler
.weak DMA2_Stream1_IRQHandler
.thumb_set DMA2_Stream1_IRQHandler, Default_Handler
.weak DMA2_Stream2_IRQHandler
.thumb_set DMA2_Stream2_IRQHandler, Default_Handler
.weak DMA2_Stream3_IRQHandler
.thumb_set DMA2_Stream3_IRQHandler, Default_Handler
.weak DMA2_Stream4_IRQHandler
.thumb_set DMA2_Stream4_IRQHandler, Default_Handler
.weak OTG_FS_IRQHandler
.thumb_set OTG_FS_IRQHandler, Default_Handler
.weak DMA2_Stream5_IRQHandler
.thumb_set DMA2_Stream5_IRQHandler, Default_Handler
.weak DMA2_Stream6_IRQHandler
.thumb_set DMA2_Stream6_IRQHandler, Default_Handler
.weak DMA2_Stream7_IRQHandler
.thumb_set DMA2_Stream7_IRQHandler, Default_Handler
.weak USART6_IRQHandler
.thumb_set USART6_IRQHandler, Default_Handler
.weak I2C3_EV_IRQHandler
.thumb_set I2C3_EV_IRQHandler, Default_Handler
.weak I2C3_ER_IRQHandler
.thumb_set I2C3_ER_IRQHandler, Default_Handler
.weak FPU_IRQHandler
.thumb_set FPU_IRQHandler, Default_Handler
.weak SPI4_IRQHandler
.thumb_set SPI4_IRQHandler, Default_Handler
