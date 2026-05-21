/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************

 *************************************************************************
 *    Administrative Information (automatically filled in by eASEE)      *
 *************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 *************************************************************************
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 * $Generated_:$
 *************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 *
 *************************************************************************
</RBHead>*/


/*-------------------------------------------------------------------------------------------------------------------*
 * Includes
 *-------------------------------------------------------------------------------------------------------------------*/

#include "rba_Mpu.h"
#include "rba_Mpu_Cfg.h"
#include "rba_Mpu_Prv.h"
#include "rba_MemLay.h"

/* makro to publicize the linker label to the header file*/ 




void rba_Mpu_SetCrossbarMpuConfiguration(void)
{

#if (RBA_MPU_CORE_NUMBER > 0)

    uint32 cntr_RegionCounter_au32[RBA_MPU_CORE_NUMBER];
    rba_Mpu_Region_tst rba_Mpu_Region_st[RBA_MPU_CORE_NUMBER][RBA_MPU_MAX_REGION_NUMBER];



    /* call Safety MPU set configuration function */
    rba_Mpu_SetCrossbarMpuCfg(RBA_MPU_CORE_NUMBER, rba_Mpu_Region_st, cntr_RegionCounter_au32);


#endif

}

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
