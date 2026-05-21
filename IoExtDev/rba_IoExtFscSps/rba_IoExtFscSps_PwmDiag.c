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

/*
 ***********************************************************************************************************************
 * Includes
 ***********************************************************************************************************************
 */
#include "rba_IoExtFscSps_Prv.h"

#ifdef RBA_IOEXTFSCSPS_GENERAL_PWM_STD_ON
#ifdef RBA_IOEXTFSCSPS_GENERAL_DIA_STD_ON

#if ( (defined RBA_IOEXTFSCSPS_ACTIVE) && ( RBA_IOEXTFSCSPS_NUMIDX_PWM > 0 ) )
/*
 ***********************************************************************************************************************
 * Function prototypes
 ***********************************************************************************************************************
 */
#define  RBA_IOEXTFSCSPS_START_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"
static Std_ReturnType rba_IoExtFscSps_PwmGetDiagInfo (rba_IoSigPwm_idSignal_tu16    idSignal_u16,
                                                      uint32                      * stDiagInfo_pu32);
static Std_ReturnType rba_IoExtFscSps_PwmTstImp      (rba_IoSigPwm_idSignal_tu16    idSignal_u16);
static Std_ReturnType rba_IoExtFscSps_PwmCfgDiagCrnt (rba_IoSigPwm_idSignal_tu16    idSignal_u16,
                                                      uint8                         stDiagCrnt_u8 );
#define  RBA_IOEXTFSCSPS_STOP_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"

/*
 ***********************************************************************************************************************
 * Constants
 ***********************************************************************************************************************
 */

#define  RBA_IOEXTFSCSPS_START_SEC_CONST_UNSPECIFIED
#include "rba_IoExtFscSps_MemMap.h"
const rba_IoDiagPs_DeviceInterfacePwm_tst rba_IoExtFscSps_PwmDiagInterface_cst =
{
    &rba_IoExtFscSps_PwmGetDiagInfo,
    &rba_IoExtFscSps_PwmTstImp,
    &rba_IoExtFscSps_PwmCfgDiagCrnt
};

#define  RBA_IOEXTFSCSPS_STOP_SEC_CONST_UNSPECIFIED
#include "rba_IoExtFscSps_MemMap.h"

/*
 ***********************************************************************************************************************
 * Code
 ***********************************************************************************************************************
 */

/**
 *************************************************************************************************************
 * \brief   rba_IoExtFscSps_PwmGetDiagInfo
 *
 *          Return the error information about the signal which are collected since the last call
 *          of rba_IoExtFscSps_PwmClrErr or rba_IoExtFscSps_PwmGetDiagInfo.
 *          The error information are cleared by reading.
 *
 * \param   uint16   idSignal_u16,
 * \param   uint32   *DiagInfo_pu32,
 *
 * \return  Std_ReturnType
 ********************************************************************************************************
 */
