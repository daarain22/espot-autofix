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

/*!
 * \rba_comp rba_IoExtCj135
 *  @{
 */

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
 */

#include "rba_IoExtCj135.h"
#include "rba_IoExtCj135_Prv.h"

/*
 **********************************************************************************************************************
 * local function declaration
 **********************************************************************************************************************
 */

#define  RBA_IOEXTCJ135_START_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H

static FUNC(void, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_EvalDiaCallback( const uint32 stgDiagData_cu32
                                                                      ,const uint8 idxDev_cu8
                                                                     );

static FUNC(Std_ReturnType, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_GetDiagInfo( rba_IoDiagPs_idCdrvSignal_tu16 idSignal_u16
                                                                            ,P2VAR(  uint32
                                                                                   , AUTOMATIC
                                                                                   , RBA_IOEXTCJ135_APPL_DATA) stDiagInfo_pu32
                                                                           );

static FUNC(Std_ReturnType, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_TstImpDiag(rba_IoDiagPs_idCdrvSignal_tu16 idSignal_u16);

#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H

/*
 **********************************************************************************************************************
 * Variable declaration
 **********************************************************************************************************************
 */

#define  RBA_IOEXTCJ135_START_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H

VAR(rba_IoExtCj135_StgDiagData_tst, RBA_IOEXTCJ135_VAR)   rba_IoExtCj135_StgDiagData_ast[RBA_IOEXTCJ135_MAX_NUM_DEV];

#define  RBA_IOEXTCJ135_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H


#define  RBA_IOEXTCJ135_START_SEC_VAR_CLEARED_32
#include RBA_IOEXTCJ135_MEMMAP_H

/* copy of diagnosis information */
VAR(uint32, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_DiagInfo_au32[RBA_IOEXTCJ135_MAX_NUM_DEV];

#define  RBA_IOEXTCJ135_STOP_SEC_VAR_CLEARED_32
#include RBA_IOEXTCJ135_MEMMAP_H

/*
 *********************************************************************************************************************
 * Callback function for the Diagnostic data Dev 0
 *********************************************************************************************************************
 */

#define  RBA_IOEXTCJ135_START_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H

FUNC(void, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_DiagCallback_Dev0(void)
{
    const rba_IoExtCj135_Pb_tst * Pb_pcst = rba_IoExtCj135_Pb_pcst;
    uint32 stgData_u32                    = 0;

    /* check if this call back function is valid for the actual data set */
    /* this is a protection against illegal access */
    if((Pb_pcst->stCallBackCfg_cu8 & ((uint8)((uint8)1 << (uint8)0))) != (uint8)0)
    {
        /* call function to fetch error bits from Power Stage driver for Device 0 */
        Pb_pcst->callBack_cpcas[0].CdrvGetDiagInfo_cfp( Pb_pcst->callBack_cpcas[0].idSignal_u16
                                                       ,&stgData_u32
                                                      );

        rba_IoExtCj135_EvalDiaCallback(stgData_u32,0);
    }
}

#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H


/*
 **********************************************************************************************************************
 * Functions
 **********************************************************************************************************************
 */

#define  RBA_IOEXTCJ135_START_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H

static FUNC(void, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_EvalDiaCallback( const uint32 stgDiagData_cu32
                                                                      ,const uint8 idxDev_cu8
                                                                     )
{
    const rba_IoExtCj135_Pb_tst * Pb_pcst = rba_IoExtCj135_Pb_pcst;  /* pointer to post build variant */
    uint32 tiTstPlsAct_u32    = RBA_IOEXTCJ135_MIN_HIGH;
    uint32 tiTstPlsIdle_u32   = RBA_IOEXTCJ135_MIN_LOW;
    uint32 stTstFlgAbove_cu32 = 0;
    uint32 stTstFlgBelow_cu32 = 0;

    /* check test pulse post build data set is present for this power stage */
    if(Pb_pcst->tiTstPls_cpcast  != NULL_PTR)
    {
        /* use test pulse length for diagnosis threshold */
        tiTstPlsAct_u32    = (uint32)Pb_pcst->tiTstPls_cpcast[idxDev_cu8].tiTstPlsActUs_cu16;
        tiTstPlsIdle_u32   = (uint32)Pb_pcst->tiTstPls_cpcast[idxDev_cu8].tiTstPlsIdleUs_cu16;
        stTstFlgAbove_cu32 = ((uint32)Pb_pcst->tiTstPls_cpcast[idxDev_cu8].stTstFlgAbove_cu8 << RBA_IOEXTCJ135_TEST_FLAGS_POS);
        stTstFlgBelow_cu32 = ((uint32)Pb_pcst->tiTstPls_cpcast[idxDev_cu8].stTstFlgBelow_cu8 << RBA_IOEXTCJ135_TEST_FLAGS_POS);
    }
    /* check signal */
    if(  (rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiHighUs_u32 >= tiTstPlsAct_u32)
       &&(rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiLowUs_u32  >= tiTstPlsIdle_u32)
      )
    {   /* the signal is within borders to be tested well */
        /* do de-bouncing */
        if(rba_IoExtCj135_StgDiagData_ast[idxDev_cu8].stgDiagDataCntDeb_u8 >= RBA_IOEXTCJ135_DEBOUNCING)
        {
            /* set all tested flags */
            rba_IoExtCj135_StgDiagData_ast[idxDev_cu8].stgDiagDataTested_u32 = RBA_IOEXTCJ135_SET_TEST_FLAGS_MSK;
            rba_IoExtCj135_StgDiagData_ast[idxDev_cu8].stgDiagDataCntDeb_u8 = RBA_IOEXTCJ135_DEBOUNCING;
        }
        else /* increase de-bounce counter */
        {
            rba_IoExtCj135_StgDiagData_ast[idxDev_cu8].stgDiagDataCntDeb_u8++;
        }
    }
    else /* signal is outside testable conditions */
    {
        /* it is enough to test this condition here. If tiHighUs_u32 is below tiTstPlsAct_u32,
           then tiLowUs_u32 is much bigger than tiTstPlsIdle_u32 */
        if(rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiHighUs_u32 < tiTstPlsAct_u32)
        {
            /* for short debouncing the old value needs to be checked also */
            if(rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiLastHighUs_u32 < tiTstPlsAct_u32)
            {
                /* set tested flags for active phase below minimum Active time */
                rba_IoExtCj135_StgDiagData_ast[idxDev_cu8].stgDiagDataTested_u32 = stTstFlgBelow_cu32;
            }
            else
            {
                /* clear tested flags */
                rba_IoExtCj135_StgDiagData_ast[idxDev_cu8].stgDiagDataTested_u32 = 0;
            }
        }
        else
        {
            /* for short debouncing the old value needs to be checked also */
            if(rba_IoExtCj135_CfgHtr_ast[idxDev_cu8].tiLastLowUs_u32 < tiTstPlsIdle_u32)
            {
                /* set tested flags for active phase above maximum active time */
                rba_IoExtCj135_StgDiagData_ast[idxDev_cu8].stgDiagDataTested_u32 = stTstFlgAbove_cu32;
            }
            else
            {
                /* clear tested flags */
                rba_IoExtCj135_StgDiagData_ast[idxDev_cu8].stgDiagDataTested_u32 = 0;
            }
        }
        /* reset de-bounce counter */
        rba_IoExtCj135_StgDiagData_ast[idxDev_cu8].stgDiagDataCntDeb_u8 = 0;
    }

    /* Enter global Interrupt suspension (Spin-lock) */
    SchM_Enter_rba_IoExtCj135_GlobalVariables();

    /* check DIAG info clear request */
    if(rba_IoExtCj135_StgDiagData_ast[idxDev_cu8].stgDiagDataClear_b == TRUE)
    {
        /* clear DIAG info in case of request */
        rba_IoExtCj135_StgDiagData_ast[idxDev_cu8].stgDiagDataStored_u32 = 0;
        /* reset request */
        rba_IoExtCj135_StgDiagData_ast[idxDev_cu8].stgDiagDataClear_b = FALSE;
    }

    /* calculate actual error information (error bits are accumulated) */
    rba_IoExtCj135_StgDiagData_ast[idxDev_cu8].stgDiagDataStored_u32 |= stgDiagData_cu32;

    /* calculate tested flags based on received error bits */
    rba_IoExtCj135_StgDiagData_ast[idxDev_cu8].stgDiagDataTested_u32 |= (( rba_IoExtCj135_StgDiagData_ast[idxDev_cu8].stgDiagDataStored_u32
                                                                         & RBA_IOEXTCJ135_SET_ALL_NULL_MSK) << (uint32)8);

    /* copy result to output */
    rba_IoExtCj135_StgDiagData_ast[idxDev_cu8].stgDiagDataLocal_u32 = (  rba_IoExtCj135_StgDiagData_ast[idxDev_cu8].stgDiagDataTested_u32
                                                                       | rba_IoExtCj135_StgDiagData_ast[idxDev_cu8].stgDiagDataStored_u32
                                                                       | RBA_IOEXTCJ135_DIAG_NEWDATA
                                                                      );

    /* The power stage diagnosis is executed asynchronously to the rba_IoExtCj135 driver
       Therefore the diagnosis information needs to by synchronized to test pulse
       First check if a test pulse was requested */
    if(  (rba_IoExtCj135_TstPlsReq_aen[idxDev_cu8] > RBA_IOEXTCJ135_TSTPLS_DONE_E)
       &&(rba_IoExtCj135_TstPlsReq_aen[idxDev_cu8] < RBA_IOEXTCJ135_TSTPLS_SET_E)
      )
    {
        /* check for the second call from diagnosis function after finishing the test pulse
           this is necessary since at the fist call the timing of diagnosis information is not known */
        if(rba_IoExtCj135_TstPlsReq_aen[idxDev_cu8] == RBA_IOEXTCJ135_TSTPLS_DIAG_E)
        {
            /* set test pulse (evaluation) done */
            rba_IoExtCj135_TstPlsReq_aen[idxDev_cu8] = RBA_IOEXTCJ135_TSTPLS_DONE_E;
        }
        /* check if a test pulse was executed (RBA_IOEXTCJ135_TSTPLS_EXEC_E) */
        else
        {
            if(rba_IoExtCj135_TstPlsReq_aen[idxDev_cu8] == RBA_IOEXTCJ135_TSTPLS_EXEC_E)
            {
                /* set first time DIAG information after test pulse has been executed available */
                rba_IoExtCj135_TstPlsReq_aen[idxDev_cu8] = RBA_IOEXTCJ135_TSTPLS_DIAG_E;
            }
        }
    }

    /* clear DIAG data read information */
    rba_IoExtCj135_StgDiagData_ast[idxDev_cu8].stgDiagDataRead_b = FALSE;

    /* Release global Interrupt suspension (Spin-lock) */
    SchM_Exit_rba_IoExtCj135_GlobalVariables();
}

#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H


#define  RBA_IOEXTCJ135_START_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H

static FUNC(Std_ReturnType, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_GetDiagInfo( rba_IoDiagPs_idCdrvSignal_tu16 idSignal_u16
                                                                            ,P2VAR(  uint32
                                                                                   , AUTOMATIC
                                                                                   , RBA_IOEXTCJ135_APPL_DATA) stDiagInfo_pu32
                                                                           )
{
    const rba_IoExtCj135_Pb_tst * Pb_pcst = rba_IoExtCj135_Pb_pcst;  /* pointer to post build variant */
    Std_ReturnType xRetVal_u8             = E_OK;

    /* check pointer to result value */
    if( NULL_PTR == stDiagInfo_pu32 )
    {
        /* set return value to E_NOT_OK invalid pointer value */
        xRetVal_u8 = E_NOT_OK;
        /* set DET error */
        RBA_IOEXTCJ135_DET_REPORTERROR( RBA_IOEXTCJ135_APP_ID_CALLBACK_GETDIAGINFO
                                       ,RBA_IOEXTCJ135_E_PARAM_NULL
                                       ,idSignal_u16
                                      )
    }
    else
    {
        if(idSignal_u16 < ((uint16)Pb_pcst->numDev_cu8))
        {
            /* Enter global Interrupt suspension (Spin-lock) */
            SchM_Enter_rba_IoExtCj135_GlobalVariables();

            /* check if DIAG New Data Flag needs to be cleared */
            if(rba_IoExtCj135_StgDiagData_ast[idSignal_u16].stgDiagDataRead_b == FALSE)
            {
                rba_IoExtCj135_DiagInfo_au32[idSignal_u16] = rba_IoExtCj135_StgDiagData_ast[idSignal_u16].stgDiagDataLocal_u32;
                /* set DIAG data read information */
                rba_IoExtCj135_StgDiagData_ast[idSignal_u16].stgDiagDataRead_b = TRUE;
            }
            else
            {
                /* show no new data */
                rba_IoExtCj135_ClrBit_u32(rba_IoExtCj135_DiagInfo_au32[idSignal_u16],RBA_IOEXTCJ135_DIAG_NEWDATA);
            }

            if(rba_IoExtCj135_TstPlsReq_aen[idSignal_u16] <= RBA_IOEXTCJ135_TSTPLS_DONE_E) /* check if test pulse was done */
            {
                /* set request for Reset DIAG Info (data read) */
                rba_IoExtCj135_StgDiagData_ast[idSignal_u16].stgDiagDataClear_b = TRUE;
            }

            /* Release global Interrupt suspension (Spin-lock) */
            SchM_Exit_rba_IoExtCj135_GlobalVariables();

#ifdef RBA_IOEXTCJ135_DISCRETE_DIAG
            /* check if the result from last discrete diagnosis measurement has been processed */
            if(rba_IoExtCj135_stDiaBuf_ast[idSignal_u16].stDiagIrq_en <= RBA_IOEXTCJ135_DIA_IRQ_PROC_E)
            {
                /* reset diagnosis request state */
                rba_IoExtCj135_stDiaBuf_ast[idSignal_u16].stDiagIrq_en = RBA_IOEXTCJ135_DIA_IRQ_RDY_E;
            }
#endif
            /* check if a Test pulse request is active */
            if(rba_IoExtCj135_TstPlsReq_aen[idSignal_u16] == RBA_IOEXTCJ135_TSTPLS_REQ_E)
            {
                /* show Test pulse request pending */
                (*stDiagInfo_pu32) = (  rba_IoExtCj135_DiagInfo_au32[idSignal_u16]
                                      | RBA_IOEXTCJ135_TEST_PULSE_REQUEST
                                     );
            }
            /* check if a test pulse is active */
            else if(rba_IoExtCj135_TstPlsReq_aen[idSignal_u16] > RBA_IOEXTCJ135_TSTPLS_DONE_E)
            {
                /* show Test pulse running */
                (*stDiagInfo_pu32) = (  rba_IoExtCj135_DiagInfo_au32[idSignal_u16]
                                      | RBA_IOEXTCJ135_TEST_PULSE_REQUEST
                                      | RBA_IOEXTCJ135_TEST_PULSE_RUNNING
                                     );
            }
            /* check if a test pulse has been finished */
            else if(rba_IoExtCj135_TstPlsReq_aen[idSignal_u16] == RBA_IOEXTCJ135_TSTPLS_DONE_E) /* check if test pulse was done */
            {
                /* show test pulse finished and set all tested flags */
                (*stDiagInfo_pu32) = (  rba_IoExtCj135_DiagInfo_au32[idSignal_u16]
                                      | RBA_IOEXTCJ135_TEST_PULSE_FINISHED
                                      | RBA_IOEXTCJ135_SET_TEST_FLAGS_MSK
                                     );
                /* set test pulse inactive */
                rba_IoExtCj135_TstPlsReq_aen[idSignal_u16] = RBA_IOEXTCJ135_TSTPLS_NONE_E;
            }
            else
            {
                /* return DIAG info to diagnosis function */
                (*stDiagInfo_pu32) = rba_IoExtCj135_DiagInfo_au32[idSignal_u16];
            }
        }
        else
        {
            /* set return value to E_NOT_OK, unknown signal has been selected */
            xRetVal_u8 = E_NOT_OK;
            /* set DET error and limit signal index */
            RBA_IOEXTCJ135_DET_REPORTERROR(  RBA_IOEXTCJ135_APP_ID_CALLBACK_GETDIAGINFO
                                            ,RBA_IOEXTCJ135_E_PARAM_SIGNAL
                                            ,idSignal_u16
                                          )
        }
    }
    return (xRetVal_u8);
}
#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H


#define  RBA_IOEXTCJ135_START_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H

static FUNC(Std_ReturnType, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_TstImpDiag(rba_IoDiagPs_idCdrvSignal_tu16 idSignal_u16)
{
    const rba_IoExtCj135_Pb_tst * Pb_pcst = rba_IoExtCj135_Pb_pcst;  /* pointer to post build variant */
    Std_ReturnType xRetVal_u8             = E_OK;

    if(idSignal_u16 < ((uint16)Pb_pcst->numDev_cu8))
    {
        /* call test pulse request function */
        rba_IoExtCj135_Htr_TstPulse((uint8)idSignal_u16);
    }
    else
    {
        /* set return value to E_NOT_OK, unknown signal has been selected */
        xRetVal_u8 = E_NOT_OK;
        /* set DET error and limit signal index */
        RBA_IOEXTCJ135_DET_REPORTERROR(  RBA_IOEXTCJ135_APP_ID_CALLBACK_TSTIMPDIAG
                                        ,RBA_IOEXTCJ135_E_PARAM_SIGNAL
                                        ,idSignal_u16
                                      )
    }

    return (xRetVal_u8);
}
#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H


#define  RBA_IOEXTCJ135_START_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H

CONST(rba_IoDiagPs_DeviceInterfaceCdrv_tst, RBA_IOEXTCJ135_CONST) rba_IoExtCj135_Cdrv_st =
{
    &rba_IoExtCj135_GetDiagInfo,
    &rba_IoExtCj135_TstImpDiag
};

#define  RBA_IOEXTCJ135_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H

/*! @} */
