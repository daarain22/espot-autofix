/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************  
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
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
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *
 ***************************************************************************************************
</RBHead>*/

/*!
 * \rba_comp rba_IoExtFscInjS
 *  @{
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "rba_IoExtFscInjS.h"
#if (!defined(RBA_IOEXTFSCINJS_AR_RELEASE_MAJOR_VERSION) || (RBA_IOEXTFSCINJS_AR_RELEASE_MAJOR_VERSION != 4))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOEXTFSCINJS_AR_RELEASE_MINOR_VERSION) || (RBA_IOEXTFSCINJS_AR_RELEASE_MINOR_VERSION != 0))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#ifdef RBA_IOEXTFSCINJS_CFG_MODULE_ACTIVE /* include rba_IoExtFscInjS.h before! */

#include "rba_IoExtFscInjS_Cfg_SchM.h"
#include "rba_IoExtFscInjS_Prv.h"

/* if any of the counter values show a diff more than 120 ms, store an error bit */
#define RBA_IOEXTFSCINJS_TI_COUNTER_ERROR_THRESHOLD 120000000

/*
 ***************************************************************************************************
 * Local type definitions
 ***************************************************************************************************
 */

typedef struct
{
    sint32*                             xDestPtr_ps32;
    sint32                              xResult_s32;
    uint16                              xHistory_au16[RBA_IOEXTFSCINJS_MAX_BANKS];
    uint8                               ctBankCbk_u8;
    rba_IoExtFscInjS_xMethodStatus_ten  stState_en;
} rba_IoExtFscInjS_xGetTiCounterStatus_tst;

/*
 ***************************************************************************************************
 * Global / Static variables
 ***************************************************************************************************
 */

#define RBA_IOEXTFSCINJS_START_SEC_VAR_CLEARED_16
#include "rba_IoExtFscInjS_MemMap.h"
uint16 rba_IoExtFscInjS_xComBufGetTiCounter_u16;
#define RBA_IOEXTFSCINJS_STOP_SEC_VAR_CLEARED_16
#include "rba_IoExtFscInjS_MemMap.h"

#define RBA_IOEXTFSCINJS_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_IoExtFscInjS_MemMap.h"
static rba_IoExtFscInjS_xGetTiCounterStatus_tst rba_IoExtFscInjS_xGetTiCounterStatus_st;
#define RBA_IOEXTFSCINJS_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_IoExtFscInjS_MemMap.h"

/*
 ***************************************************************************************************
 * Code
 ***************************************************************************************************
 */

#define RBA_IOEXTFSCINJS_START_SEC_CODE
#include "rba_IoExtFscInjS_MemMap.h"
static void rba_IoExtFscInjS_GetTiCounterCbk(void);
static Std_ReturnType rba_IoExtFscInjS_GetTiCounterActvMethod(uint8 ctBank_u8);

/*!
 ***************************************************************************************************
 * \brief Get TiCounter, the injection duration counter value, for all banks.
 *
 * Calling this function triggers reading the TiCounter for the first injection bank.
 * After the SPI method has finished, the next bank will be read.
 * When reading of all banks is finished, the overall value is calculated.
 * Then the configured callback function (if any) is triggered.
 * When an error occurs, common error bit is set.
 *
 * Further requests to this function will be rejected until the first one is completed.
 *
 * \note                This function is only called indirectly with generated Macros which are
 *                      accessible via rba_IoSigFsc.
 *
 * \param [out]         xDest_cps32 address to write the TiCounter value to (valid after callback is triggered)
 *
 * \retval E_OK         First bank will be read, configured callback is triggered on error or success
 * \retval E_NOT_OK     Error reading first bank, configured callback will not be called
 ***************************************************************************************************
 */