#define  RBA_IOEXTFSCSPS_START_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"
static Std_ReturnType rba_IoExtFscSps_PwmGetDiagInfo( rba_IoSigPwm_idSignal_tu16   idSignal_u16,
                                                      uint32                     * stDiagInfo_pu32 )
{
    const rba_IoExtFscSps_PwmFix_tst * Pwm_pcst;
    const rba_IoExtFscSps_DevFix_tst * Dev_pcst;
          rba_IoExtFscSps_DevVar_tst * Dev_pst;
    const rba_IoExtFscSps_StgFix_tst * Stg_pcst;
          rba_IoExtFscSps_StgVar_tst * Stg_pst;
          Std_ReturnType               staExec_en = E_NOT_OK;
          uint32                       xStgDiag_u32;
          uint32                       xDevDiag_u32;
          uint32                       stDiagInfo_u32 = 0;
    /* ------------------------------------------------------------------------------------------ */

    /* Make sure we are initialized */
    if( RBA_IOEXTFSCSPS_STATE_INIEND <= rba_IoExtFscSps_State_en )
    {
        /* Make sure we get valid input parameter */
        if(    ( rba_IoExtFscSps_PbPtr_pcst->Pwm_cpcast    != NULL_PTR )
            && ( rba_IoExtFscSps_PbPtr_pcst->maxidxPwm_u16 >= idSignal_u16 )
            && ( stDiagInfo_pu32 != NULL_PTR )
          )
        {
            /* setup pointer to pwm control structures */
            Pwm_pcst = &rba_IoExtFscSps_PbPtr_pcst->Pwm_cpcast[idSignal_u16];

            /* Make sure the pwm index is valid for this config set */
            if( NULL_PTR != Pwm_pcst->pwmSetDuty_cfp )
            {
                /* setup pointer to diagnosis data in pwm control structures */
                Dev_pcst = &rba_IoExtFscSps_PbPtr_pcst->Dev_cpcast[Pwm_pcst->idxDev_cu8];
                Dev_pst  = &rba_IoExtFscSps_Dev_ast[Pwm_pcst->idxDev_cu8];
                Stg_pcst = &Dev_pcst->Stg_cpcast[Pwm_pcst->idxStg_cu8] ;
                Stg_pst  = &Dev_pcst->Stg_cpast[Pwm_pcst->idxStg_cu8] ;

                /* -------------------------------------------------------------------------------------- */
                /* get the diagnosis info and clear the buffer afterwards                                 */
                /* -------------------------------------------------------------------------------------- */
                SchM_Enter_rba_IoExtFscSps_Diag();
                xStgDiag_u32 = (uint32)Stg_pst->DiagVal_u16;   // get collected error infos from stage
                Stg_pst->DiagVal_u16 = 0;                      // clear the errors after read

                xDevDiag_u32 = (uint32)Dev_pst->DiagVal_u16;   // get current errors from device
                SchM_Exit_rba_IoExtFscSps_Diag();

                /* -------------------------------------------------------------------------------------- */
                /* clear destination buffer before writing the diagnosis info                             */
                /*                                                                                        */
                /*   stage errors                      |   |   |  tested   |   error   |                  */
                /*     +---+---+---+---#---+---+---+---#---+---+---+---#---+---+---+---+                  */
                /*     |NEW| 0 | 0 | 0 | 0 | 0 | 0 | 0 |OFF|TST|OL |SCC|SCH|OL |SCC|SCH| xStgDiag_u32     */
                /*     +---+---+---+---#---+---+---+---#---+---+---+---#---+---+---+---+                  */
                /*      |                            |   |   |   |   |   |   |   |   |                    */
                /*      | +--------------------------------- +   |   +---+   |   +---+                    */
                /*      | |  +-----------------------+   |       |   |LS=|   |   |LS=|                    */
                /*      | |  | +-------------------------+       |   |HSx|   |   |HSx|                    */
                /*      | |  | | sequencer errors                |   +---+   |   +---+                    */
                /*      | |  | | ...-+---+---+---+---+---+       |   |   |   |   |   |                    */
                /*      | |  | |     |   |   |   |COM|SPI|       |   |   |   |   |   |                    */
                /*      | |  | | ..--+---+---+---+---+---+      ++   |   |   |   |   ++                   */
                /*      | |  | |  xDevDiag_u32     \   /        |   ++   |   |   +--+ |                   */
                /*      | |  | +------+             | |         |   | +--+   +--+   | |                   */
                /*      | |  +------+ |             | |         |   | |         |   | |                   */
                /*      V V         V V             V V         V   V V         V   V V                   */
                /*     +=+=+-+-#-+-+-+-#-+-+-+-#-+-+=+=#-+-+-+-#=+-+=+=#-+-+-+-#=+-+=+=+                  */
                /*     | | |0|0|0|0| | |0|0|0|0|0|0| | |0|0|0|0| |0| | |0|0|0|0| |0| | | stDiagInfo_pu32  */
                /*     +=+=+-+-#-+-+-+-#-+-+-+-#-+-+=+=#-+-+-+-#=+-+=+=#-+-+-+-#=+-+=+=+                  */
                /*      | | |       | |                         |   | |         |   | |                   */
                /*      | | |       | off(locked)               |   | |         |   | SCB error           */
                /*      | | |       TAC since last call         |   | |         |   SCG error             */
                /*      | | stage locked (off)                  |   | |         OL error                  */
                /*      | |                                     |   | SCB tested flag                     */
                /*      | testpulse since last call             |   SCG tested flag                       */
                /*      updated since last call                 OL tested flag                            */
                /*                                                                                        */
                /* -------------------------------------------------------------------------------------- */
                if( 0xFFFFu == Stg_pcst->dram_cau16[RBA_IOEXTFSCSPS_DRAM_OFFS_TYP_IDLEWAIT])
                {
                    /* HS : SCH=SCG , SCC=SCB */
                    stDiagInfo_u32 |= ( ( xStgDiag_u32 >> RBA_IOEXTFSCSPS_DIAG_ERR_SCH_POS ) & 1uL ) << RBA_IOEXTFSCSPS_DIAGPS_ERR_SCG_POS;
                    stDiagInfo_u32 |= ( ( xStgDiag_u32 >> RBA_IOEXTFSCSPS_DIAG_ERR_SCC_POS ) & 1uL ) << RBA_IOEXTFSCSPS_DIAGPS_ERR_SCB_POS;
                    stDiagInfo_u32 |= ( ( xStgDiag_u32 >> RBA_IOEXTFSCSPS_DIAG_TST_SCH_POS ) & 1uL ) << RBA_IOEXTFSCSPS_DIAGPS_TF_SCG_POS;
                    stDiagInfo_u32 |= ( ( xStgDiag_u32 >> RBA_IOEXTFSCSPS_DIAG_TST_SCC_POS ) & 1uL ) << RBA_IOEXTFSCSPS_DIAGPS_TF_SCB_POS;
                }
                else
                {
                    /* LS : SCH=SCB , SCC=SCG */
                    stDiagInfo_u32 |= ( ( xStgDiag_u32 >> RBA_IOEXTFSCSPS_DIAG_ERR_SCH_POS ) & 1uL ) << RBA_IOEXTFSCSPS_DIAGPS_ERR_SCB_POS;
                    stDiagInfo_u32 |= ( ( xStgDiag_u32 >> RBA_IOEXTFSCSPS_DIAG_ERR_SCC_POS ) & 1uL ) << RBA_IOEXTFSCSPS_DIAGPS_ERR_SCG_POS;
                    stDiagInfo_u32 |= ( ( xStgDiag_u32 >> RBA_IOEXTFSCSPS_DIAG_TST_SCH_POS ) & 1uL ) << RBA_IOEXTFSCSPS_DIAGPS_TF_SCB_POS;
                    stDiagInfo_u32 |= ( ( xStgDiag_u32 >> RBA_IOEXTFSCSPS_DIAG_TST_SCC_POS ) & 1uL ) << RBA_IOEXTFSCSPS_DIAGPS_TF_SCG_POS;
                }
                stDiagInfo_u32 |= ( ( xStgDiag_u32 >> RBA_IOEXTFSCSPS_DIAG_ERR_OL_POS  ) & 1uL ) << RBA_IOEXTFSCSPS_DIAGPS_ERR_OL_POS;
                stDiagInfo_u32 |= ( ( xStgDiag_u32 >> RBA_IOEXTFSCSPS_DIAG_TST_OL_POS  ) & 1uL ) << RBA_IOEXTFSCSPS_DIAGPS_TF_OL_POS;
                stDiagInfo_u32 |= ( ( xStgDiag_u32 >> RBA_IOEXTFSCSPS_DIAG_OFF_POS )     & 1uL ) << RBA_IOEXTFSCSPS_DIAGPS_OFF_POS;
                stDiagInfo_u32 |= ( ( xStgDiag_u32 >> RBA_IOEXTFSCSPS_DIAG_FIN_POS )     & 1uL ) << RBA_IOEXTFSCSPS_DIAGPS_TST_FIN_POS;
                stDiagInfo_u32 |= ( ( xStgDiag_u32 >> RBA_IOEXTFSCSPS_DIAG_NEW_POS )     & 1uL ) << RBA_IOEXTFSCSPS_DIAGPS_NEW_POS;

                stDiagInfo_u32 |= ( ( xDevDiag_u32 >> RBA_IOEXTFSCSPS_DEV_DIAG_SPI_POS ) & 1uL ) << RBA_IOEXTFSCSPS_DIAGPS_SPI_POS;
                stDiagInfo_u32 |= ( ( xDevDiag_u32 >> RBA_IOEXTFSCSPS_DEV_DIAG_COM_POS ) & 1uL ) << RBA_IOEXTFSCSPS_DIAGPS_COM_POS;

                SchM_Enter_rba_IoExtFscSps_Diag();
                *stDiagInfo_pu32 = stDiagInfo_u32;
                SchM_Exit_rba_IoExtFscSps_Diag();

                staExec_en = E_OK;
            }
        }
    }

    if ( E_OK != staExec_en )
    {
        /* -------------------------------------------------------------------------------------------------- */
        /* error during interface execution - set internal error bit                                          */
        /* - called outside the correct state                                                                 */
        /* - wrong input parameter                                                                            */
        /* -------------------------------------------------------------------------------------------------- */
        rba_IoExtFscSps_SetCommonError( RBA_IOEXTFSCSPS_SERVICE_ID_PWMGETDIAGINFO,
                                        RBA_IOEXTFSCSPS_ERROR_PWMDIAGGET_POS);
    }

    return( staExec_en );
}
#define  RBA_IOEXTFSCSPS_STOP_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"

