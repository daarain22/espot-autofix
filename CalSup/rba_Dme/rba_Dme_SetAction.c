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
/**
 *********************************************************************
 * rba_Dme_SetAction - tries to activate a DME routine.
 *
 * allocates and fills user buffer. Only function, which is allowed to allocate and fill
 * user buffer. Allocation is done under lock.
 *
 * \param   uint32 adrRequest_u32
 * \param   uint32 ctCalPage_u32
 * \param   uint32 numBytes_u32
 * \param   uint8* Buffer_pu8
 * \param   uint32 stRequest_u32
 * \param   rba_Dme_UserData_tst* UserData_pst
 * \return  TRUE if state is set, FALSE if not
 * \retval  uint32
 * \seealso
 * \usedresources
 *********************************************************************
 */
uint32 rba_Dme_SetAction(uint32 adrRequest_u32, uint32 ctCalPage_u32, uint32 numBytes_u32,
                     uint8* Buffer_pu8, uint32 stRequest_u32, rba_Dme_UserData_tst* UserData_pst)
{
    uint32 stRequestOk_u32;

     /* Reject request by default */
    stRequestOk_u32 = 0u;

    /* Get lock for atomic buffer allocation. Function is only called at init time or
       at calibration time, not in normal customer operation. */
    SchM_Enter_rba_Dme_SetRequest();

    #ifdef RBA_DME_DEBUG
    rba_Dme_DebugLog(rba_BswSrv_GetPhysCore(), (uint8)stRequest_u32, UserData_pst->stRequest_u8, (uint8)ctCalPage_u32, adrRequest_u32, numBytes_u32);
    #endif

    /* DME driver is not busy. RBA_DME_ST_IDLE is not required. This would lead to a deadlock,
       when the user forgets to poll the result of the previous request */
    if(UserData_pst->stRequest_u8 < RBA_DME_ST_BUSY)
    {
        /* Prevent processing in background to be able to do process small actions directly */
        /* Necessary to prevent race condition, if rba_Dme_Background_Proc() is executed on different Core. */
        UserData_pst->stInhibitBackground_u8 = 1;

        /* move all required values to global variables */
        UserData_pst->adrRequest_u32           = adrRequest_u32;
        UserData_pst->Buffer_pv                = Buffer_pu8;
        UserData_pst->numBytes_u32             = numBytes_u32;
        UserData_pst->numBytesProcessed_u32    = 0;
        UserData_pst->ctCalPage_u8             = (uint8)ctCalPage_u32;
        #ifdef RBA_DME_CYCLIC_CALIBRATION
        UserData_pst->stRequestCyclicCal_u8    = FALSE; /* disable request for cyclic calibration */
        #endif

        /* Force write order between UserData_pst->stInhibitBackground_u8 and UserData_pst->stRequest_u8 */
        RBA_BSWSRV_SET_SEQUENCE_POINT();
        /* Set state as last action: This saves a lock in Background process */
        UserData_pst->stRequest_u8             = (uint8)stRequest_u32;

        /* request is valid */
        stRequestOk_u32 = 1u;
    }
    SchM_Exit_rba_Dme_SetRequest();

    return stRequestOk_u32;
}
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
