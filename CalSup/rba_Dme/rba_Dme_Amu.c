/*<RBHead>
 ***********************************************************************************************************************
 *                                                                                                                     *
 *                                                  ROBERT BOSCH GMBH                                                  *
 *                                                      STUTTGART                                                      *
 *                                                                                                                     *
 *                                    Alle Rechte vorbehalten - All rights reserved                                    *
 *                                                                                                                     *
 ***********************************************************************************************************************

 ***********************************************************************************************************************
 * Administrative information (automatically filled in by eASEE)
 ***********************************************************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 ***********************************************************************************************************************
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
 ***********************************************************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 ***********************************************************************************************************************
</RBHead>*/

/**
 ***********************************************************************************************************************
 * \moduledescription
 *              Dynamic memory emulation driver
 *
 * \scope           API
 ***********************************************************************************************************************
 */

/*
 ***********************************************************************************************************************
 * Includes
 ***********************************************************************************************************************
 */
#include "rba_Dme.h"

#include "rba_BswSrv.h" /* required by rba_Dme_Prv.h */
#include "rba_MemLay.h" /* required by rba_Dme_Prv.h */
#include "rba_Reg.h"    /* required by rba_Dme_Prv.h */
#ifdef RBA_DME_CFG_AMU_ENABLE
#  include "rba_Amu.h"
#endif

#include "rba_Dme_Prv.h"


/*
 *********************************************************************
 * Defines
 *********************************************************************
 */

/*
 *********************************************************************
 * Type definition
 *********************************************************************
 */

/*
 *********************************************************************
 * global variables
 *********************************************************************
 */

/*
 *********************************************************************
 * used functions
 *********************************************************************
 */
#define RBA_DME_START_SEC_CODE
#include "rba_Dme_MemMap.h"
#ifdef RBA_AMU_CFG_NUM_MODEL
/**
 *********************************************************************
 * rba_Dme_GetAmuModelData - returns pointer to consistent AMU calibration data
 *
 * Use this function to get a pointer to consistent AMU calibration data
 *
 * \param       uint32 Model_u32          model to be reserved
 * \return      pointer to consistent calibration data.
                Pointer is valid until rba_Dme_ReleaseAmuModelData() is called.
 *********************************************************************
 */
const uint32* rba_Dme_GetAmuModelData(uint32 Model_u32)
{
    const uint32* ModelData_pcu32;

    #if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
    /* MISRA RULE 11.3 VIOLATION: cast is required by function */
    /* JDP: Overlay has to be disabled by using a non-Overlay mirror of the dataset */
    ModelData_pcu32 = (const uint32*)rba_Dme_TranslateToNonOvl((uint32)rba_Dme_adAmuModelData_apcu32[Model_u32]);
    #elif (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
    /* IFX: Overlay is generally disabled for AMU DMA */
    ModelData_pcu32 = rba_Dme_adAmuModelData_apcu32[Model_u32];
    #else
    #  error "Machine family not supported"
    #endif

    return ModelData_pcu32;
}
/**
 *********************************************************************
 * rba_Dme_ReleaseAmuModelData - release AMU model data from data consistency
 *
 * Use this function to release AMU model data from data consistency.
 *
 * \param       uint32 Model_u32          model to be released
 *********************************************************************
 */
void rba_Dme_ReleaseAmuModelData(uint32 Model_u32)
{
    RBA_BSWSRV_PARAM_UNUSED(Model_u32);
    return;
}
// end ifdef RBA_AMU_CFG_NUM_MODEL
#endif
#define RBA_DME_STOP_SEC_CODE
#include "rba_Dme_MemMap.h"

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/
