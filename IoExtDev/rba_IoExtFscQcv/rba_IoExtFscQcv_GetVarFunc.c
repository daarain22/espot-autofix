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
 *************************************************************************
</RBHead>*/
 
/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "rba_IoExtFscQcv.h"

#if((defined RBA_IOEXTFSCQCV_DEF_MAXNOFSIG) && (RBA_IOEXTFSCQCV_DEF_MAXNOFSIG > 0))
/*
 ***************************************************************************************************
 * local type definitions
 ***************************************************************************************************
 */
typedef struct
{
    rba_IoExtFscQcv_methodStatus_ten    status_en;
    rba_IoExtFscSrv_MethodId_ten        spiMethod_en;
    rba_IoExtFscQcv_ConvMode_ten        convMode_en;
    sint32 *                            dest_ps32;
    void                                (* userCallback_pfct)(void);
    sint32                              readConvVal_s32;
} rba_IoExtFscQcv_GetMethodStatus_tst;


/*
 ***************************************************************************************************
 * static variables
 ***************************************************************************************************
 */
#define  RBA_IOEXTFSCQCV_START_SEC_VAR_INIT_UNSPECIFIED
#include "rba_IoExtFscQcv_MemMap.h"
    static rba_IoExtFscQcv_GetMethodStatus_tst rba_IoExtFscQcv_GetVarMethodStatus_ast[RBA_IOEXTFSCQCV_DEF_MAXNOFSIG] =
        RBA_IOEXTFSCQCV_INIT_GETVARMETHOD;
#define  RBA_IOEXTFSCQCV_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "rba_IoExtFscQcv_MemMap.h"

/*
 ***************************************************************************************************
 * local prototypes
 ***************************************************************************************************
 */
#define  RBA_IOEXTFSCQCV_START_SEC_CODE
#include "rba_IoExtFscQcv_MemMap.h"
    static void rba_IoExtFscQcv_GetVarCallback_0 (void);
    #if (RBA_IOEXTFSCQCV_DEF_MAXNOFSIG > 1)
    static void rba_IoExtFscQcv_GetVarCallback_1 (void);
    #endif

/*
 ***************************************************************************************************
 * rba_IoExtFscQcv_GetVarFuncInit
 *
 * This function is enabling the getvar communication.
 *
 * \return          Std_ReturnType      indication if action done
 * \retval          (E_OK) : action done
 * \retval          (E_NOT_OK): action NOT done
 *
 ***************************************************************************************************
 */
Std_ReturnType rba_IoExtFscQcv_GetVarFuncInit(void)
{
    rba_IoExtFscQcv_GetVarMethodStatus_ast[0].status_en = RBA_IOEXTFSCQCV_SPIMETHOD_FREE;
    #if (RBA_IOEXTFSCQCV_DEF_MAXNOFSIG > 1)
    rba_IoExtFscQcv_GetVarMethodStatus_ast[1].status_en = RBA_IOEXTFSCQCV_SPIMETHOD_FREE;
    #endif
    return E_OK;
}

/*
 ***************************************************************************************************
 * rba_IoExtFscQcv_GetVarFunc
 *
 * This function is preparing the transmission data to hand it over to the SRV service.
 *
 * \param           sigIdx_u16           number of the qcv signal
 * \param           spiMethod_en        name of the SPI method
 * \param           convMode_en         conversion type raw -> phys
 * \param           adress_u16          address inside the eMGS to read from
 * \param           dest_ps32           pointer to the user variable the result shall be written to
 * \param           userCallback_pfct     user callback pointer (if configured, else NULL_PTR)
 * \return          Std_ReturnType      indication if action done
 * \retval          (E_OK) : action done
 * \retval          (E_NOT_OK): action NOT done
 *
 ***************************************************************************************************
 */