Std_ReturnType rba_IoExtFscInjS_GetTiCounter ( sint32* const xDest_cps32 )
{
    Std_ReturnType        retValue_u8;

    /* Make sure we are initialized */
    retValue_u8 = rba_IoExtFscInjS_IsStateReady();

    if ( E_OK == retValue_u8 )
    {
        retValue_u8 = E_NOT_OK;

        /* Step 1: Check if all GetRequest is free, */
        /* be reentrant, use lock as short as possible */
        SchM_Enter_rba_IoExtFscInjS_SpiRequest();
        if ( RBA_IOEXTFSCINJS_SPIGETREQ_FREE == rba_IoExtFscInjS_xGetTiCounterStatus_st.stState_en )
        {
            rba_IoExtFscInjS_xGetTiCounterStatus_st.stState_en = RBA_IOEXTFSCINJS_SPIGETREQ_BUSY;
            retValue_u8 = E_OK;
        }
        SchM_Exit_rba_IoExtFscInjS_SpiRequest();

        /* Step 2: Start Get method for the first bank */
        if ( E_OK == retValue_u8 )
        {
            rba_IoExtFscInjS_xGetTiCounterStatus_st.xResult_s32 = 0;
            rba_IoExtFscInjS_xGetTiCounterStatus_st.xDestPtr_ps32 = xDest_cps32;
            rba_IoExtFscInjS_xGetTiCounterStatus_st.ctBankCbk_u8 = RBA_IOEXTFSCINJS_BANK0;
            retValue_u8 = rba_IoExtFscInjS_GetTiCounterActvMethod(RBA_IOEXTFSCINJS_BANK0);
        }
    }
    return retValue_u8;
}

/*!
 ***************************************************************************************************
 * \brief Activate SPI method to read the injection duration of one bank.
 *
 * Start SPI method via rba_IoExtFscSrv.
 *
 * \param [in]          ctBank_u8 the bank to read
 *
 * \retval E_OK         SPI Method is started without error
 * \retval E_NOT_OK     SPI Method returned error, there will be no SPI callback
 ***************************************************************************************************
 */
static Std_ReturnType rba_IoExtFscInjS_GetTiCounterActvMethod(uint8 ctBank_u8)
{
    Std_ReturnType               retValue_u8 = E_OK;
    rba_IoExtFscSrv_MethodId_ten idxSpiMeth_en;
    uint16                       xAbsDRamAddr_u16;
    uint8                        idxDev_u8;
    uint8                        idxDRamInstInfo_u8;

    /* Get the SPI Set method for this bank */
    idxSpiMeth_en = rba_IoExtFscInjS_xBankInfo_cast[ctBank_u8].idxSpiMethGetTiCounter_en;
    /* Get the DRAM instance number for this bank */
    idxDRamInstInfo_u8 = rba_IoExtFscInjS_xBankInfo_cast[ctBank_u8].idxDRamInstInfo_u8;
    /* Get the absolute DRAM address of the banks dataset selector */
    xAbsDRamAddr_u16 = rba_IoExtFscInjS_xDRamInstInfo_cast[idxDRamInstInfo_u8].xDRamInstBaseAddr_u16;
    xAbsDRamAddr_u16 += rba_IoExtFscInjS_xBankInfo_cast[ctBank_u8].xRelAdrTiCounter_u16;
    /* Request a bank parameter update */
    if ( E_OK != rba_IoExtFscSrv_ActvMethod( idxSpiMeth_en,
                                             xAbsDRamAddr_u16,
                                             &rba_IoExtFscInjS_GetTiCounterCbk ) )
    {
        /* store error and release method */
        idxDev_u8 = rba_IoExtFscInjS_xBankInfo_cast[ctBank_u8].idxDev_u8;
        rba_IoExtFscInjS_SetCommonError(idxDev_u8, RBA_IOEXTFSCINJS_POS_CE_SPIREQ);
#if (RBA_IOEXTFSCINJS_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTFSCINJS_MODULE_ID, RBA_IOEXTFSCINJS_INSTANCE_ID,
                               RBA_IOEXTFSCINJS_SERVICE_ID_GETTICOUNTER, RBA_IOEXTFSCINJS_DET_ID_SPIREQ);
#endif
        rba_IoExtFscInjS_xGetTiCounterStatus_st.stState_en = RBA_IOEXTFSCINJS_SPIGETREQ_FREE;
        retValue_u8 = E_NOT_OK;
    }
    return retValue_u8;
}

