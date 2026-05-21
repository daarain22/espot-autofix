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

/*!
 * \rba_comp rba_Svbb
 *  @{
 */

#include "rba_Svbb.h"
#include "rba_Svbb_rba_Svbb.h"
#include "rba_Svbb_Prv.h"


#if (RBA_SVBB_ENABLE == 1)

#include "rba_Memlay.h"

#define  RBA_SVBB_START_SEC_VAR_CLEARED_8
#include "rba_Svbb_MemMap.h"
uint8 rba_Svbb_stDisableActivation_u8;
#define  RBA_SVBB_STOP_SEC_VAR_CLEARED_8
#include "rba_Svbb_MemMap.h"

#define  RBA_SVBB_START_SEC_CODE
#include "rba_Svbb_MemMap.h"

/**
 ***************************************************************************************************
 * rba_Svbb_EcuSecuIsActive
 *
 * give state of tuning protection
 *
 * \param   -
 * \return  state of tuning protection
 * \retval 0: tuning protection is not active
 *         1: tuning protection is active --> No Bypass allowed
 ***************************************************************************************************
 */
uint32 rba_Svbb_EcuSecuIsActive(void)
{
    uint32 EcuSecuIsActive_u32 = 1uL; // return value

    /* Disable Bypass if tuning protection is active */

    rba_MemLay_InfoTable_tst *MemLayInfoTable_pst;

    /* There is currently no define for GetEcuMode InfTabID interface 0x18 provided by EcuSecu */
    if (rba_MemLay_GetInfTabEntry(RBA_MEMLAY_IB_ECUSECUSRV0_SUBID, 0x18, &MemLayInfoTable_pst) == 0uL)
    {
        void* EcuSecuGetEcuMode_pv =  rba_MemLay_GetAddresPtrFromInfotableEntry(MemLayInfoTable_pst);
        if(EcuSecuGetEcuMode_pv != NULL_PTR)
        {
            uint32(*EcuSecuGetEcuMode_pfn)(void* Param_pv); /* currently no typedef available for EcuSecu interface. */
            /* MISRA RULE 11.1 VIOLATION: cast cannot be avoided here */
            /* MR12 RULE 1.3,11.1 VIOLATION: cast cannot be avoided here */
            EcuSecuGetEcuMode_pfn = (uint32(*)(void* Param_pv))EcuSecuGetEcuMode_pv;

            if(EcuSecuGetEcuMode_pfn(NULL_PTR) != 0u) /* RBA_ECUMODE_APPLICATION_E = 0 in EcuSecu TestCD */
            {
                /* ECU is not in Application mode: disable bypass */
                EcuSecuIsActive_u32 = 1uL;
            }
            else
            {
                /* ECU is in Calibration mode, Bypass can be activated */
                EcuSecuIsActive_u32 = 0uL;
            }
        }

        else
        {
            /* tuning protection check configured, but not available: disable calibration */
            EcuSecuIsActive_u32 = 1uL;
        }
    }
    else
    {
        /* tuning protection check configured, but not available: disable calibration */
        EcuSecuIsActive_u32 = 1uL;
    }

    return EcuSecuIsActive_u32;
}

#define  RBA_SVBB_STOP_SEC_CODE
#include "rba_Svbb_MemMap.h"


/* (RBA_SVBB_ENABLE == 1) */
#endif


/*! @} */

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
