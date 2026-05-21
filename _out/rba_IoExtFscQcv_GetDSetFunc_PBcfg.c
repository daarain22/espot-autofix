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
    rba_IoExtFscQcv_methodStatus_ten            status_en;
    rba_IoExtFscSrv_MethodId_ten                spiMethod_en;
    void *                                      dest_pst;
    void                                        (* userCallback_pfct)(void);
}rba_IoExtFscQcv_GetDSetMethodStatus_tst;

/*
 ***************************************************************************************************
 * static variables
 ***************************************************************************************************
 */
#define  RBA_IOEXTFSCQCV_START_SEC_VAR_INIT_UNSPECIFIED
#include "rba_IoExtFscQcv_MemMap.h"
static rba_IoExtFscQcv_GetDSetMethodStatus_tst  rba_IoExtFscQcv_GetDSetNMethodStatus_ast[1] = RBA_IOEXTFSCQCV_INIT_GETDSETNMETHOD;
static rba_IoExtFscQcv_GetDSetMethodStatus_tst rba_IoExtFscQcv_GetDSetRMethodStatus_ast[1] = RBA_IOEXTFSCQCV_INIT_GETDSETRMETHOD;
#define  RBA_IOEXTFSCQCV_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "rba_IoExtFscQcv_MemMap.h"

/*
 ***************************************************************************************************
 * local prototypes
 ***************************************************************************************************
 */
#define  RBA_IOEXTFSCQCV_START_SEC_CODE
#include "rba_IoExtFscQcv_MemMap.h"
static void rba_IoExtFscQcv_GetDSetNCallback_0 (void);
static void rba_IoExtFscQcv_GetDSetRBCallback_0 (void);
#define  RBA_IOEXTFSCQCV_STOP_SEC_CODE
#include "rba_IoExtFscQcv_MemMap.h"

#define  RBA_IOEXTFSCQCV_START_SEC_CODE
#include "rba_IoExtFscQcv_MemMap.h"
/*
 ***************************************************************************************************
 * rba_IoExtFscQcv_GetDSetFuncInit
 *
 * This function is enabling the getdset communication.
 *
 * \return          Std_ReturnType      indication if action done
 * \retval          (E_OK) : action done
 * \retval          (E_NOT_OK): action NOT done
 *
 ***************************************************************************************************
 */
Std_ReturnType rba_IoExtFscQcv_GetDSetFuncInit(void)
{
    /* release the blocked methods */
    rba_IoExtFscQcv_GetDSetNMethodStatus_ast[0].status_en = RBA_IOEXTFSCQCV_SPIMETHOD_FREE;
    rba_IoExtFscQcv_GetDSetRMethodStatus_ast[0].status_en = RBA_IOEXTFSCQCV_SPIMETHOD_FREE;

    return E_OK;
}


/*
 ***************************************************************************************************
 * rba_IoExtFscQcv_GetDSetNVarFunc
 * rba_IoExtFscQcv_GetDSetRBVarFunc
 * rba_IoExtFscQcv_GetDSetRCVarFunc
 *
 * This function is preparing the transmission data to hand it over to the SRV service.
 *
 * \param           sigIdx_u16      number of the qcv signal
 * \param           spiMethod_en     name of the SPI method
 * \param           adress_u16      address inside the eMGS to read from
 * \param           dest_pst         pointer to the user variable the result shall be written to
 * \param           userCallback_pfct user callback pointer (if configured, else NULL_PTR)
 * \return          Std_ReturnType  indication if action done
 * \retval                          (E_OK) : action done
 * \retval                          (E_NOT_OK): action NOT done
 *
 ***************************************************************************************************
 */