/**
 ***********************************************************************************************************
 * \brief   rba_IoExtFscSps_PwmTstImp - set test pulse request
 *
 *          The test pulse request will be transfered to the device.
 *          The microcode itself execute this test pulse (test actuation)
 *
 * \param   uint16   idSignal_u16,
 *
 * \return  Std_ReturnType
 ***********************************************************************************************************
 */
#define  RBA_IOEXTFSCSPS_START_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"
static Std_ReturnType rba_IoExtFscSps_PwmTstImp( rba_IoSigPwm_idSignal_tu16 idSignal_u16 )
{
    const rba_IoExtFscSps_PwmFix_tst * Pwm_pcst;
          rba_IoExtFscSps_PwmVar_tst * Pwm_pst;
          Std_ReturnType               staExec_en = E_NOT_OK;
    /* ------------------------------------------------------------------------------------------ */

    /* Make sure we are initialized */
    if( RBA_IOEXTFSCSPS_STATE_INIEND <= rba_IoExtFscSps_State_en )
    {
        /* Make sure we get valid input parameter */
        if(    ( rba_IoExtFscSps_PbPtr_pcst->Pwm_cpcast    != NULL_PTR )
            && ( rba_IoExtFscSps_PbPtr_pcst->maxidxPwm_u16 >= idSignal_u16 )
          )
        {
            Pwm_pcst = &rba_IoExtFscSps_PbPtr_pcst->Pwm_cpcast[idSignal_u16];

            /* Make sure the pwm index is valid for this config set */
            if( NULL_PTR != Pwm_pcst->pwmSetDuty_cfp )
            {
                Pwm_pst  = &rba_IoExtFscSps_Pwm_ast[idSignal_u16];

                /* set testpulse indication */
                Pwm_pst->stTstReq_u16 = 1u; /* will never cleared because we need always the same value  */
                                            /* 0 needed during initialisation runtime */
                /* ------------------------------------------------------------------------------------------ */
                /* write the request bit to the configured DRAM location                                      */
                /* ------------------------------------------------------------------------------------------ */
                staExec_en = rba_IoExtFscSrv_ActvMethod( Pwm_pcst->idxMethWRTstReq_cen,  // method id
                                                         Pwm_pcst->adrrTstReq_cu16,      // DRAM address
                                                         NULL_PTR                        // no callback
                                                       );
                {                                                                  // debug feature
                    const rba_IoExtFscSps_DevFix_tst * const Dev_pcst = &rba_IoExtFscSps_PbPtr_pcst->Dev_cpcast[Pwm_pcst->idxDev_cu8];
                    Dev_pcst->Stg_cpast[Pwm_pcst->idxStg_cu8].cntTstReq_u16++;     // debug feature
                }                                                                  // debug feature
            }
        }
    }

    if ( E_OK != staExec_en )
    {
        /* -------------------------------------------------------------------------------------------------- */
        /* error during interface execution - set internal error bit                                          */
        /* - called outside the correct state                                                                 */
        /* - wrong input parameter                                                                            */
        /* - method still busy                                                                                */
        /* -------------------------------------------------------------------------------------------------- */
        rba_IoExtFscSps_SetCommonError( RBA_IOEXTFSCSPS_SERVICE_ID_PWMTSTIMP,
                                        RBA_IOEXTFSCSPS_ERROR_PWMDIAGTST_POS);
    }

    return(staExec_en);
}
#define  RBA_IOEXTFSCSPS_STOP_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"

