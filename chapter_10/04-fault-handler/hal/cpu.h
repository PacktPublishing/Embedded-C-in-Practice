#ifndef HAL_CPU_H
#define HAL_CPU_H

#include <stdint.h>

uint32_t cpu_get_stack_pointer(void);
void cpu_disable_interrupts(void);
uint32_t cpu_fault_status(void);
uint32_t cpu_hard_fault_status(void);
uint32_t cpu_fault_address(void);

#endif // HAL_CPU_H