Std_ReturnType rba_IoExtFscQcv_GetDSetNFunc (   uint16                              sigIdx_u16,
                                                rba_IoExtFscSrv_MethodId_ten        spiMethod_en,
                                                uint16                              adress_u16,
                                                rba_IoExtFscQcv_DSetNormalPhys_tst  * dest_pst,
                                                void                                (* userCallback_pfct)(void)
                                            )
{
    boolean spiMethodfree_b     = FALSE;
    Std_ReturnType returnVal_u8 = E_NOT_OK;

    /* check if the method is free and block it, must be under interrupt suspension */
    SchM_Enter_rba_IoExtFscQcv_GetDSetNFunc();
    if (rba_IoExtFscQcv_GetDSetNMethodStatus_ast[sigIdx_u16].status_en == RBA_IOEXTFSCQCV_SPIMETHOD_FREE)
    {
        /* it is free, thus block it and locally store that this instance is allowed
        *  to use the method */
        rba_IoExtFscQcv_GetDSetNMethodStatus_ast[sigIdx_u16].status_en = RBA_IOEXTFSCQCV_SPIMETHOD_USED;
        spiMethodfree_b = TRUE;
    }
    SchM_Exit_rba_IoExtFscQcv_GetDSetNFunc();

    /* now the method is reserved for this instance, processing can start */
    if (spiMethodfree_b == TRUE)
    {
        /* store the method parameters */
        rba_IoExtFscQcv_GetDSetNMethodStatus_ast[sigIdx_u16].spiMethod_en      = spiMethod_en;
        rba_IoExtFscQcv_GetDSetNMethodStatus_ast[sigIdx_u16].dest_pst          = (void *)dest_pst;
        rba_IoExtFscQcv_GetDSetNMethodStatus_ast[sigIdx_u16].userCallback_pfct = userCallback_pfct;

        /* clear the SPI buffer */
        rba_IoExtFscQcv_SpiRdDSetN_ast[sigIdx_u16].hcurh_hcurl_u16 = 0;
        rba_IoExtFscQcv_SpiRdDSetN_ast[sigIdx_u16].pcurh_pcurl_u16 = 0;

        /* call the SRV function */
        returnVal_u8 = rba_IoExtFscSrv_ActvMethod(spiMethod_en, adress_u16, &rba_IoExtFscQcv_GetDSetNCallback_0);

        if (returnVal_u8 == E_NOT_OK)
        {
            /* store error and release method */
            rba_IoExtFscQcv_SetCommonError(sigIdx_u16, RBA_IOEXTFSCQCV_POS_CE_SPIREQ);
            rba_IoExtFscQcv_GetDSetNMethodStatus_ast[sigIdx_u16].status_en = RBA_IOEXTFSCQCV_SPIMETHOD_FREE;
        }
    }
    return returnVal_u8;
}

/* ********************************************************************************************** */

Std_ReturnType rba_IoExtFscQcv_GetDSetRBFunc (   uint16                              sigIdx_u16,
                                                rba_IoExtFscSrv_MethodId_ten        spiMethod_en,
                                                uint16                              adress_u16,
                                                rba_IoExtFscQcv_DSetRecapBimpPhys_tst  * dest_pst,
                                                void                                (* userCallback_pfct)(void)
                                            )
{
    boolean spiMethodfree_b     = FALSE;
    Std_ReturnType returnVal_u8 = E_NOT_OK;

    /* check if the method is free and block it, must be under interrupt suspension */
    SchM_Enter_rba_IoExtFscQcv_GetDSetRBFunc();
    if (rba_IoExtFscQcv_GetDSetRMethodStatus_ast[sigIdx_u16].status_en == RBA_IOEXTFSCQCV_SPIMETHOD_FREE)
    {
        /* it is free, thus block it and locally store that this instance is allowed
        *  to use the method */
        rba_IoExtFscQcv_GetDSetRMethodStatus_ast[sigIdx_u16].status_en = RBA_IOEXTFSCQCV_SPIMETHOD_USED;
        spiMethodfree_b = TRUE;
    }
    SchM_Exit_rba_IoExtFscQcv_GetDSetRBFunc();

    /* now the method is reserved for this instance, processing can start */
    if (spiMethodfree_b == TRUE)
    {
        /* store the method parameters */
        rba_IoExtFscQcv_GetDSetRMethodStatus_ast[sigIdx_u16].spiMethod_en      = spiMethod_en;
        rba_IoExtFscQcv_GetDSetRMethodStatus_ast[sigIdx_u16].dest_pst          = (void *)dest_pst;
        rba_IoExtFscQcv_GetDSetRMethodStatus_ast[sigIdx_u16].userCallback_pfct = userCallback_pfct;

        /* clear the SPI buffer */
        rba_IoExtFscQcv_SpiRdDSetR_aun[sigIdx_u16].bimp.pslngth_u16 = 0;
        rba_IoExtFscQcv_SpiRdDSetR_aun[sigIdx_u16].bimp.pwm1ht_u16 = 0;
        rba_IoExtFscQcv_SpiRdDSetR_aun[sigIdx_u16].bimp.pwm2ht_u16 = 0;
        rba_IoExtFscQcv_SpiRdDSetR_aun[sigIdx_u16].bimp.pwm3ht_u16 = 0;

        /* call the SRV function */
        returnVal_u8 = rba_IoExtFscSrv_ActvMethod(spiMethod_en, adress_u16, &rba_IoExtFscQcv_GetDSetRBCallback_0);

        if (returnVal_u8 == E_NOT_OK)
        {
            /* store error and release method */
            rba_IoExtFscQcv_SetCommonError(sigIdx_u16, RBA_IOEXTFSCQCV_POS_CE_SPIREQ);
            rba_IoExtFscQcv_GetDSetRMethodStatus_ast[sigIdx_u16].status_en = RBA_IOEXTFSCQCV_SPIMETHOD_FREE;
        }
    }
    return returnVal_u8;
}

