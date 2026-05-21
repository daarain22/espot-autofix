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

/*
 ***************************************************************************************************
 * Local type definitions
 ***************************************************************************************************
 */

typedef struct
{
    rba_IoExtFscInjS_xMethodStatus_ten  stState_en;
    uint8                               ctBankCbk_u8;
} rba_IoExtFscInjS_xSetGlobDSetSelStatus_tst;

/*
 ***************************************************************************************************
 * Global / Static variables
 ***************************************************************************************************
 */

#define RBA_IOEXTFSCINJS_START_SEC_VAR_CLEARED_16
#include "rba_IoExtFscInjS_MemMap.h"
/* Communication buffers for bank specific data (1 comm buffer per bank required) */
uint16 rba_IoExtFscInjS_xComBufSetBankPara_au16[RBA_IOEXTFSCINJS_MAX_BANKS];
#define RBA_IOEXTFSCINJS_STOP_SEC_VAR_CLEARED_16
#include "rba_IoExtFscInjS_MemMap.h"

#define RBA_IOEXTFSCINJS_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_IoExtFscInjS_MemMap.h"
static rba_IoExtFscInjS_xSetGlobDSetSelStatus_tst rba_IoExtFscInjS_xSetGlobDSetSelStatus_st;
#define RBA_IOEXTFSCINJS_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_IoExtFscInjS_MemMap.h"

/*
 ***************************************************************************************************
 * Code
 ***************************************************************************************************
 */
#define RBA_IOEXTFSCINJS_START_SEC_CODE
#include "rba_IoExtFscInjS_MemMap.h"
static void rba_IoExtFscInjS_SetDSetSelCbk(void);
static Std_ReturnType rba_IoExtFscInjS_SetDSetSelActvMethod (uint8 idxBank_u8);


/*!
 ***************************************************************************************************
 * \brief Set dataset selection for all banks.
 *
 * Calling this function triggers updating the data set selection.
 * The provided 32-bit parameter (4 bits per injector) is divided into the parts
 * of the bank-specific dataset selection words which are transmitted.
 * The function starts with the first injection bank.
 * After the SPI method has finished, the next bank will be updated.
 * When update of all banks is finished, the configured callback function (if any) is triggered.
 * When an error occurs, common error bit is set.
 *
 * \note                This function is only called indirectly with generated Macros which are
 *                      accessible via rba_IoSigFsc.
 *
 * \param [in]          xDSetSelWord_cs32 32 bit value, bits 0..3 dset for first cyl., bits 4..7 dset for second cyl., etc
 *
 * \retval E_OK         First bank will be updated, configured callback is triggered on error or success
 * \retval E_NOT_OK     Error while updating first bank, configured callback will not be called
 ***************************************************************************************************
 */
