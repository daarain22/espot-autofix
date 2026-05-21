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

#include "Eep.h"
#include "rba_EepAdaptDGS_Prv.h"
#include "rba_EepAdaptDGS_SupplyMem_Cfg.h"
#include "Fee.h"
#if(RBA_EEPADAPTDGS_SUPPLYMEM_AVAILABLE == TRUE)
#include RBA_EEPADAPTDGS_SUPPLYMEM_INCLUDE
#include "Crc.h"
#endif

#if(RBA_EEPADAPTDGS_SUPPLYMEM_AVAILABLE == TRUE)
    #define RBA_EEPADAPTDGS_START_SEC_VAR_CLEARED_8
    #include "rba_EepAdaptDGS_MemMap.h"
        uint8 rba_EepAdaptDGS_ExtMem_auo[RBA_EEPADAPTDGS_SUPPLYMEM_SIZE_WITH_CRC];
    #define RBA_EEPADAPTDGS_STOP_SEC_VAR_CLEARED_8
    #include "rba_EepAdaptDGS_MemMap.h"
    static rba_EepAdaptDGS_Order_tst rba_EepAdaptDGS_Order_st;
#else
    #define RBA_EEPADAPTDGS_START_SEC_DEFAULT_RESET_SAFE_8
    #include "rba_EepAdaptDGS_MemMap.h"
        uint8 rba_EepAdaptDGS_SupplyMem_Order_u8;
    #define RBA_EEPADAPTDGS_STOP_SEC_DEFAULT_RESET_SAFE_8
    #include "rba_EepAdaptDGS_MemMap.h"
#endif

#define RBA_EEPADAPTDGS_START_SEC_VAR_CLEARED_8
#include "rba_EepAdaptDGS_MemMap.h"
    uint8 rba_EepAdaptDGS_SupplyMemInVld_u8;
    uint8 rba_EepAdaptDGS_SupplyMemFin_u8;
#define RBA_EEPADAPTDGS_STOP_SEC_VAR_CLEARED_8
#include "rba_EepAdaptDGS_MemMap.h"

#define RBA_EEPADAPTDGS_START_SEC_LABEL_ONLY
#include "rba_EepAdaptDGS_MemMap.h"
    /* MISRA RULE 8.8 VIOLATION: Variable is a linker label */
    extern uint8 __SUPPLYMEM_START[];
    /* MISRA RULE 8.8 VIOLATION: Variable is a linker label */
    extern uint8 __SUPPLYMEM_SIZE[];
#define RBA_EEPADAPTDGS_STOP_SEC_LABEL_ONLY
#include "rba_EepAdaptDGS_MemMap.h"

#if (EEP_ADAPTER_USED == 1)
#define RBA_EEPADAPTDGS_START_SEC_CODE
#include "rba_EepAdaptDGS_MemMap.h"
Std_ReturnType rba_EepAdaptDGS_ReadSupplyMem(void)
{
    Std_ReturnType stReturn_u8 = E_OK;
    uint8* tmpSupplyMemStart_puo = __SUPPLYMEM_START;

#if(RBA_EEPADAPTDGS_SUPPLYMEM_AVAILABLE == TRUE)
    uint16 tmpCRC_u16;
    uint8 tmpCnt_u8;

    if(rba_EepAdaptDGS_Order_st.OrderType_en == RBA_EEPADAPTDGS_NO_ORDER_E)
    {
        /* Read data from stabi memory */
        stReturn_u8 = RBA_EEPADAPTDGS_SUPPLYMEM_RD(&rba_EepAdaptDGS_ExtMem_auo[0]);

        if(stReturn_u8 == E_OK)
        {
            rba_EepAdaptDGS_Order_st.stOrderSuccess_b = TRUE;
            /* Calculate the CRC16 for data consistency check */
            tmpCRC_u16 = Crc_CalculateCRC16(&rba_EepAdaptDGS_ExtMem_auo[0], RBA_EEPADAPTDGS_SUPPLYMEM_SIZE, RBA_EEPADAPTDGS_SUPPLYMEM_PATTERN, FALSE);

            if((rba_EepAdaptDGS_ExtMem_auo[RBA_EEPADAPTDGS_SUPPLYMEM_SIZE] == (uint8)(tmpCRC_u16 & (uint16)0xFF))
                    && (rba_EepAdaptDGS_ExtMem_auo[RBA_EEPADAPTDGS_SUPPLYMEM_SIZE+1] == (uint8)((tmpCRC_u16 & (uint16)0xFF00)>>8)))
            {
                /* Checksum alright */

                /* Load the data to ram buffer */
                for(tmpCnt_u8=0;tmpCnt_u8<RBA_EEPADAPTDGS_SUPPLYMEM_SIZE;tmpCnt_u8++)
                {
                     tmpSupplyMemStart_puo[tmpCnt_u8] = rba_EepAdaptDGS_ExtMem_auo[tmpCnt_u8];
                }
            }
            else
            {
                stReturn_u8 = E_NOT_OK;
            }
        }
        else
        {
            stReturn_u8 = E_NOT_OK;
        }
    }
    else
    {
        stReturn_u8 = E_NOT_OK;
    }

  #else
    uint8 tmpRetVal;

    rba_EepAdaptDGS_SupplyMemFin_u8 = 0;

    tmpRetVal = Eep_Read(EEP_SUPPLYMEM, tmpSupplyMemStart_puo, &rba_EepAdaptDGS_SupplyMem_Order_u8);

    if (tmpRetVal == EEP_WRITE_I_ACCEPTED)
    {
        /* Order accepted */
        stReturn_u8 = E_OK;
    }
    else
    {
        /* Error handling *** Must be handled by the user ! */
        stReturn_u8 = E_NOT_OK;
    }
  #endif

    return stReturn_u8;
}

