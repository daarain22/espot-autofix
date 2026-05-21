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
    void                                (* userCallback_pfct)(void);
}rba_IoExtFscQcv_SetDSetMethodStatus_tst;

/*
 ***************************************************************************************************
 * static variables
 ***************************************************************************************************
 */
#define  RBA_IOEXTFSCQCV_START_SEC_VAR_INIT_UNSPECIFIED
#include "rba_IoExtFscQcv_MemMap.h"
static rba_IoExtFscQcv_SetDSetMethodStatus_tst rba_IoExtFscQcv_SetDSetNMethodStatus_ast[1] = RBA_IOEXTFSCQCV_INIT_SETDSETNMETHOD;
static rba_IoExtFscQcv_SetDSetMethodStatus_tst rba_IoExtFscQcv_SetDSetRMethodStatus_ast[1] = RBA_IOEXTFSCQCV_INIT_SETDSETRMETHOD;
#define  RBA_IOEXTFSCQCV_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "rba_IoExtFscQcv_MemMap.h"

/*
 ***************************************************************************************************
 * local prototypes
 ***************************************************************************************************
 */
#define  RBA_IOEXTFSCQCV_START_SEC_CODE
#include "rba_IoExtFscQcv_MemMap.h"
static void rba_IoExtFscQcv_SetDSetNCallback_0 (void);
static void rba_IoExtFscQcv_SetDSetRBCallback_0 (void);
#define  RBA_IOEXTFSCQCV_STOP_SEC_CODE
#include "rba_IoExtFscQcv_MemMap.h"

#define  RBA_IOEXTFSCQCV_START_SEC_CODE
#include "rba_IoExtFscQcv_MemMap.h"
/*
 ***************************************************************************************************
 * rba_IoExtFscQcv_SetDSetFuncInit
 *
 * This function is enabling the setdset communication.
 *
 * \return          Std_ReturnType      indication if action done
 * \retval          (E_OK) : action done
 * \retval          (E_NOT_OK): action NOT done
 *
 ***************************************************************************************************
 */
Std_ReturnType rba_IoExtFscQcv_SetDSetFuncInit(void)
{
    /* release the blocked methods */
    rba_IoExtFscQcv_SetDSetNMethodStatus_ast[0].status_en = RBA_IOEXTFSCQCV_SPIMETHOD_FREE;
    rba_IoExtFscQcv_SetDSetRMethodStatus_ast[0].status_en = RBA_IOEXTFSCQCV_SPIMETHOD_FREE;

    return E_OK;
}


/*
 ***************************************************************************************************
 * rba_IoExtFscQcv_SetDSetNVarFunc
 * rba_IoExtFscQcv_SetDSetRBVarFunc
 * rba_IoExtFscQcv_SetDSetRCVarFunc
 *
 * This function is preparing the transmission data to hand it over to the SRV service.
 *
 * \param           sigIdx_u16          number of the qcv signal
 * \param           spiMethod_en        name of the SPI method
 * \param           adress_u16          address inside the eMGS to read from
 * \param           source_pst          pointer to the user variable the result shall be written to
 * \param           userCallback_pfct   user callback pointer (if configured, else NULL_PTR)
 * \return          Std_ReturnType      indication if action done
 * \retval                              (E_OK) : action done
 * \retval                              (E_NOT_OK): action NOT done
 *
 ***************************************************************************************************
 */