Std_ReturnType rba_IoExtFscInjS_SetGlobDSetSel ( const sint32 xDSetSelWord_cs32 )
{
    Std_ReturnType  retValue_u8;
    uint8           i;

    /* Make sure we are initialized */
    retValue_u8 = rba_IoExtFscInjS_IsStateReady();

    if ( E_OK == retValue_u8 )
    {
        retValue_u8 = E_NOT_OK;

        /* be reentrant, use lock as short as possible */
        SchM_Enter_rba_IoExtFscInjS_SpiRequest();
        if ( RBA_IOEXTFSCINJS_SPIGETREQ_FREE == rba_IoExtFscInjS_xSetGlobDSetSelStatus_st.stState_en )
        {
            /* it is free, thus block it and locally store that this instance is allowed */
            /*  to use the method */
            rba_IoExtFscInjS_xSetGlobDSetSelStatus_st.stState_en = RBA_IOEXTFSCINJS_SPIGETREQ_BUSY;
            retValue_u8 = E_OK;
        }
        SchM_Exit_rba_IoExtFscInjS_SpiRequest();

        if ( E_OK == retValue_u8 )
        {
            /* - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */
            /* Step 1: Clear the buffer which is going to contain the Dataset selector words             */
            for ( i = 0; i < ((uint8) RBA_IOEXTFSCINJS_NUM_BANKS) ; i++ )
            {
                rba_IoExtFscInjS_xComBufSetBankPara_au16[i] = 0x0000;  /* Clear stDsSel of this bank */
            }
            /* - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */
            /* Step 2: Encode the injector specific parts into bank specific stDsSel words               */
            for ( i = 0; i < ((uint8) RBA_IOEXTFSCINJS_NUM_INJECTORS) ; i++ )
            {
                uint8               idxRelNum_u8;
                uint8               idxBank_u8;
                uint16              stDsSelBank_u16;
                uint16              stDsSelInj_u16;
                /* Get the relative number of the injector in the bank                                   */
                idxRelNum_u8 = rba_IoExtFscInjS_xInjectorInfo_cast[i].idxRelNum_u8;
                /* Get the bank number of this injector                                                  */
                idxBank_u8   = rba_IoExtFscInjS_xInjectorInfo_cast[i].idxBank_u8;
                /* Get the injectors dataset selector bits from the code word: 4bits per injector        */
                stDsSelInj_u16  = (uint16)(((uint32) xDSetSelWord_cs32) >> (i*4));
                /* The dataset selector must not be greater than 3 (=2bits)                              */
                stDsSelInj_u16 &= 0x0003u;
                /* Encode the new dataset selector bits in the Microcode compatible format               */
                stDsSelInj_u16  = stDsSelInj_u16 << (idxRelNum_u8*2);
                /* Now insert the computed bitfield into the bank specific stDsSel buffer                */
                stDsSelBank_u16    = rba_IoExtFscInjS_xComBufSetBankPara_au16[idxBank_u8];
                stDsSelBank_u16   &= (uint16)~( 0x0003uL << (idxRelNum_u8*2) );
                stDsSelBank_u16   |= stDsSelInj_u16;
                rba_IoExtFscInjS_xComBufSetBankPara_au16[idxBank_u8] = stDsSelBank_u16;
            }

            /* - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */
            /* Step 3: Start the SPI methods to write the bank specific dataset selectors                */
            /* now the method is reserved for this instance, processing can start */
            rba_IoExtFscInjS_xSetGlobDSetSelStatus_st.ctBankCbk_u8 = RBA_IOEXTFSCINJS_BANK0;

            retValue_u8 = rba_IoExtFscInjS_SetDSetSelActvMethod(RBA_IOEXTFSCINJS_BANK0);
        }
    }
    /* - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */
    return retValue_u8;
}

/*!
 ***************************************************************************************************
 * \brief Activate SPI method to update the dataset selection of one bank.
 *
 * Start SPI method via rba_IoExtFscSrv.
 *
 * \param [in]          idxBank_u8 the bank to update
 *
 * \retval E_OK         SPI Method is started without error
 * \retval E_NOT_OK     SPI Method returned error, there will be no SPI callback
 ***************************************************************************************************
 */
