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
 * Variables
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
 * rba_Dme_SetCalPage - Set the calibration page of the ECU.
 *
 * If page exists, the ovl registers and the pointer to vector table are set.
 *
 * \param   ctCalPage_cu32 - page number
 * \return  return state of DME routine. Value fits into uint8.
 * \retval        RBA_DME_ST_FINISHED         Requested action completed successfully
 * \retval        RBA_DME_ST_PAGE_NOT_VALID   selected page is not available
 * \seealso
 * \usedresources
 *********************************************************************
 */
uint32 rba_Dme_SetCalPage(const uint32 ctCalPage_cu32)
{
    uint32 stRequest_u32;

    if(ctCalPage_cu32 < (uint32)RBA_DME_NUM_PAGE)
    {
        /* page switching is done in 10ms Process to get a reliable synchronisation */
        rba_Dme_pst->ctCalPageEcu_u8 = (uint8)ctCalPage_cu32;

        stRequest_u32 = RBA_DME_ST_FINISHED;
    }
    else
    {
        #ifdef RBA_DME_DEBUG
        RBA_BSWSRV_DEBUG_HALT();
        #endif
        stRequest_u32 = RBA_DME_ST_PAGE_NOT_VALID;
    }

    return stRequest_u32;
}

/**
 *********************************************************************
 * rba_Dme_GetCalPage - Gets the current active calibration page for ecu.
 *
 * \return  active page for ecu
 * \retval  uint8
 * \seealso
 * \usedresources
 *********************************************************************
 */
uint8 rba_Dme_GetCalPage(void)
{
    return rba_Dme_pst->ctCalPageEcu_u8;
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
