/**
 * @author  snow yang
 * @email   snowyang.iot@gmail.com
 * @date    2020-04-14 10:17:05
 */

#include "mxos.h"
#include "oll.h"

static bool init;
static bool enable;
static uint32_t pos;
static uint32_t partition_n;

const uint8_t otahdr[] = {0xFD, 0x37, 0x7A, 0x58, 0x5A};

static uint32_t oll_find_tail(void)
{
    uint8_t ch;
    uint32_t addr = 0;
    while (addr < partition_n)
    {
        mhal_flash_read(MODULE_PARTITION_OTA_TEMP, &addr, &ch, 1);
        if (ch == 0xFF)
        {
            return addr - 1;
        }
    }
    return 0;
}

static void oll_init(void)
{
    uint32_t addr = 0;
    uint8_t buf[sizeof(otahdr)];
    partition_n = mhal_flash_get_info(MODULE_PARTITION_OTA_TEMP)->partition_length;
    mhal_flash_read(MODULE_PARTITION_OTA_TEMP, &addr, buf, sizeof(otahdr));
    pos = memcmp(buf, otahdr, sizeof(otahdr)) == 0 ? 0 : oll_find_tail();
}

bool oll_is_enable(void)
{
    return enable;
}

void oll_enable(bool en)
{
    enable = en;
}

void oll_putc(char ch)
{
    if (enable == false)
        return;
    if (init == false)
    {
        oll_init();
        init = true;
    }
    if (pos == 0)
    {
        mhal_flash_erase(MODULE_PARTITION_OTA_TEMP, 0, 0x1000);
    }
    else if ((pos + 1) == partition_n)
    {
        mhal_flash_erase(MODULE_PARTITION_OTA_TEMP, 0, 0x1000);
    }
    else if ((pos + 1) % 0x1000 == 0)
    {
        mhal_flash_erase(MODULE_PARTITION_OTA_TEMP, pos + 1, 0x1000);
    }
    mhal_flash_write(MODULE_PARTITION_OTA_TEMP, &pos, (uint8_t *)&ch, 1);
    pos = pos == partition_n ? 0 : pos;
}