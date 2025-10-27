
/*
 * scheduler.c
 *
 * Created on: Oct 26, 2025
 * Author: Duong Nguyen
 */
#include "scheduler.h"
// Mảng chứa các tác vụ
sTask SCH_tasks_G[SCH_MAX_TASKS];

Error_code_G SCH_Error_Code = RETURN_NORMAL;

void SCH_Init(void){
	unsigned char i;
	for(i = 0; i < SCH_MAX_TASKS; i++){
		SCH_Delete_Task(i);
	}

	// Khởi tạo mã lỗi
	SCH_Error_Code = 0;

}

uint32_t SCH_Add_Task(void (*pFunction)(), uint32_t DELAY, uint32_t PERIOD){
	unsigned char index = 0;

	while((SCH_tasks_G[index].pTask != 0) && (index < SCH_MAX_TASKS)){
		index++;
	}

	if(index == SCH_MAX_TASKS){
		SCH_Error_Code = ERROR_SCH_TOO_MANY_TASKS;
		return SCH_MAX_TASKS;
	}

	SCH_tasks_G[index].pTask = pFunction;
	SCH_tasks_G[index].Delay = DELAY;
	SCH_tasks_G[index].Period = PERIOD;
	SCH_tasks_G[index].RunMe = 0;

	SCH_tasks_G[index].TaskID = index;

	// Trả về ID của tác vụ
	return index;
}
void SCH_Update(void)
{
    for (uint8_t Index = 0; Index < SCH_MAX_TASKS; Index++)
    {
        if (SCH_tasks_G[Index].pTask != 0)
        {
            if (SCH_tasks_G[Index].Delay > 0)
            {
                SCH_tasks_G[Index].Delay--;
            }
            else
            {
                // chỉ đánh dấu khi hết delay, sau đó chờ Dispatch reset delay
                SCH_tasks_G[Index].RunMe = 1;
                // không reset Delay ở đây nữa
            }
        }
    }
}


void SCH_Dispatch_Tasks(void){
    for (uint8_t Index = 0; Index < SCH_MAX_TASKS; Index++){
        if (SCH_tasks_G[Index].RunMe > 0){
            (*SCH_tasks_G[Index].pTask)();  // chạy task
            SCH_tasks_G[Index].RunMe = 0;   // reset cờ

            if (SCH_tasks_G[Index].Period > 0){
                SCH_tasks_G[Index].Delay = SCH_tasks_G[Index].Period - 1;
            }
            else{
                // task chạy 1 lần
                SCH_Delete_Task(Index);
            }
        }
    }
    SCH_Report_Status();
}



uint8_t SCH_Delete_Task(const tByte TASK_INDEX){
	unsigned char Return_code;

	// Kiểm tra xem vị trí tác vụ có hợp lệ không
	if(TASK_INDEX >= SCH_MAX_TASKS) {
		SCH_Error_Code = ERROR_SCH_CANNOT_DELETE_TASKS;
		return RETURN_ERROR;
	}

	// Kiểm tra xem có tác vụ nào ở vị trí này để xóa không
	if(SCH_tasks_G[TASK_INDEX].pTask == 0){
		// Không có tác vụ, đặt mã lỗi
		SCH_Error_Code = ERROR_SCH_CANNOT_DELETE_TASKS;
		Return_code = RETURN_ERROR;
	}else{
		Return_code = RETURN_NORMAL;
	}

	// Xóa tác vụ bằng cách dọn dẹp struct
	SCH_tasks_G[TASK_INDEX].pTask = 0x0000 ;
	SCH_tasks_G[TASK_INDEX].Delay = 0;
	SCH_tasks_G[TASK_INDEX].Period = 0;
	SCH_tasks_G[TASK_INDEX].RunMe = 0;
	SCH_tasks_G[TASK_INDEX].TaskID = 0; // Xóa cả TaskID

	return Return_code ; // Trả về trạng thái
}

void SCH_Report_Status(void){
#ifdef SCH_REPORT_ERRORS
	if(Error_code_G != Last_error_code_G){
		Error_port = 255 -Error_code_G;
		Last_error_code_G = Error_code_G;
		if(Error_code_G != 0){
			Error_tick_count_G = 60000;
		}else{
			Error_tick_count_G 	= 0 ;
		}
	}else{
		if(Error_tick_count_G != 0){
			if(--Error_tick_count_G == 0){
				Error_code_G = 0;
			}
		}
	}
#endif
}

