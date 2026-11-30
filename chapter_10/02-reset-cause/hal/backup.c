#include "backup.h"
#include "stm32f4xx.h"

/*
 * The 20 RTC backup registers live in the backup domain, which a system
 * reset does not touch. Writing them needs the power interface clock and
 * the DBP bit, which lifts the write protection of the domain.
 */
void backup_init(void)
{
    RCC->APB1ENR |= RCC_APB1ENR_PWREN;
    (void)RCC->APB1ENR;

    PWR->CR |= PWR_CR_DBP;
}

static volatile uint32_t *backup_register(uint8_t index)
{
    uintptr_t address = (uintptr_t)&RTC->BKP0R + (4u * index);

    return (volatile uint32_t *)address;
}

uint32_t backup_read(uint8_t index)
{
    if (index >= BACKUP_REGISTER_COUNT)
    {
        return 0u;
    }

    return *backup_register(index);
}

void backup_write(uint8_t index, uint32_t value)
{
    if (index >= BACKUP_REGISTER_COUNT)
    {
        return;
    }

    *backup_register(index) = value;
}