/**
 *******************************************************************************************************
 * \brief   rba_IoExtFscSps_PwmCfgDiagCrnt
 *
 *          This interface function is used to Activate or Deactivate the Diagnosis current.
 *          --- not supported for FscSps
 *
 * \param   uint16   idSignal_u16  - signal id of the pwm signal,
 *          uint8    stDiagCrnt_u8 - STD_ON(switch on diag ct)/STD_OFF(switch off Diag ct)
 *
 * \return  Std_ReturnType  always E_NOT_OK
 *
 ********************************************************************************************************
 */
#define  RBA_IOEXTFSCSPS_START_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"
static Std_ReturnType rba_IoExtFscSps_PwmCfgDiagCrnt( rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                      uint8                      stDiagCrnt_u8 )
{
    /* ------------------------------------------------------------------------------------------ */
    rba_IoExtFscSps_SetCommonError( RBA_IOEXTFSCSPS_SERVICE_ID_PWMCFGDIAGCRNT,
                                    RBA_IOEXTFSCSPS_ERROR_PWMDIAGCUR_POS);

    (void) idSignal_u16;
    (void) stDiagCrnt_u8;
    return(E_NOT_OK);
}
#define  RBA_IOEXTFSCSPS_STOP_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"

//#if ( (defined RBA_IOEXTFSCSPS_ACTIVE) &&   RBA_IOEXTFSCSPS_NUMIDX_PWM > 0 ) )
#endif

//#ifdef RBA_IOEXTFSCSPS_GENERAL_DIA_STD_ON
#endif

//#ifdef RBA_IOEXTFSCSPS_GENERAL_PWM_STD_ON
#endif
