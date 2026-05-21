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
 * rba_Dme_GetState - returns status of a DME routine if it returned RBA_DME_ST_BUSY
 *
 * Use this function to poll the status of a DME routine after it has
 * returned RBA_DME_ST_BUSY. Unlocks the DME driver if routine has finished.
 *
 * \param       uint32 ctUser_u32         calling user. Value fits into uint8.
 * \return      return state of DME routine. Value fits into uint8.
 * \retval      RBA_DME_ST_IDLE           No action started before
 * \retval      RBA_DME_ST_FINISHED       Requested action completed successfully
 * \retval      RBA_DME_ST_REJECTED       DME driver function is already in use
 * \retval      RBA_DME_ST_OUT_OF_RAM     Not enough RAM/registers available for requested action
 * \retval      RBA_DME_ST_BUSY           process started but not finished, further check by
 *                                        rba_Dme_GetState() necessary
 * \seealso
 * \usedresources
 *********************************************************************
 */
uint32 rba_Dme_GetState(uint32 ctUser_u32)
{
    uint32 stRequest_u32;     /* return status of DME driver */
    rba_Dme_UserData_tst* UserData_pst;

    UserData_pst = &rba_Dme_UserData_ast[ctUser_u32];

    /* Get lock for atomic buffer release. Else a collision with rba_Dme_SetAction() can  */
    /* happen. Function is only called at calibration time, not in normal customer operation.     */
    SchM_Enter_rba_Dme_SetRequest();

    #ifdef RBA_DME_DEBUG
    rba_Dme_DebugLog((0x10u + rba_BswSrv_GetPhysCore()), UserData_pst->stRequest_u8, ctUser_u32, 0u, 0u, 0u);
    #endif

    stRequest_u32 = UserData_pst->stRequest_u8;

    /* Status of DME driver? */
    if(stRequest_u32 >= RBA_DME_ST_BUSY)
    {
        /* DME routine is still busy */
        stRequest_u32 = RBA_DME_ST_BUSY;
    }
    else
    {

        #ifdef RBA_DME_PTA_WRITE
        /* update PTA base address on current core before end of action is published */
        rba_Dme_SetCalPagePta(rba_Dme_pst, rba_Dme_pst->ctCalPageEcu_u8);
        #endif

        #ifdef RBA_DME_DEBUG
        if(stRequest_u32 != RBA_DME_ST_FINISHED)
        {
            RBA_BSWSRV_DEBUG_HALT();
        }
        #endif
        /* DME routine has finished       */
        /* --> unlock DME driver routines */
        UserData_pst->stRequest_u8 = RBA_DME_ST_IDLE;
    }

    SchM_Exit_rba_Dme_SetRequest();

    #ifdef RBA_DME_OVL
    if(stRequest_u32 < RBA_DME_ST_BUSY)
    {
        /* Data can be used by Overlay: invalidate cache to make data active before end of action is published */
        /* code must not be executed under lock because it may take longer than allowed! */
        rba_Dme_InvalidateDCache();
    }
    #endif

    return stRequest_u32;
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