Std_ReturnType rba_IoExtFscQcv_SetDSetNFunc (   uint16                                      sigIdx_u16,
                                                rba_IoExtFscSrv_MethodId_ten                spiMethod_en,
                                                uint16                                      adress_u16,
                                                const rba_IoExtFscQcv_DSetNormalPhys_tst *  source_pst,
                                                void                                        (* userCallback_pfct)(void)
                                            )
{
    boolean spiMethodfree_b     = FALSE;
    Std_ReturnType returnVal_u8 = E_NOT_OK;

    /* check if the method is free and block it, must be under interrupt suspension */
    SchM_Enter_rba_IoExtFscQcv_SetDSetNFunc();
    if (rba_IoExtFscQcv_SetDSetNMethodStatus_ast[sigIdx_u16].status_en == RBA_IOEXTFSCQCV_SPIMETHOD_FREE)
    {
        /* it is free, thus block it and locally store that this instance is allowed
        *  to use the method */
        rba_IoExtFscQcv_SetDSetNMethodStatus_ast[sigIdx_u16].status_en = RBA_IOEXTFSCQCV_SPIMETHOD_USED;
        spiMethodfree_b = TRUE;
    }
    SchM_Exit_rba_IoExtFscQcv_SetDSetNFunc();

    /* now the method is reserved for this instance, processing can start */
    if (spiMethodfree_b == TRUE)
    {
        /* store the method parameters */
        rba_IoExtFscQcv_SetDSetNMethodStatus_ast[sigIdx_u16].spiMethod_en     = spiMethod_en;
        rba_IoExtFscQcv_SetDSetNMethodStatus_ast[sigIdx_u16].userCallback_pfct = userCallback_pfct;

        /* conversion and initiation of the SPI buffer */
        if (E_OK == rba_IoExtFscQcv_Pb_pcst->convertCopy_pfct (RBA_IOEXTFSCQCV_CONVMODE_DSETNORMALPHYS_DSETNORMALHEX,
                                                               source_pst,
                                                               &rba_IoExtFscQcv_SpiWrDSetN_ast[sigIdx_u16]))
        {
            /* call the SRV function */
            returnVal_u8 = rba_IoExtFscSrv_ActvMethod(spiMethod_en, adress_u16, &rba_IoExtFscQcv_SetDSetNCallback_0);
        }
        else
        {
            /* store the error in global status */
            rba_IoExtFscQcv_SetCommonError(sigIdx_u16, RBA_IOEXTFSCQCV_POS_CE_CONVERSION);
        }
    }

    if (returnVal_u8 == E_NOT_OK)
    {
        /* store error and release method */
        rba_IoExtFscQcv_SetCommonError(sigIdx_u16, RBA_IOEXTFSCQCV_POS_CE_SPIREQ);
        rba_IoExtFscQcv_SetDSetNMethodStatus_ast[sigIdx_u16].status_en = RBA_IOEXTFSCQCV_SPIMETHOD_FREE;
    }

    return returnVal_u8;
}

/* ********************************************************************************************** */

Std_ReturnType rba_IoExtFscQcv_SetDSetRBFunc (   uint16                                      sigIdx_u16,
                                                rba_IoExtFscSrv_MethodId_ten                spiMethod_en,
                                                uint16                                      adress_u16,
                                                const rba_IoExtFscQcv_DSetRecapBimpPhys_tst *  source_pst,
                                                void                                        (* userCallback_pfct)(void)
                                            )
{
    boolean spiMethodfree_b     = FALSE;
    Std_ReturnType returnVal_u8 = E_NOT_OK;

    /* check if the method is free and block it, must be under interrupt suspension */
    SchM_Enter_rba_IoExtFscQcv_SetDSetRBFunc();
    if (rba_IoExtFscQcv_SetDSetRMethodStatus_ast[sigIdx_u16].status_en == RBA_IOEXTFSCQCV_SPIMETHOD_FREE)
    {
        /* it is free, thus block it and locally store that this instance is allowed
        *  to use the method */
        rba_IoExtFscQcv_SetDSetRMethodStatus_ast[sigIdx_u16].status_en = RBA_IOEXTFSCQCV_SPIMETHOD_USED;
        spiMethodfree_b = TRUE;
    }
    SchM_Exit_rba_IoExtFscQcv_SetDSetRBFunc();

    /* now the method is reserved for this instance, processing can start */
    if (spiMethodfree_b == TRUE)
    {
        /* store the method parameters */
        rba_IoExtFscQcv_SetDSetRMethodStatus_ast[sigIdx_u16].spiMethod_en     = spiMethod_en;
        rba_IoExtFscQcv_SetDSetRMethodStatus_ast[sigIdx_u16].userCallback_pfct = userCallback_pfct;

        /* conversion and initiation of the SPI buffer */
        if (E_OK == rba_IoExtFscQcv_Pb_pcst->convertCopy_pfct (RBA_IOEXTFSCQCV_CONVMODE_DSETRECAPBIMPPHYS_DSETRECAPHEX,
                                                               source_pst,
                                                               &rba_IoExtFscQcv_SpiWrDSetR_aun[sigIdx_u16]))
        {
            /* call the SRV function */
            returnVal_u8 = rba_IoExtFscSrv_ActvMethod(spiMethod_en, adress_u16, &rba_IoExtFscQcv_SetDSetRBCallback_0);
        }
        else
        {
            /* store the error in global status */
            rba_IoExtFscQcv_SetCommonError(sigIdx_u16, RBA_IOEXTFSCQCV_POS_CE_CONVERSION);
        }
    }

    if (returnVal_u8 == E_NOT_OK)
    {
        /* store error and release method */
        rba_IoExtFscQcv_SetCommonError(sigIdx_u16, RBA_IOEXTFSCQCV_POS_CE_SPIREQ);
        rba_IoExtFscQcv_SetDSetRMethodStatus_ast[sigIdx_u16].status_en = RBA_IOEXTFSCQCV_SPIMETHOD_FREE;
    }

    return returnVal_u8;
}

