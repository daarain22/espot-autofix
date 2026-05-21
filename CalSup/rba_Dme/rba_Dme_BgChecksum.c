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

#include "Crc.h"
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
 * rba_Dme_BgChecksumCrc32 - called from rba_Dme_Background_Proc().
 *
 * Finishes checksum calculations which may take a longer time than possible to be processed in direct call.
 * \param   rba_Dme_UserData_tst* UserData_pst
 * \return  no return value
 * \retval  void
 * \seealso
 * \usedresources
 *********************************************************************
 */
void rba_Dme_BgChecksumCrc32(rba_Dme_UserData_tst *UserData_pst)
{
    /* ***************************************** */
    /* *           calculate checksum            */
    /* ***************************************** */
    uint32 stBackground_u32;
    uint32 numData_u32;
    uint32 adrData_u32;
    uint8  ReadBuffer_au8[RBA_DME_NUM_MAX_COPY];

    stBackground_u32 = RBA_DME_ST_FINISHED;

    numData_u32 = UserData_pst->numBytes_u32  -
                  UserData_pst->numBytesProcessed_u32;
    adrData_u32 = UserData_pst->adrRequest_u32 +
                  UserData_pst->numBytesProcessed_u32;

    if(numData_u32 > RBA_DME_NUM_MAX_COPY)
    {
        numData_u32 = RBA_DME_NUM_MAX_COPY;
        stBackground_u32 = RBA_DME_ST_BUSY;
    }

    UserData_pst->numBytesProcessed_u32 += numData_u32;

    if(rba_Dme_Read(adrData_u32, UserData_pst->ctCalPage_u8, numData_u32, &ReadBuffer_au8[0], 0) == RBA_DME_ST_FINISHED)
    {
        uint32 Checksum_u32;

        /* MR12 RULE 11.5 VIOLATION: cast from void pointer is required for universal buffer. State machine ensures proper type. */
        Checksum_u32 = *(uint32*)(UserData_pst->Buffer_pv);

        /* calculate CRC32 */
        Checksum_u32 = Crc_CalculateCRC32(&ReadBuffer_au8[0], numData_u32, Checksum_u32, FALSE);

        /* MR12 RULE 11.5 VIOLATION: cast from void pointer is required for universal buffer. State machine ensures proper type. */
        *(uint32*)(UserData_pst->Buffer_pv) = Checksum_u32;

        #ifdef RBA_DME_DEBUG
        if(stBackground_u32 == RBA_DME_ST_FINISHED)
        {
            rba_Dme_DebugLog(0x20u, 0u, 0u, UserData_pst->ctCalPage_u8, UserData_pst->adrRequest_u32, Checksum_u32);
        }
        #endif
    }
    else
    {
        stBackground_u32 = RBA_DME_ST_PAGE_NOT_VALID;
    }


    if(stBackground_u32 < RBA_DME_ST_BUSY)
    {
        /* set state, poll with rba_Dme_GetState to set state to IDLE */
        UserData_pst->stRequest_u8 = (uint8)stBackground_u32;
    }

    return;
}

/**
 *********************************************************************
 * rba_Dme_BgChecksumAdd12 - called from rba_Dme_Background_Proc().
 *
 * Finishes checksum calculations which may take a longer time than possible to be processed in direct call.
 *
 * \param   rba_Dme_UserData_tst* UserData_pst
 * \return  no return value
 * \retval  void
 * \seealso
 * \usedresources
 *********************************************************************
 */
void rba_Dme_BgChecksumAdd12(rba_Dme_UserData_tst *UserData_pst)
{
    /* ***************************************** */
    /* *           calculate checksum            */
    /* ***************************************** */
    uint32 stBackground_u32;
    uint32 numData_u32;
    uint32 adrData_u32;
    uint8  ReadBuffer_au8[RBA_DME_NUM_MAX_COPY];

    stBackground_u32 = RBA_DME_ST_FINISHED;

    numData_u32 = UserData_pst->numBytes_u32  -
                  UserData_pst->numBytesProcessed_u32;
    adrData_u32 = UserData_pst->adrRequest_u32 +
                  UserData_pst->numBytesProcessed_u32;

    if(numData_u32 > RBA_DME_NUM_MAX_COPY)
    {
        numData_u32 = RBA_DME_NUM_MAX_COPY;
        stBackground_u32 = RBA_DME_ST_BUSY;
    }

    UserData_pst->numBytesProcessed_u32 += numData_u32;

    if(rba_Dme_Read(adrData_u32, UserData_pst->ctCalPage_u8, numData_u32, &ReadBuffer_au8[0], 0u) == RBA_DME_ST_FINISHED)
    {
        uint32 Checksum_u32;
        uint32 ctr_u32;

        /* MR12 RULE 11.5 VIOLATION: cast from void pointer is required for universal buffer. State machine ensures proper type. */
        Checksum_u32 = *(uint32*)(UserData_pst->Buffer_pv);

        /* calculate uint8 to uint16 checksum */
        for (ctr_u32 = 0; ctr_u32 < numData_u32; ctr_u32++)
        {
            Checksum_u32 += ReadBuffer_au8[ctr_u32];
        }

        /* MR12 RULE 11.5 VIOLATION: cast from void pointer is required for universal buffer. State machine ensures proper type. */
        *(uint32*)(UserData_pst->Buffer_pv) = Checksum_u32 & 0xFFFFu;

        #ifdef RBA_DME_DEBUG
        if(stBackground_u32 == RBA_DME_ST_FINISHED)
        {
            rba_Dme_DebugLog(0x20u, 1u, 0u, UserData_pst->ctCalPage_u8, UserData_pst->adrRequest_u32, Checksum_u32 & 0xFFFFu);
        }
        #endif
    }
    else
    {
        stBackground_u32 = RBA_DME_ST_PAGE_NOT_VALID;
    }


    if(stBackground_u32 < RBA_DME_ST_BUSY)
    {
        /* set state, poll with rba_Dme_GetState to set state to IDLE */
        UserData_pst->stRequest_u8 = (uint8)stBackground_u32;
    }

    return;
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
