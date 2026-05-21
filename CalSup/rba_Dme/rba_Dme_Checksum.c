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
 * rba_Dme_BuildChecksumCrc32 - builds checksum of given area
 *
 * Checksum is calculated over given calibration page. Calculated checksum is stored in a buffer.
 * Checksum calculation is allways done in background. You have to call rba_Dme_GetState until
 * RBA_DME_ST_FINISHED is returned.
 *
 * \param   uint32  adrStart_u32       - start address of checksum calculation
 * \param   uint32  ctCalPage_u32      - calibration page used for checksum calculation
 * \param   uint32  numSize_u32        - number of bytes for checksum calculation
 * \param   uint32* Checksum_pu32      - buffer for calculated checksum
 * \param   uint32  ctUser_u32         - calling user. Value fits into uint8.
 * \return  return state of DME routine. Value fits into uint8.
 * \retval        RBA_DME_ST_BUSY             process started but not finished, further check by
 *                                        rba_Dme_GetState() necessary
 * \retval        RBA_DME_ST_REJECTED         a DME driver function is already in use
 * \retval        RBA_DME_ST_PAGE_NOT_VALID   selected page is not available
 * \seealso
 * \usedresources
 *********************************************************************
 */
uint32 rba_Dme_BuildChecksumCrc32(uint32 adrStart_u32, uint32  ctCalPage_u32,
                                  uint32 numSize_u32, uint32* Checksum_pu32,
                                  uint32 ctUser_u32)
{
    uint32 stRequest_u32;
    rba_Dme_UserData_tst* UserData_pst;

    UserData_pst = &rba_Dme_UserData_ast[ctUser_u32];

    *Checksum_pu32 = 0;

    if(ctCalPage_u32 < (uint32)RBA_DME_NUM_PAGE)
    {
        /* check if another DME routine is already active */
        /* MISRA RULE 11.4 VIOLATION: cast of address is required for a common interface */
        if(rba_Dme_SetAction(adrStart_u32, ctCalPage_u32, numSize_u32, (uint8*)Checksum_pu32,
                             (uint32)RBA_DME_ST_BUSY_CHECKSUM_CRC32, UserData_pst) != 0u )
        {
            UserData_pst->stInhibitBackground_u8 = 0; /* continue processing in background */
            stRequest_u32 = RBA_DME_ST_BUSY;
        }
        else
        {
            #ifdef RBA_DME_DEBUG
            RBA_BSWSRV_DEBUG_HALT();
            #endif
            stRequest_u32 = RBA_DME_ST_REJECTED;
        }
    }
    else
    {
        /* page not valid */
        #ifdef RBA_DME_DEBUG
        RBA_BSWSRV_DEBUG_HALT();
        #endif
        stRequest_u32 = RBA_DME_ST_PAGE_NOT_VALID;
    }

    return stRequest_u32;
}

/**
 *********************************************************************
 * rba_Dme_BuildChecksumAdd12 - builds checksum of given area
 *
 * Checksum is calculated over given calibration page. Calculated checksum is stored in a buffer.
 * Checksum calculation is allways done in background. You have to call rba_Dme_GetState until
 * RBA_DME_ST_FINISHED is returned.
 *
 * \param   uint32  adrStart_u32       - start address of checksum calculation
 * \param   uint32  ctCalPage_u32      - calibration page used for checksum calculation
 * \param   uint32  numSize_u32        - number of bytes for checksum calculation
 * \param   uint32* Checksum_pu32      - buffer for calculated checksum
 * \param   uint32  ctUser_u32         - calling user. Value fits into uint8.
 * \return  return state of DME routine. Value fits into uint8.
 * \retval        RBA_DME_ST_BUSY             process started but not finished, further check by
 *                                        rba_Dme_GetState() necessary
 * \retval        RBA_DME_ST_REJECTED         a DME driver function is already in use
 * \retval        RBA_DME_ST_PAGE_NOT_VALID   selected page is not available
 * \seealso
 * \usedresources
 *********************************************************************
 */
uint32 rba_Dme_BuildChecksumAdd12(uint32 adrStart_u32, uint32  ctCalPage_u32,
                                  uint32 numSize_u32, uint32* Checksum_pu32,
                                  uint32 ctUser_u32)
{
    uint32 stRequest_u32;
    rba_Dme_UserData_tst* UserData_pst;

    UserData_pst = &rba_Dme_UserData_ast[ctUser_u32];

    *Checksum_pu32 = 0;

    if(ctCalPage_u32 < (uint32)RBA_DME_NUM_PAGE)
    {
        /* check if another DME routine is already active */
        /* MISRA RULE 11.4 VIOLATION: cast of address is required for a common interface */
        if(rba_Dme_SetAction(adrStart_u32, ctCalPage_u32, numSize_u32, (uint8*)Checksum_pu32,
                             (uint32)RBA_DME_ST_BUSY_CHECKSUM_ADD12, UserData_pst) != 0u )
        {
            UserData_pst->stInhibitBackground_u8 = 0; /* continue processing in background */
            stRequest_u32 = RBA_DME_ST_BUSY;
        }
        else
        {
            #ifdef RBA_DME_DEBUG
            RBA_BSWSRV_DEBUG_HALT();
            #endif
            stRequest_u32 = RBA_DME_ST_REJECTED;
        }
    }
    else
    {
        /* page not valid */
        #ifdef RBA_DME_DEBUG
        RBA_BSWSRV_DEBUG_HALT();
        #endif
        stRequest_u32 = RBA_DME_ST_PAGE_NOT_VALID;
    }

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