Std_ReturnType rba_IoExtFscQcv_GetVarFunc ( uint16                          sigIdx_u16,
                                            rba_IoExtFscSrv_MethodId_ten      spiMethod_en,
                                            rba_IoExtFscQcv_ConvMode_ten    convMode_en,
                                            uint16                          adress_u16,
                                            sint32                          * dest_ps32,
                                            void                            (* userCallback_pfct)(void)
                                          )
{
    boolean spiMethodfree_b     = FALSE;
    Std_ReturnType returnVal_u8 = E_NOT_OK;

    /* check if the method is free and block it, must be under interrupt suspension */
    SchM_Enter_rba_IoExtFscQcv_GetVarFunc();
    if (rba_IoExtFscQcv_GetVarMethodStatus_ast[sigIdx_u16].status_en == RBA_IOEXTFSCQCV_SPIMETHOD_FREE)
    {
        /* it is free, thus block it and locally store that this instance is allowed
        *  to use the method */
        rba_IoExtFscQcv_GetVarMethodStatus_ast[sigIdx_u16].status_en = RBA_IOEXTFSCQCV_SPIMETHOD_USED;
        spiMethodfree_b = TRUE;
    }
    SchM_Exit_rba_IoExtFscQcv_GetVarFunc();

    /* now the method is reserved for this instance, processing can start */
    if (spiMethodfree_b == TRUE)
    {
        /* store the method parameters */
        rba_IoExtFscQcv_GetVarMethodStatus_ast[sigIdx_u16].spiMethod_en      = spiMethod_en;
        rba_IoExtFscQcv_GetVarMethodStatus_ast[sigIdx_u16].convMode_en       = convMode_en;
        rba_IoExtFscQcv_GetVarMethodStatus_ast[sigIdx_u16].dest_ps32         = dest_ps32;
        rba_IoExtFscQcv_GetVarMethodStatus_ast[sigIdx_u16].userCallback_pfct = userCallback_pfct;

        /* fill the SPI buffer */
        rba_IoExtFscQcv_SpiRdPara_ast[sigIdx_u16].data_u16 = 0;

        /* call the SRV function */
        #if (RBA_IOEXTFSCQCV_DEF_MAXNOFSIG > 1)
        if (sigIdx_u16 == 0)
        {
        #endif
            returnVal_u8 = rba_IoExtFscSrv_ActvMethod(spiMethod_en, adress_u16, &rba_IoExtFscQcv_GetVarCallback_0);
        #if (RBA_IOEXTFSCQCV_DEF_MAXNOFSIG > 1)
        }
        else
        {
            returnVal_u8 = rba_IoExtFscSrv_ActvMethod(spiMethod_en, adress_u16, &rba_IoExtFscQcv_GetVarCallback_1);
        }
        #endif

        if (returnVal_u8 == E_NOT_OK)
        {
            /* store error and release method */
            rba_IoExtFscQcv_SetCommonError(sigIdx_u16, RBA_IOEXTFSCQCV_POS_CE_SPIREQ);
            rba_IoExtFscQcv_GetVarMethodStatus_ast[sigIdx_u16].status_en = RBA_IOEXTFSCQCV_SPIMETHOD_FREE;
        }
    }

    return returnVal_u8;
}

/*
 ***************************************************************************************************
 * rba_IoExtFscQcv_GetVarCallback
 *
 * This function is called from the SRV when the SPI communication is finished.
 * It will process possible errors and write the converted vaule to the user adress.
 *
 * \param           void
 * \return          void
 *
 ***************************************************************************************************
 */