Std_ReturnType rba_EepAdaptDGS_WriteSupplyMem(void)
{
    uint8  stReturn_u8 = E_OK;
    uint8* tmpSupplyMemStart_puo = __SUPPLYMEM_START;

  #if(RBA_EEPADAPTDGS_SUPPLYMEM_AVAILABLE == TRUE)

    uint16 tmpCRC_u16=0;
    uint8  tmpCnt_u8;

    /* Load the data to ram buffer */
    for(tmpCnt_u8=0;tmpCnt_u8<RBA_EEPADAPTDGS_SUPPLYMEM_SIZE;tmpCnt_u8++)
    {
        rba_EepAdaptDGS_ExtMem_auo[tmpCnt_u8] = tmpSupplyMemStart_puo[tmpCnt_u8];
    }

    /* Calculate the CRC16 for data consistency check */
    tmpCRC_u16 = Crc_CalculateCRC16(&rba_EepAdaptDGS_ExtMem_auo[0], RBA_EEPADAPTDGS_SUPPLYMEM_SIZE, RBA_EEPADAPTDGS_SUPPLYMEM_PATTERN, FALSE);

    /* Load the checksum to buffer: LSB first */
    rba_EepAdaptDGS_ExtMem_auo[tmpCnt_u8]   = (uint8)(tmpCRC_u16 & (uint16)0xFF);
    rba_EepAdaptDGS_ExtMem_auo[tmpCnt_u8+1] = (uint8)((tmpCRC_u16 & (uint16)0xFF00)>>8);

    /* Write into stabi memory */
    stReturn_u8 = RBA_EEPADAPTDGS_SUPPLYMEM_WR((const uint8 *)&rba_EepAdaptDGS_ExtMem_auo[0]);

    if(stReturn_u8 == E_OK)
    {
        rba_EepAdaptDGS_Order_st.stOrderSuccess_b = TRUE;
    }
    else
    {
        stReturn_u8 = E_NOT_OK;
    }

  #else
    uint8 tmpRetVal;

    rba_EepAdaptDGS_SupplyMemFin_u8 = 0;

    /* activate write order for saving ENVRAM */
    /* MISRA RULE 11.4 VIOLATION: Type cast neccessary and without a problem */
    tmpRetVal = Eep_Write(EEP_SUPPLYMEM, tmpSupplyMemStart_puo, &rba_EepAdaptDGS_SupplyMem_Order_u8);

    if (tmpRetVal == EEP_WRITE_I_ACCEPTED)
    {
        /* Order accepted */
        stReturn_u8 = E_OK;
    }
    else
    {
        /* Error handling *** Must be handled by the user ! */
        stReturn_u8 = E_NOT_OK;
    }
  #endif

    return (stReturn_u8);
}

/**
 ***************************************************************************************************
 * Initialization of the power supply memory.
 *
 * This function handles the initialization of power supply memory. Following steps will be done:
 * - Reload contents of power supply memory
 * - Set the data invalid if the content of ENVRAM is invalid
 *
 * \param          none
 * \return         none
 ***************************************************************************************************
 */
void rba_EepAdaptDGS_SupplyMem_Init(void)
{
    Std_ReturnType tmpRet_u8;
    uint32 i;
    uint8* tmpSupplyMemStart_puo = __SUPPLYMEM_START;
    /* MISRA RULE 11.3 VIOLATION: Variable is a linker label */
    uint32 tmpLen_u8 = (uint32)__SUPPLYMEM_SIZE;

    if (Eep_EnvRamInvld == 1)
    {
        /* ENVRAM invalid: no need to read, data will be marked as invalid */
        rba_EepAdaptDGS_SupplyMemInVld_u8 = 1;
    }
    else
    {
        tmpRet_u8 = rba_EepAdaptDGS_ReadSupplyMem();
        if(tmpRet_u8 == E_OK)
        {
            rba_EepAdaptDGS_SupplyMemInVld_u8 = 0;
        }
        else
        {
            rba_EepAdaptDGS_SupplyMemInVld_u8 = 1;
        }
    }

    if(rba_EepAdaptDGS_SupplyMemInVld_u8)
    {
        /* In case of invalid: initialize the content with default value zero */
        for (i=0;i<tmpLen_u8;i++)
        {
            tmpSupplyMemStart_puo[i] = 0x00;
        }
    }
    return;
}

void rba_EepAdaptDGS_SupplyMem_Proc(void)
{
#if(RBA_EEPADAPTDGS_SUPPLYMEM_AVAILABLE == TRUE)
#else
    switch(rba_EepAdaptDGS_SupplyMem_Order_u8)
    {
        case EEP_ORDSTAT_I_PENDING:
            /* Do nothing, wait */
            break;

        case EEP_ORDSTAT_I_SUCCEEDED:
            rba_EepAdaptDGS_SupplyMemFin_u8 = 1;
            break;

        default:
            rba_EepAdaptDGS_SupplyMemFin_u8 = 2;
            break;
    }
#endif
    return;
}

#define RBA_EEPADAPTDGS_STOP_SEC_CODE
#include "rba_EepAdaptDGS_MemMap.h"
#endif

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/
