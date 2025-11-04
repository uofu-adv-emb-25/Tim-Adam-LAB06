#include <pico/stdlib.h>
#include <pico/cyw43_arch.h>
#include <FreeRTOS.h>
#include <semphr.h>
#include <task.h>
#include <pico/time.h>
#include "FreeRTOSConfig.h"

////// SAME PRIORITY

// busy_busy + busy_busy
// task 1: 2499013
// task 2: 2500001

// busy_yield + busy_yield
// task 1: 2530617
// task 2: 2468398

// busy_busy + busy_yield
// task 1: 4984018
// task 2: 14997

////// DIFFERENT PRIORITY

// busy_busy + high first
// task 1: 4999013
// task 2: 0

// busy_busy + low first
// task 1: 0
// task 2: 4999015

// busy_yield + high first
// task 1: 4999017
// task 2: 0

// busy_yield + low first
// task 1: 0
// task 2: 4999015

void busy_busy(__unused void* _)
{
    for (int i = 0; ; i++);
}

void busy_yield(__unused void* _)
{
    for (int i = 0; ; i++) {
        taskYIELD();
    }
}

void watchTask(__unused void* args) {
    // give time to open a monitor
    vTaskDelay(10000);
    printf("Starting\n");

    // create dependency inversion
    TaskHandle_t task1, task2;
    xTaskCreate(busy_yield, "task 1", configMINIMAL_STACK_SIZE, NULL, 3, &task1);
    xTaskCreate(busy_yield, "task 2", configMINIMAL_STACK_SIZE, NULL, 2, &task2);

    // output results
    vTaskDelay(5000);
    uint64_t t1 = 0;
    uint64_t t2 = 0;
    t1 = ulTaskGetRunTimeCounter(task1);
    t2 = ulTaskGetRunTimeCounter(task2);
    printf("Task 1 time: %llu\n", t1);
    printf("Task 2 time: %llu\n", t2);
    printf("Stopping\n");
    while(1);
}


int main () {
    // initialize the pi
    stdio_init_all();
    hard_assert(cyw43_arch_init() == PICO_OK);

    // launch the main task
    xTaskCreate(watchTask, "watch", configMINIMAL_STACK_SIZE, NULL, 4, NULL);
    vTaskStartScheduler();
    return 0;
}