/* This file is part of X2C. web: x2c.lcm.at                                                                          */

/* Date:  2026-12-18 09:27                                                                                            */

/* X2C-Version: 6.6.4297                                                                                              */
/* X2C-Edition: Free                                                                                                  */

/* RULECHECKER_comment("RamTable.c", check_local_object_scope, "see X2C MISRA Deviations, DEV0015", true_no_defect)   */

#include "RamTable.h"

int32 RamTable_int32[6];

static const int32 RamTable_int32_init[6] = {0,0,0,0,0,0}; 

void initRamTables(void)
{
    uint16 i;

    for (i = 0; i < 6u; i++)
    {
        RamTable_int32[i] = RamTable_int32_init[i];
    }
}
