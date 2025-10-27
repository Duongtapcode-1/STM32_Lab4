/*
 * UART.c
 *
 *  Created on: Oct 27, 2025
 *      Author: Duong Nguyen
 */

#include "UART.h"
#include "main.h"
#include "scheduler.h"
#include <stdio.h>
#include <string.h>


extern UART_HandleTypeDef huart1;

void Terminal_Report_Tasks(void) {
    // Dùng static để lưu trạng thái.
    // Dùng static để dời 256-bytes này ra khỏi stack!
    static char tx_buffer[256];
    static int print_state = 0; // Trạng thái in

    int len;

    switch (print_state) {
        case 0:
            // Xóa màn hình và in tiêu đề
            len = sprintf(tx_buffer, "\033[2J\033[H--- STM32 TASK MONITOR ---\r\n");
            HAL_UART_Transmit(&huart1, (uint8_t*)tx_buffer, len, 10);
            print_state = 1; // Chuyển sang trạng thái tiếp theo
            break;

        case 1:
            len = sprintf(tx_buffer, "Tick | TaskID | Delay | Period | RunMe\r\n");
            HAL_UART_Transmit(&huart1, (uint8_t*)tx_buffer, len, 10);
            print_state = 2; // Chuyển sang trạng thái tiếp theo
            break;

        case 2:
            len = sprintf(tx_buffer, "--------------------------------------\r\n");
            HAL_UART_Transmit(&huart1, (uint8_t*)tx_buffer, len, 10);
            print_state = 3; // Bắt đầu in các task
            break;

        // Các case từ 3 đến (3 + SCH_MAX_TASKS) sẽ in từng task
        default:
        {
            int task_index = print_state - 3;
            if (task_index < SCH_MAX_TASKS) {
                if (SCH_tasks_G[task_index].pTask != 0) {
                    uint32_t current_tick = HAL_GetTick() / 10;
                    len = sprintf(tx_buffer,
                                  "%-4lu | %-6lu | %-5lu | %-6lu | %-5d\r\n",
                                  current_tick,
                                  SCH_tasks_G[task_index].TaskID,
                                  SCH_tasks_G[task_index].Delay,
                                  SCH_tasks_G[task_index].Period,
                                  SCH_tasks_G[task_index].RunMe);
                    HAL_UART_Transmit(&huart1, (uint8_t*)tx_buffer, len, 10);
                }
                print_state++; // In task tiếp theo vào lần chạy sau
            } else {
                // In xong, reset về trạng thái 0
                print_state = 0;
            }
            break;
    }
    }
}