/* ********************************************************************************************** */




/*
 ***************************************************************************************************
 * rba_IoExtFscQcv_GetDSetNVarCallback
 * rba_IoExtFscQcv_GetDSetRBVarCallback
 * rba_IoExtFscQcv_GetDSetRCVarCallback
 *
 * This function is called from the SRV when the SPI communication is finished.
 * It will process possible errors and write the converted vaule to the user adress.
 *
 * \param           void
 * \return          void
 *
 ***************************************************************************************************
 */
static void rba_IoExtFscQcv_GetDSetNCallback_0 (void)
{
    uint32 xError_u32;

    /* check the communication errors and store the error in global status */
    if ((E_OK == rba_IoExtFscSrv_GetMethodError(rba_IoExtFscQcv_GetDSetNMethodStatus_ast[0].spiMethod_en, &xError_u32)) &&
        (xError_u32 == 0uL))
    {
        /* convert the values and write back to user */
        if (E_OK != rba_IoExtFscQcv_Pb_pcst->convertCopy_pfct (RBA_IOEXTFSCQCV_CONVMODE_DSETNORMALHEX_DSETNORMALPHYS,
                                                               &rba_IoExtFscQcv_SpiRdDSetN_ast[0],
                                                               rba_IoExtFscQcv_GetDSetNMethodStatus_ast[0].dest_pst))
        {
            rba_IoExtFscQcv_SetCommonError(0, RBA_IOEXTFSCQCV_POS_CE_CONVERSION);
        }
    }
    else
    {
        /* store the error in global status */
        rba_IoExtFscQcv_SetCommonError(0, RBA_IOEXTFSCQCV_POS_CE_SPITX);
    }

    /* finally release the method */
    rba_IoExtFscQcv_GetDSetNMethodStatus_ast[0].status_en = RBA_IOEXTFSCQCV_SPIMETHOD_FREE;

    /* if existing call the user callback */
    if (rba_IoExtFscQcv_GetDSetNMethodStatus_ast[0].userCallback_pfct != NULL_PTR)
    {
        rba_IoExtFscQcv_GetDSetNMethodStatus_ast[0].userCallback_pfct();
    }
}

/* ********************************************************************************************** */

static void rba_IoExtFscQcv_GetDSetRBCallback_0 (void)
{
    uint32 xError_u32;

    /* check the communication errors and store the error in global status */
    if ((E_OK == rba_IoExtFscSrv_GetMethodError(rba_IoExtFscQcv_GetDSetRMethodStatus_ast[0].spiMethod_en, &xError_u32)) &&
        (xError_u32 == 0uL))
    {
        /* convert the values and write back to user */
        if (E_OK != rba_IoExtFscQcv_Pb_pcst->convertCopy_pfct (RBA_IOEXTFSCQCV_CONVMODE_DSETRECAPHEX_DSETRECAPBIMPPHYS,
                                                               &rba_IoExtFscQcv_SpiRdDSetR_aun[0],
                                                               rba_IoExtFscQcv_GetDSetRMethodStatus_ast[0].dest_pst))
        {
            rba_IoExtFscQcv_SetCommonError(0, RBA_IOEXTFSCQCV_POS_CE_CONVERSION);
        }
    }
    else
    {
        /* store the error in global status */
        rba_IoExtFscQcv_SetCommonError(0, RBA_IOEXTFSCQCV_POS_CE_SPITX);
    }

    /* finally release the method */
    rba_IoExtFscQcv_GetDSetRMethodStatus_ast[0].status_en = RBA_IOEXTFSCQCV_SPIMETHOD_FREE;

    /* if existing call the user callback */
    if (rba_IoExtFscQcv_GetDSetRMethodStatus_ast[0].userCallback_pfct != NULL_PTR)
    {
        rba_IoExtFscQcv_GetDSetRMethodStatus_ast[0].userCallback_pfct();
    }
}

/* ********************************************************************************************** */




#define  RBA_IOEXTFSCQCV_STOP_SEC_CODE
#include "rba_IoExtFscQcv_MemMap.h"

#endif