LOCAL_INLINE void rba_IoExtFscQcv_GetVarCallback_x (uint32 sigIdx_u32);
LOCAL_INLINE void rba_IoExtFscQcv_GetVarCallback_x (uint32 sigIdx_u32)
{
    uint32 xError_u32;
    boolean commError_b = FALSE;
    #if (RBA_IOEXTFSCQCV_DEF_MAXNOFSIG > 1)
    rba_IoExtFscQcv_methodStatus_ten status_en = RBA_IOEXTFSCQCV_SPIMETHOD_FREE;
    uint32 sigIdxTemp_u32;
    boolean compReadConvVal_b = TRUE;
    #endif

    /* start the actual processing */
    if ((E_OK == rba_IoExtFscSrv_GetMethodError
            (rba_IoExtFscQcv_GetVarMethodStatus_ast[sigIdx_u32].spiMethod_en, &xError_u32)) &&
        (xError_u32 == 0uL))
    {
        /* convert the raw data to physical values and write the result back to user */
        switch (rba_IoExtFscQcv_GetVarMethodStatus_ast[sigIdx_u32].convMode_en)
        {
            case RBA_IOEXTFSCQCV_CONVMODE_TIME_SUB6:
            case RBA_IOEXTFSCQCV_CONVMODE_TIME_SUB5:
            case RBA_IOEXTFSCQCV_CONVMODE_TIME_SUB4:
            case RBA_IOEXTFSCQCV_CONVMODE_TIME_SUB3:
            case RBA_IOEXTFSCQCV_CONVMODE_TIME_SUB2:
            case RBA_IOEXTFSCQCV_CONVMODE_TIME_SUB1:
            case RBA_IOEXTFSCQCV_CONVMODE_TIME:
                /* compensate the runtime effects */
                rba_IoExtFscQcv_SpiRdPara_ast[sigIdx_u32].data_u16 += 
                    ((uint16)rba_IoExtFscQcv_GetVarMethodStatus_ast[sigIdx_u32].convMode_en - (uint16)RBA_IOEXTFSCQCV_CONVMODE_TIME);

                /* save the converted result */
                rba_IoExtFscQcv_GetVarMethodStatus_ast[sigIdx_u32].readConvVal_s32 =
                    rba_IoExtFscSrv_TimerVal2NanoSeconds(rba_IoExtFscQcv_SpiRdPara_ast[sigIdx_u32].data_u16,
                            (uint8)rba_IoExtFscQcv_Pb_pcst->constData_cpcast->tprescl_u16);
                break;
            case RBA_IOEXTFSCQCV_CONVMODE_VOLTAGE:
            case RBA_IOEXTFSCQCV_CONVMODE_CURRENT:
                /* not used */
                break;
            default:
                /* store the error in global status */
                rba_IoExtFscQcv_SetCommonError(sigIdx_u32, RBA_IOEXTFSCQCV_POS_CE_CONVERSION);
                break;
        }
    }
    else
    {
        /* store the error in global status */
        commError_b = TRUE;
        rba_IoExtFscQcv_SetCommonError(sigIdx_u32, RBA_IOEXTFSCQCV_POS_CE_SPITX);
    }

    /* special case for calling the user callbacks: in case there are 2 devices,
       the callback must only be called from the last one */
    #if (RBA_IOEXTFSCQCV_DEF_MAXNOFSIG > 1)
    if (rba_IoExtFscQcv_Pb_pcst->nofSignals_cu16 > 1)
    {
        /* prevent the other interrupt from disturbing */
        SchM_Enter_rba_IoExtFscQcv_GetVarCallback_x();

        /* release the method */
        rba_IoExtFscQcv_GetVarMethodStatus_ast[sigIdx_u32].status_en = RBA_IOEXTFSCQCV_SPIMETHOD_FREE;

        /* check if this is the last device - loop iver all devices */
        for (sigIdxTemp_u32 = 0; sigIdxTemp_u32 < (uint32)RBA_IOEXTFSCQCV_DEF_MAXNOFSIG; sigIdxTemp_u32++)
        {
            /* check if this device is still running */
            if (rba_IoExtFscQcv_GetVarMethodStatus_ast[sigIdxTemp_u32].status_en != RBA_IOEXTFSCQCV_SPIMETHOD_FREE)
            {
                /* then set the status to USED and end the loop */
                status_en = RBA_IOEXTFSCQCV_SPIMETHOD_USED;
            }
            else
            {
                /* compare the result with the current one */
                if (rba_IoExtFscQcv_GetVarMethodStatus_ast[sigIdxTemp_u32].readConvVal_s32 !=
                    rba_IoExtFscQcv_GetVarMethodStatus_ast[sigIdx_u32].readConvVal_s32)
                {
                    /* store the comparison result */
                    compReadConvVal_b = FALSE;
                }
            }
        }
        SchM_Exit_rba_IoExtFscQcv_GetVarCallback_x();

        /* check if all communications are done */
        if (status_en == RBA_IOEXTFSCQCV_SPIMETHOD_FREE)
        {
            /* all results are the same */
            if ((compReadConvVal_b == TRUE) &&
                (commError_b != TRUE) )
            {
                /* write the value to the user address */
                * rba_IoExtFscQcv_GetVarMethodStatus_ast[sigIdx_u32].dest_ps32 =
                    rba_IoExtFscQcv_GetVarMethodStatus_ast[sigIdx_u32].readConvVal_s32;
            }
            else
            {
                /* store the error in global status */
                rba_IoExtFscQcv_SetCommonError(sigIdx_u32, RBA_IOEXTFSCQCV_POS_CE_VALDIFF);
            }

            /* check if there is a callback, both devices always have the same callback,
               callback is also called, if result are different */
            if (rba_IoExtFscQcv_GetVarMethodStatus_ast[sigIdx_u32].userCallback_pfct != NULL_PTR)
            {
                /* call the callback function */
                rba_IoExtFscQcv_GetVarMethodStatus_ast[sigIdx_u32].userCallback_pfct();
            }
        }
    }
    else
    #endif
    {
        /* release the method */
        rba_IoExtFscQcv_GetVarMethodStatus_ast[sigIdx_u32].status_en = RBA_IOEXTFSCQCV_SPIMETHOD_FREE;

        if (commError_b != TRUE)
        {
            /* write the value to the user address */
            * rba_IoExtFscQcv_GetVarMethodStatus_ast[sigIdx_u32].dest_ps32 = 
                rba_IoExtFscQcv_GetVarMethodStatus_ast[sigIdx_u32].readConvVal_s32;
        }

        /* if existing call the user callback */
        if (rba_IoExtFscQcv_GetVarMethodStatus_ast[sigIdx_u32].userCallback_pfct != NULL_PTR)
        {
            rba_IoExtFscQcv_GetVarMethodStatus_ast[sigIdx_u32].userCallback_pfct();
        }
    }
}

static void rba_IoExtFscQcv_GetVarCallback_0 (void)
{
    rba_IoExtFscQcv_GetVarCallback_x(0);
}
#if (RBA_IOEXTFSCQCV_DEF_MAXNOFSIG > 1)
static void rba_IoExtFscQcv_GetVarCallback_1 (void)
{
    rba_IoExtFscQcv_GetVarCallback_x(1);
}
#endif

#define  RBA_IOEXTFSCQCV_STOP_SEC_CODE
#include "rba_IoExtFscQcv_MemMap.h"

#endif