/* ********************************************************************************************** */




/*
 ***************************************************************************************************
 * rba_IoExtFscQcv_SetDSetNVarCallback
 * rba_IoExtFscQcv_SetDSetRBVarCallback
 * rba_IoExtFscQcv_SetDSetRCVarCallback
 *
 * This function is called from the SRV when the SPI communication is finished.
 * It will process possible errors and write the converted vaule to the user adress.
 *
 * \param           void
 * \return          void
 *
 ***************************************************************************************************
 */
static void rba_IoExtFscQcv_SetDSetNCallback_0 (void)
{
    uint32 xError_u32;

    /* check the communication errors and store the error in global status */
    if ((E_OK != rba_IoExtFscSrv_GetMethodError(rba_IoExtFscQcv_SetDSetNMethodStatus_ast[0].spiMethod_en, &xError_u32)) ||
        (xError_u32 != 0uL))
    {
        /* store the error in global status */
        rba_IoExtFscQcv_SetCommonError(0, RBA_IOEXTFSCQCV_POS_CE_SPITX);
    }

    /* finally release the method */
    rba_IoExtFscQcv_SetDSetNMethodStatus_ast[0].status_en = RBA_IOEXTFSCQCV_SPIMETHOD_FREE;

    /* if existing call the user callback */
    if (rba_IoExtFscQcv_SetDSetNMethodStatus_ast[0].userCallback_pfct != NULL_PTR)
    {
        rba_IoExtFscQcv_SetDSetNMethodStatus_ast[0].userCallback_pfct();
    }
}

/* ********************************************************************************************** */

static void rba_IoExtFscQcv_SetDSetRBCallback_0 (void)
{
    uint32 xError_u32;

    /* check the communication errors and store the error in global status */
    if ((E_OK != rba_IoExtFscSrv_GetMethodError(rba_IoExtFscQcv_SetDSetRMethodStatus_ast[0].spiMethod_en, &xError_u32)) ||
        (xError_u32 != 0uL))
    {
        /* store the error in global status */
        rba_IoExtFscQcv_SetCommonError(0, RBA_IOEXTFSCQCV_POS_CE_SPITX);
    }

    /* finally release the method */
    rba_IoExtFscQcv_SetDSetRMethodStatus_ast[0].status_en = RBA_IOEXTFSCQCV_SPIMETHOD_FREE;

    /* if existing call the user callback */
    if (rba_IoExtFscQcv_SetDSetRMethodStatus_ast[0].userCallback_pfct != NULL_PTR)
    {
        rba_IoExtFscQcv_SetDSetRMethodStatus_ast[0].userCallback_pfct();
    }
}

/* ********************************************************************************************** */




#define  RBA_IOEXTFSCQCV_STOP_SEC_CODE
#include "rba_IoExtFscQcv_MemMap.h"

#endif