static Std_ReturnType rba_IoExtFscInjS_SetDSetSelActvMethod (uint8 idxBank_u8)
{
    Std_ReturnType  retValue_u8 = E_OK;
    uint8           idxBnkOnDev_u8;
    uint8           idxDRamInstInfo_u8;
    uint16          xAbsDRamAddr_u16;
    rba_IoExtFscSrv_MethodId_ten idxSpiMeth_en;

    /* Get the SPI Set method for this bank                                                  */
    idxSpiMeth_en   = rba_IoExtFscInjS_xBankInfo_cast[idxBank_u8].idxSpiMethSetBankPara_en;
    /* Get the DRAM instance number for this bank                                        */
    idxDRamInstInfo_u8 = rba_IoExtFscInjS_xBankInfo_cast[idxBank_u8].idxDRamInstInfo_u8;
    /* Get the absolute DRAM address of the banks dataset selector                       */
    xAbsDRamAddr_u16 = rba_IoExtFscInjS_xDRamInstInfo_cast[idxDRamInstInfo_u8].xDRamInstBaseAddr_u16;
    xAbsDRamAddr_u16 += rba_IoExtFscInjS_xBankInfo_cast[idxBank_u8].xRelAdrDSetSel_u16;
    /* Request a bank parameter update                                                       */
    if ( E_OK != rba_IoExtFscSrv_ActvMethod( idxSpiMeth_en,
                                                 xAbsDRamAddr_u16,
                                                 &rba_IoExtFscInjS_SetDSetSelCbk ) )
    {
        retValue_u8 = E_NOT_OK;
        idxBnkOnDev_u8 = rba_IoExtFscInjS_xBankInfo_cast[idxBank_u8].idxDev_u8;
        /* store error and release method */
        rba_IoExtFscInjS_SetCommonError(idxBnkOnDev_u8, RBA_IOEXTFSCINJS_POS_CE_SPIREQ);
#if (RBA_IOEXTFSCINJS_CFG_DEV_ERROR_DETECT == STD_ON)
            (void) Det_ReportError(RBA_IOEXTFSCINJS_MODULE_ID, RBA_IOEXTFSCINJS_INSTANCE_ID,
                                   RBA_IOEXTFSCINJS_SERVICE_ID_SETGLOBDSETSEL, RBA_IOEXTFSCINJS_DET_ID_SPIREQ);
#endif
        rba_IoExtFscInjS_xSetGlobDSetSelStatus_st.stState_en = RBA_IOEXTFSCINJS_SPIGETREQ_FREE;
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
static void rba_IoExtFscInjS_SetDSetSelCbk (void)
{
    /* rba_IoExtFscInjS_IsStateReady() not needed because we are only called internally */
    uint8   idxBnkOnDev_u8;
    uint8   ctBankCbk_u8;
    uint32  methodError_u32;
    void    (*xCallback_pfct)(void);
    uint8   idxCallback_u8;

    if ( RBA_IOEXTFSCINJS_SPIGETREQ_BUSY == rba_IoExtFscInjS_xSetGlobDSetSelStatus_st.stState_en )
    {
        /* be reentrant, use lock as short as possible */
        SchM_Enter_rba_IoExtFscInjS_SpiRequest();
        ctBankCbk_u8 = rba_IoExtFscInjS_xSetGlobDSetSelStatus_st.ctBankCbk_u8;
        rba_IoExtFscInjS_xSetGlobDSetSelStatus_st.ctBankCbk_u8++;
        SchM_Exit_rba_IoExtFscInjS_SpiRequest();

        /* Get parameter callback index */
        idxCallback_u8 = rba_IoExtFscInjS_xParaInfo_cast[RBA_IOEXTFSCINJS_PARA_IDX_DSETSEL].xCallbackIdx_u8;

        /* Store user callback pointer on stack, because it may be overwritten as soon as we set RBA_IOEXTFSCINJS_SPIGETREQ_FREE */
        xCallback_pfct = rba_IoExtFscInjS_xParaCbk_catpfct [idxCallback_u8];

        /* check the communication errors */
        if(   ( E_OK != rba_IoExtFscSrv_GetMethodError( rba_IoExtFscInjS_xBankInfo_cast[ctBankCbk_u8].idxSpiMethSetBankPara_en,
                                                        &methodError_u32 ) )
           || ( RBA_IOEXTFSCSRV_METHOD_ERROR_OK != methodError_u32 )
          )
        {
            /* store the error in device specific common error status */
            idxBnkOnDev_u8 = rba_IoExtFscInjS_xBankInfo_cast[ctBankCbk_u8].idxDev_u8;
            rba_IoExtFscInjS_SetCommonError(idxBnkOnDev_u8, RBA_IOEXTFSCINJS_POS_CE_SPITX);
#if (RBA_IOEXTFSCINJS_CFG_DEV_ERROR_DETECT == STD_ON)
            (void) Det_ReportError(RBA_IOEXTFSCINJS_MODULE_ID, RBA_IOEXTFSCINJS_INSTANCE_ID,
                                   RBA_IOEXTFSCINJS_SERVICE_ID_SETGLOBDSETSEL, RBA_IOEXTFSCINJS_DET_ID_SPITX);
#endif
            /* release the method */
            rba_IoExtFscInjS_xSetGlobDSetSelStatus_st.stState_en = RBA_IOEXTFSCINJS_SPIGETREQ_FREE;

            /* if existing call the user callback */
            if ( NULL_PTR != xCallback_pfct )
            {
                xCallback_pfct();
            }
        }
        else
        {
            ctBankCbk_u8++;

            if ( ctBankCbk_u8 < ((uint8) RBA_IOEXTFSCINJS_NUM_BANKS) )
            {
                /* Continue with next Bank */
                if ( E_OK != rba_IoExtFscInjS_SetDSetSelActvMethod(ctBankCbk_u8) )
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
                /* release the method */
                rba_IoExtFscInjS_xSetGlobDSetSelStatus_st.stState_en = RBA_IOEXTFSCINJS_SPIGETREQ_FREE;

                /* if existing call the user callback */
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
