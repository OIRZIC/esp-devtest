/* FreeRTOS configuration. Also included from assembly: keep C code inside __ASSEMBLER__ guards. */
#ifndef FREERTOS_CONFIG_H
#define FREERTOS_CONFIG_H

/* Clocks: drv_clock_init() runs the CPU from the PLL. */
#define configCPU_CLOCK_HZ                      240000000
#define configTICK_RATE_HZ                      1000

/* Xtensa port */
#define configXT_SIMULATOR                      0
#define configXT_BOARD                          1
#define configXT_INTEXC_HOOKS                   0
#define configXT_TIMER_INDEX                    0       /* CCOMPARE0: interrupt 6, level 1 */
#define XT_CLOCK_FREQ                           configCPU_CLOCK_HZ
#define XT_USE_THREAD_SAFE_CLIB                 0
#define configISR_STACK_SIZE                    4096    /* bytes */
#define configBENCHMARK                         0
#define configUSE_TRACE_FACILITY_2              0
#define configASSERT_2                          0
#define configUSE_VARIABLE_FREQUENCY            0
#define configNUM_CONFIGURABLE_REGIONS          1       /* no MPU; the port just needs it defined */
/* The port keeps the FPU save area in pxEndOfStack, and hand-written TCB offsets
 * are checked in freertos_tasks_c_additions.h. */
#define configRECORD_STACK_HIGH_ADDRESS         1
#define configINCLUDE_FREERTOS_TASK_C_ADDITIONS_H 1

/* Scheduler */
#define configUSE_PREEMPTION                    1
#define configUSE_TIME_SLICING                  1
#define configUSE_PORT_OPTIMISED_TASK_SELECTION 0
#define configUSE_TICKLESS_IDLE                 0
#define configTICK_TYPE_WIDTH_IN_BITS           TICK_TYPE_WIDTH_32_BITS
#define configMAX_PRIORITIES                    16
#define configMAX_TASK_NAME_LEN                 16
#define configMINIMAL_STACK_SIZE                512     /* words (2048 bytes) */
#define configIDLE_SHOULD_YIELD                 1

/* Memory */
#define configSUPPORT_DYNAMIC_ALLOCATION        1
#define configSUPPORT_STATIC_ALLOCATION         0
#define configAPPLICATION_ALLOCATED_HEAP        1       /* ucHeap is defined in the port */
#define configTOTAL_HEAP_SIZE                   ( 96 * 1024 )

/* Features */
#define configUSE_TASK_NOTIFICATIONS            1
#define configUSE_MUTEXES                       1
#define configUSE_RECURSIVE_MUTEXES             1
#define configUSE_COUNTING_SEMAPHORES           1
#define configQUEUE_REGISTRY_SIZE               0
#define configUSE_TIMERS                        1
#define configTIMER_TASK_PRIORITY               ( configMAX_PRIORITIES - 1 )
#define configTIMER_QUEUE_LENGTH                10
#define configTIMER_TASK_STACK_DEPTH            1024    /* words */

/* Hooks and checks */
#define configUSE_IDLE_HOOK                     0
#define configUSE_TICK_HOOK                     0
#define configUSE_MALLOC_FAILED_HOOK            1
#define configCHECK_FOR_STACK_OVERFLOW          2

#define INCLUDE_vTaskDelay                      1
#define INCLUDE_xTaskDelayUntil                 1
#define INCLUDE_vTaskDelete                     1
#define INCLUDE_vTaskSuspend                    1
#define INCLUDE_vTaskPrioritySet                1
#define INCLUDE_uxTaskPriorityGet               1
#define INCLUDE_uxTaskGetStackHighWaterMark     1
#define INCLUDE_xTaskGetSchedulerState          1
#define INCLUDE_xTaskGetCurrentTaskHandle       1

#ifndef __ASSEMBLER__
void assert_failed(const char *file, int line) __attribute__((noreturn));
#define configASSERT(x) do { if (!(x)) { assert_failed(__FILE__, __LINE__); } } while (0)
#endif

#include "xtensa_config.h"

#endif
