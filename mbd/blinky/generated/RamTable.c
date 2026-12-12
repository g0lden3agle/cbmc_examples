/* This file is part of X2C. web: x2c.lcm.at                                                                          */

/* Date:  2026-12-12 15:26                                                                                            */

/* X2C-Version: 6.6.4297                                                                                              */
/* X2C-Edition: Free                                                                                                  */

/* RULECHECKER_comment("RamTable.c", check_local_object_scope, "see X2C MISRA Deviations, DEV0015", true_no_defect)   */

#include "RamTable.h"

int16 RamTable_int16[2];

static const int16 RamTable_int16_init[2] = {0,0}; 

void initRamTables(void)
{
    uint16 i;

    for (i = 0; i < 2u; i++)
    {
        RamTable_int16[i] = RamTable_int16_init[i];
    }
}