/*!
 ***************************************************************************************************
 * \brief SPI method callback, called by rba_IoExtFscSrv
 *
 * This function is called from the rba_IoExtFscSrv when the SPI communication is finished.
 * It will process possible errors and trigger the SPI method or call user callback function when finished.
 ***************************************************************************************************
 */
static void rba_IoExtFscInjS_GetTiCounterCbk(void)
{
    /* rba_IoExtFscInjS_IsStateReady() not needed because we are only called internally */
    uint32  methodError_u32;
    uint8   ctBankCbk_u8;
    uint8   idxDev_u8;
    uint8   idxCallback_u8;
    void    (*xCallback_pfct)(void);

    if ( RBA_IOEXTFSCINJS_SPIGETREQ_BUSY == rba_IoExtFscInjS_xGetTiCounterStatus_st.stState_en )
    {
        /* be reentrant, use lock as short as possible */
        SchM_Enter_rba_IoExtFscInjS_SpiRequest();
        ctBankCbk_u8 = rba_IoExtFscInjS_xGetTiCounterStatus_st.ctBankCbk_u8;
        rba_IoExtFscInjS_xGetTiCounterStatus_st.ctBankCbk_u8 ++;
        SchM_Exit_rba_IoExtFscInjS_SpiRequest();

        /* Get parameter callback index */
        idxCallback_u8 = rba_IoExtFscInjS_xParaInfo_cast[RBA_IOEXTFSCINJS_PARA_IDX_TICOUNTER].xCallbackIdx_u8;

        /* Store user callback pointer on stack, because it may be overwritten as soon as we set RBA_IOEXTFSCINJS_SPIGETREQ_FREE */
        xCallback_pfct = rba_IoExtFscInjS_xParaCbk_catpfct [idxCallback_u8];

        /* Check if SPI transmission was successful */
        if(   ( E_OK != rba_IoExtFscSrv_GetMethodError( rba_IoExtFscInjS_xBankInfo_cast[ctBankCbk_u8].idxSpiMethGetBankPara_en,
                                                        &methodError_u32 ) )
           || ( RBA_IOEXTFSCSRV_METHOD_ERROR_OK != methodError_u32 )
          )
        {
            /* store the error in device specific common error status */
            idxDev_u8 = rba_IoExtFscInjS_xBankInfo_cast[ctBankCbk_u8].idxDev_u8;
            rba_IoExtFscInjS_SetCommonError(idxDev_u8, RBA_IOEXTFSCINJS_POS_CE_SPITX);
#if (RBA_IOEXTFSCINJS_CFG_DEV_ERROR_DETECT == STD_ON)
            (void) Det_ReportError(RBA_IOEXTFSCINJS_MODULE_ID, RBA_IOEXTFSCINJS_INSTANCE_ID,
                                   RBA_IOEXTFSCINJS_SERVICE_ID_GETTICOUNTER, RBA_IOEXTFSCINJS_DET_ID_SPITX);
#endif

            /* Release */
            rba_IoExtFscInjS_xGetTiCounterStatus_st.stState_en = RBA_IOEXTFSCINJS_SPIGETREQ_FREE;

            /* Call the Higher SW callback */
            if ( NULL_PTR != xCallback_pfct )
            {
                xCallback_pfct();
            }
        }
        else
        {
            uint16 result_u16 = 0;
            sint32 result_s32 = 0;

            /* Handle overflow on this bank */
            if (rba_IoExtFscInjS_xComBufGetTiCounter_u16 < rba_IoExtFscInjS_xGetTiCounterStatus_st.xHistory_au16[ctBankCbk_u8])
            {
                /* Add rest before overflow to the result */
                result_u16 += ( 0xFFFFu - rba_IoExtFscInjS_xGetTiCounterStatus_st.xHistory_au16[ctBankCbk_u8] );
                /* Add current TiCounter value of this bank to the result */
                result_u16 += rba_IoExtFscInjS_xComBufGetTiCounter_u16;
                /* We do not take 0x10000 instead of 0xFFFF as minuend, since this will rise a MISRA warning (0x10000 is not uint16) */
                result_u16 += 1;
            }
            else 
            {
                /* Add difference of TiCounter value of this bank to the result */
                result_u16 += rba_IoExtFscInjS_xComBufGetTiCounter_u16 - rba_IoExtFscInjS_xGetTiCounterStatus_st.xHistory_au16[ctBankCbk_u8];
            }

            /* Remember historic value for delta calculation and overflow detection */
            rba_IoExtFscInjS_xGetTiCounterStatus_st.xHistory_au16[ctBankCbk_u8] = rba_IoExtFscInjS_xComBufGetTiCounter_u16;

            /* Build overall sum of injection time in nanoseconds
               Maximum time of rba_IoExtFscSrv_TimerVal2NanoSeconds with maximum prescaler 16 is 167,1 ms (timer value 0xF5C2)
               This is sufficient, since the timer can hold 174 ms as maximum, and because of that, there is a requirement
               that we have to be called each 100 ms */
            result_s32 = rba_IoExtFscSrv_TimerVal2NanoSeconds(result_u16,RBA_IOEXTFSCINJS_COUNTER3_PRESCALER);

            /* We have to be called every 100 ms, or else information can get lost
             * If we find a injection duration over the threshold, or an overflow in srv function, we throw an error */
            if ( (result_s32 > RBA_IOEXTFSCINJS_TI_COUNTER_ERROR_THRESHOLD) || (result_s32 < 0) )
            {
                idxDev_u8 = rba_IoExtFscInjS_xBankInfo_cast[ctBankCbk_u8].idxDev_u8;
                rba_IoExtFscInjS_SetCommonError(idxDev_u8, RBA_IOEXTFSCINJS_POS_CE_TICOUNTOVR);
#if (RBA_IOEXTFSCINJS_CFG_DEV_ERROR_DETECT == STD_ON)
                (void) Det_ReportError(RBA_IOEXTFSCINJS_MODULE_ID, RBA_IOEXTFSCINJS_INSTANCE_ID,
                                       RBA_IOEXTFSCINJS_SERVICE_ID_GETTICOUNTER, RBA_IOEXTFSCINJS_DET_ID_TICOUNTOVR);
#endif
            }

            rba_IoExtFscInjS_xGetTiCounterStatus_st.xResult_s32 += result_s32;

            ctBankCbk_u8 ++;

            if ( ctBankCbk_u8 < ((uint8) RBA_IOEXTFSCINJS_NUM_BANKS) )
            {
                /* Continue with next Bank */
                if ( E_OK != rba_IoExtFscInjS_GetTiCounterActvMethod(ctBankCbk_u8) )
                {
                    /* When we get here, the error bit is already set */
                    /* since there is no SPI callback pending now, */
                    /* we have to call the Higher SW callback directly */
                    if ( NULL_PTR != xCallback_pfct )
                    {
                        xCallback_pfct();
                    }
                }
            }
            else
            {
                /* Now all SPI communications have been completed! */
                /* Write physical value in microseconds to destination */
                if ( NULL_PTR != rba_IoExtFscInjS_xGetTiCounterStatus_st.xDestPtr_ps32 )
                {
                    *rba_IoExtFscInjS_xGetTiCounterStatus_st.xDestPtr_ps32 =
                    (rba_IoExtFscInjS_xGetTiCounterStatus_st.xResult_s32 / 1000);
                }

                /* Release */
                rba_IoExtFscInjS_xGetTiCounterStatus_st.stState_en = RBA_IOEXTFSCINJS_SPIGETREQ_FREE;

                /* Call the Higher SW callback */
                if ( NULL_PTR != xCallback_pfct )
                {
                    xCallback_pfct();
                }
            }
        }
    }
}
/**************************************************************************************************/

#define RBA_IOEXTFSCINJS_STOP_SEC_CODE
#include "rba_IoExtFscInjS_MemMap.h"

#endif /* RBA_IOEXTFSCINJS_CFG_MODULE_ACTIVE */

/*! @} */
