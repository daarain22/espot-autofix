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

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoSigIfAdapt.h"
#include "stm.h"

# if (RBA_IOSIGIFADAPT_STM_CFG_MODULE_ACTIVE == STD_ON)

# if (RBA_IOSIGIFADAPT_IODSIGSTM_API_ACTIVE == STD_ON)
#include "rba_IoSigStm.h"
#if (!defined(RBA_IOSIGSTM_AR_RELEASE_MAJOR_VERSION) ||                                                               \
             (RBA_IOSIGSTM_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGIFADAPT_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOSIGSTM_AR_RELEASE_MINOR_VERSION) ||                                                               \
             (RBA_IOSIGSTM_AR_RELEASE_MINOR_VERSION != RBA_IOSIGIFADAPT_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif
#endif//# if (RBA_IOSIGIFADAPT_IODSIGSTM_API_ACTIVE == STD_ON)


#if( RBA_IOSIGIFADAPT_CY150_MEMAPI_ACTIVE==STD_ON)
#include "rba_IoExtCy150.h"
#if (!defined(RBA_IOEXTCY150_AR_RELEASE_MAJOR_VERSION) ||                                                               \
             (RBA_IOEXTCY150_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGIFADAPT_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOEXTCY150_AR_RELEASE_MINOR_VERSION) ||                                                               \
             (RBA_IOEXTCY150_AR_RELEASE_MINOR_VERSION != RBA_IOSIGIFADAPT_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif
#endif//#if( RBA_IOSIGIFADAPT_CY150_MEMAPI_ACTIVE==STD_ON)

#if ( RBA_IOSIGIFADAPT_IODIAGPS_API_ACTIVE == STD_ON )
#include "rba_IoDiagPs.h"
#if (!defined(RBA_IODIAGPS_AR_RELEASE_MAJOR_VERSION) ||                                                           \
             (RBA_IODIAGPS_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGIFADAPT_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IODIAGPS_AR_RELEASE_MINOR_VERSION) ||                                                           \
             (RBA_IODIAGPS_AR_RELEASE_MINOR_VERSION != RBA_IOSIGIFADAPT_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif
#endif//#if ( RBA_IOSIGIFADAPT_IODIAGPS_API_ACTIVE == STD_ON )

#include "Bfx.h"
#if (!defined(BFX_AR_RELEASE_MAJOR_VERSION) ||                                                           \
             (BFX_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGIFADAPT_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(BFX_AR_RELEASE_MINOR_VERSION) ||                                                           \
             (BFX_AR_RELEASE_MINOR_VERSION != RBA_IOSIGIFADAPT_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

#if ( RBA_IOSIGIFADAPT_STM_CFG_DEV_ERROR_DETECT == STD_ON )
# include "Det.h"
# if (!defined(DET_AR_RELEASE_MAJOR_VERSION) ||                                                           \
             (DET_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGIFADAPT_AR_RELEASE_MAJOR_VERSION))
#  error "AUTOSAR major version undefined or mismatched"
# endif
# if (!defined(DET_AR_RELEASE_MINOR_VERSION) ||                                                           \
             (DET_AR_RELEASE_MINOR_VERSION != RBA_IOSIGIFADAPT_AR_RELEASE_MINOR_VERSION))
#  error "AUTOSAR minor version undefined or mismatched"
# endif
#endif /* #if ( RBA_IOSIGIFADAPT_STM_CFG_DEV_ERROR_DETECT == STD_ON ) */

//---------------------------------------------------------------------------------------------------------------------
// Defines/Macros (non-public)
//---------------------------------------------------------------------------------------------------------------------
#define RBA_IOSIGIFADAPT_STM_PWRSTAGE_ONE  1u
#define RBA_IOSIGIFADAPT_STM_PWRSTAGE_TWO  2u

/* Bitmasks to be used with DiagInfo from power stages */
#define STMHAL_ERRINFO_SCB_CONVERT_MSK    RBA_IODIAGPS_RB_ERR_SCB_MSK  /* Short circuit to Battery */
#define STMHAL_ERRINFO_SCG_CONVERT_MSK    RBA_IODIAGPS_RB_ERR_SCG_MSK  /* Short circuit to Ground  */
#define STMHAL_ERRINFO_OT_CONVERT_MSK     RBA_IODIAGPS_RB_ERR_OT_MSK   /* Over temperature         */
#define STMHAL_ERRINFO_OL_CONVERT_MSK     RBA_IODIAGPS_RB_ERR_OL_MSK   /* Open load                */
#define STMHAL_ERRINFO_NEW_CONVERT_MSK    RBA_IODIAGPS_RB_NEW_MSK      /* Updated flag             */



//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGIFADAPT_START_SEC_CODE
#include RBA_IOSIGIFADAPT_MEMMAP_H

#if (RBA_IOSIGIFADAPT_IODSIGSTM_API_ACTIVE == STD_ON)
/*
 **********************************************************************************************************************
 * \brief   rba_IoSigIfAdapt_Stm_Get - macro expansion of Stm_Get(SIGNAL)
 *
 * \param   const uint16 idSignal_cu16,   signal value as defined in Stm.h file
 *
 * \return  boolean True : signal is active
 *                  False: signal is idle
 *
 **********************************************************************************************************************
 */
FUNC(boolean, RBA_IOSIGIFADAPT_CODE) rba_IoSigIfAdapt_Stm_Get( const uint16 idSignal_cu16 )
{
    boolean  retValue_b = FALSE;
    rba_IoSigStm_tu8 stSig_u8;

    switch( idSignal_cu16 )
    {

        case RBA_IOSIGIFADAPT_STM_SIGNAL_LOCK:       //STM_GET_LOCK
        {
            if ( E_OK == rba_IoSigStm_GetLock( &stSig_u8 ) )
            {
                if( STD_ACTIVE == stSig_u8 )
                {
                    retValue_b = TRUE;
                }
                else
                {
                    retValue_b = FALSE;
                }
            }
            else
            {
#if (RBA_IOSIGIFADAPT_STM_CFG_DEV_ERROR_DETECT == STD_ON)
                (void)Det_ReportError(RBA_IOSIGIFADAPT_MODULE_ID,
                                      RBA_IOSIGIFADAPT_INSTANCE_ID,
                                      RBA_IOSIGIFADAPT_SERVICE_ID_STM_GET,
                                      RBA_IOSIGIFADAPT_E_CALLFAILED);
#endif
                retValue_b = FALSE;
            }
        }
        break;

        case RBA_IOSIGIFADAPT_STM_SIGNAL_KL15:       //STM_GET_KL15
        {
            if ( E_OK == rba_IoSigStm_GetKl15( &stSig_u8 ) )
            {
                if( STD_ACTIVE == stSig_u8 )
                {
                    retValue_b = TRUE;
                }
                else
                {
                    retValue_b = FALSE;
                }
            }
            else
            {
#if (RBA_IOSIGIFADAPT_STM_CFG_DEV_ERROR_DETECT == STD_ON)
                (void)Det_ReportError(RBA_IOSIGIFADAPT_MODULE_ID,
                                      RBA_IOSIGIFADAPT_INSTANCE_ID,
                                      RBA_IOSIGIFADAPT_SERVICE_ID_STM_GET,
                                      RBA_IOSIGIFADAPT_E_CALLFAILED);
#endif
                retValue_b = FALSE;
            }
        }
        break;
        case RBA_IOSIGIFADAPT_STM_SIGNAL_WDA:        //STM_GET_WDA
           {
            if ( E_OK == rba_IoSigStm_GetWda( &stSig_u8 ) )
            {
                if( STD_ACTIVE == stSig_u8 )
                {
                    retValue_b = TRUE;
                }
                else
                {
                    retValue_b = FALSE;
                }
            }
            else
            {
#if (RBA_IOSIGIFADAPT_STM_CFG_DEV_ERROR_DETECT == STD_ON)
                (void)Det_ReportError(RBA_IOSIGIFADAPT_MODULE_ID,
                                      RBA_IOSIGIFADAPT_INSTANCE_ID,
                                      RBA_IOSIGIFADAPT_SERVICE_ID_STM_GET,
                                      RBA_IOSIGIFADAPT_E_CALLFAILED);
#endif
                retValue_b = FALSE;
            }
        }
        break;

        case RBA_IOSIGIFADAPT_STM_SIGNAL_THOLD:      //STM_GET_THOLD
        {
            if ( E_OK == rba_IoSigStm_GetTholdStat( &stSig_u8 ) )
            {
                if( STD_ACTIVE == stSig_u8 )
                {
                    retValue_b = TRUE;
                }
                else
                {
                    retValue_b = FALSE;
                }
            }
            else
            {
#if (RBA_IOSIGIFADAPT_STM_CFG_DEV_ERROR_DETECT == STD_ON)
                (void)Det_ReportError(RBA_IOSIGIFADAPT_MODULE_ID,
                                      RBA_IOSIGIFADAPT_INSTANCE_ID,
                                      RBA_IOSIGIFADAPT_SERVICE_ID_STM_GET,
                                      RBA_IOSIGIFADAPT_E_CALLFAILED);
#endif
                retValue_b = FALSE;
            }
        }
        break;

#if( RBA_IOSIGIFADAPT_STM_PS1_CONFIGURED==STD_ON)
        case RBA_IOSIGIFADAPT_STM_SIGNAL_STAT1:      //STM_GET_STAT1
        {
            retValue_b = rba_IoSigIfAdapt_Stm_GetState( RBA_IOSIGIFADAPT_STM_PWRSTAGE_ONE );
        }
        break;
#endif//#if( RBA_IOSIGIFADAPT_STM_PS1_CONFIGURED==STD_ON)

#if( RBA_IOSIGIFADAPT_STM_PS2_CONFIGURED==STD_ON)
        case RBA_IOSIGIFADAPT_STM_SIGNAL_STAT2:      //STM_GET_STAT2
        {
            retValue_b = rba_IoSigIfAdapt_Stm_GetState( RBA_IOSIGIFADAPT_STM_PWRSTAGE_TWO );
        }
        break;
#endif//#if( RBA_IOSIGIFADAPT_STM_PS2_CONFIGURED==STD_ON)

        case RBA_IOSIGIFADAPT_STM_SIGNAL_START:      //STM_GET_START
        {
            if ( E_OK == rba_IoSigStm_GetStartSig( &stSig_u8 ) )
            {
                if( STD_ACTIVE == stSig_u8 )
                {
                    retValue_b = TRUE;
                }
                else
                {
                    retValue_b = FALSE;
                }
            }
            else
            {
#if (RBA_IOSIGIFADAPT_STM_CFG_DEV_ERROR_DETECT == STD_ON)
                (void)Det_ReportError(RBA_IOSIGIFADAPT_MODULE_ID,
                                      RBA_IOSIGIFADAPT_INSTANCE_ID,
                                      RBA_IOSIGIFADAPT_SERVICE_ID_STM_GET,
                                      RBA_IOSIGIFADAPT_E_CALLFAILED);
#endif
                retValue_b = FALSE;
            }
        }
        break;

        case RBA_IOSIGIFADAPT_STM_SIGNAL_SETHT:      //STM_GET_HTO
        {
            if ( E_OK == rba_IoSigStm_GetHto( &stSig_u8 ) )
            {
                if( STD_ACTIVE == stSig_u8 )
                {
                    retValue_b = TRUE;
                }
                else
                {
                    retValue_b = FALSE;
                }
            }
            else
            {
#if (RBA_IOSIGIFADAPT_STM_CFG_DEV_ERROR_DETECT == STD_ON)
                (void)Det_ReportError(RBA_IOSIGIFADAPT_MODULE_ID,
                                      RBA_IOSIGIFADAPT_INSTANCE_ID,
                                      RBA_IOSIGIFADAPT_SERVICE_ID_STM_GET,
                                      RBA_IOSIGIFADAPT_E_CALLFAILED);
#endif
                retValue_b = FALSE;
            }
        }
        break;

        case RBA_IOSIGIFADAPT_STM_SIGNAL_TESTMODE:   //STM_GET_TESTMODE
        case RBA_IOSIGIFADAPT_STM_SIGNAL_WDA_MODE:   //STM_GET_WDA_MODE
        case RBA_IOSIGIFADAPT_STM_SIGNAL_KL15_UV:    //STM_GET_KL15_UV
        case RBA_IOSIGIFADAPT_STM_SIGNAL_ON:         //STM_GET_ON
        case RBA_IOSIGIFADAPT_STM_SIGNAL_OFF1:       //STM_GET_OFF1
        case RBA_IOSIGIFADAPT_STM_SIGNAL_ONLATCH:    //STM_GET_ONLATCH
        case RBA_IOSIGIFADAPT_STM_IO_REG:            //STM_IO_REG
        case RBA_IOSIGIFADAPT_STM_START_REG:         //STM_IO_REG
        case RBA_IOSIGIFADAPT_STM_SIGNAL_OFF2:       //STM_GET_OFF2
        {
            retValue_b = FALSE;
        }
        break;

        default:
        {
#if (RBA_IOSIGIFADAPT_STM_CFG_DEV_ERROR_DETECT == STD_ON)
            (void)Det_ReportError(RBA_IOSIGIFADAPT_MODULE_ID,
                                  RBA_IOSIGIFADAPT_INSTANCE_ID,
                                  RBA_IOSIGIFADAPT_SERVICE_ID_STM_GET,
                                  RBA_IOSIGIFADAPT_E_CALLFAILED);
#endif
            retValue_b = FALSE;
        }
        break;
    }// end of switch

    return ( retValue_b );
}
 /*
  **********************************************************************************************************************
  * \brief   rba_IoSigIfAdapt_Stm_Get_StartLatch - Get the status of start latch from rba_IoSigStm
  *
  * \param   stSig_u8,   will get the current status of get status latch that is idle or active
  *
  * \return  uint16 RBA_IOSIGIFADAPT_STM_STARTLATCH_ACTIVE    : value is active
  *                  RBA_IOSIGIFADAPT_STM_STARTLATCH_IDLE     : value is idle
  *                  RBA_IOSIGIFADAPT_STM_STARTLATCH_INVALID: wrong value because Value will be updated in second call only
  **********************************************************************************************************************
  */
FUNC(uint16, RBA_IOSIGIFADAPT_CODE) rba_IoSigIfAdapt_Stm_Get_StartLatch( void )
{
      uint16 valReturn_u16 = RBA_IOSIGIFADAPT_STM_STARTLATCH_IDLE;
      rba_IoSigStm_tu8 stSig_u8;

     if ( E_OK == rba_IoSigStm_GetStartLatch( &stSig_u8 ) )
     {
         if( STD_ACTIVE == stSig_u8 )
         {
             valReturn_u16 = RBA_IOSIGIFADAPT_STM_STARTLATCH_ACTIVE;
         }
         else
         {
             valReturn_u16 = RBA_IOSIGIFADAPT_STM_STARTLATCH_IDLE;
         }
     }
     else
     {
         //As per legacy code det error not required 0xFF is valid for first call because
         //Value will be updated in second call only
         valReturn_u16 = RBA_IOSIGIFADAPT_STM_STARTLATCH_INVALID;
     }
     return (valReturn_u16);
}
 /*
  **********************************************************************************************************************
  * \brief   rba_IoSigIfAdapt_Stm_ClrStartLatch - Clear the start_latch value using rba_IoSigStm
  *
  * \param   void
  *
  * \return  void
  **********************************************************************************************************************
  */
 FUNC(void, RBA_IOSIGIFADAPT_CODE) rba_IoSigIfAdapt_Stm_ClrStartLatch( void )
 {
     Std_ReturnType  varStdRet_uo= E_NOT_OK;

     varStdRet_uo = rba_IoSigStm_SetStartLatch( (uint8)rba_IoSigStm_stIdle_e );

     // If clearing start latch is not done trigger Det error
         if ( E_OK != varStdRet_uo )
         {
 #if (RBA_IOSIGIFADAPT_STM_CFG_DEV_ERROR_DETECT == STD_ON)
             (void)Det_ReportError(RBA_IOSIGIFADAPT_MODULE_ID,
                                   RBA_IOSIGIFADAPT_INSTANCE_ID,
                                   RBA_IOSIGIFADAPT_SERVICE_ID_STM_SETSTARTLATCH,
                                   RBA_IOSIGIFADAPT_E_CALLFAILED);
 #endif
         }
 }

 /*
**********************************************************************************************************************
  * \brief   rba_IoSigIfAdapt_Stm_Set_StartLatch - Set the start latch value using rba_IoSigStm to set  idle
  *
  * \param   startLatch_u8,   signal value as required to set idle state
  *
  * \return  void
**********************************************************************************************************************
  */
FUNC(void, RBA_IOSIGIFADAPT_CODE) rba_IoSigIfAdapt_Stm_Set_StartLatch( rba_IoSigStm_tu8 startLatch_u8 )
{
     Std_ReturnType varStdRet_uo= E_NOT_OK;

     if(STD_IDLE==startLatch_u8)
     {
         varStdRet_uo=rba_IoSigStm_SetStartLatch((uint8)rba_IoSigStm_stIdle_e);
     }
     else
     {
         varStdRet_uo=E_NOT_OK;//Will set only when passed value is other than idle
     }
     if ( E_OK != varStdRet_uo )
     {
 #if (RBA_IOSIGIFADAPT_STM_CFG_DEV_ERROR_DETECT == STD_ON)
         (void)Det_ReportError(RBA_IOSIGIFADAPT_MODULE_ID,
                               RBA_IOSIGIFADAPT_INSTANCE_ID,
                               RBA_IOSIGIFADAPT_SERVICE_ID_STM_SETSTARTLATCH,
                               RBA_IOSIGIFADAPT_E_CALLFAILED);
 #endif
     }
}
 /*
  **********************************************************************************************************************
  * \brief   rba_IoSigIfAdapt_Stm_Set_Hto - Set the Hto value using rba_IoSigStm to set active or idle
  *
  * \param   setHto_u8,   signal value as required to set active or idle
  *
  * \return  void
  **********************************************************************************************************************
  */
 FUNC(void, RBA_IOSIGIFADAPT_CODE) rba_IoSigIfAdapt_Stm_Set_Hto( rba_IoSigStm_tu8 setHto_u8 )
 {
     Std_ReturnType varStdRet_uo= E_NOT_OK;

     if(STD_IDLE==setHto_u8)
     {
         varStdRet_uo=rba_IoSigStm_SetHto((uint8)rba_IoSigStm_stIdle_e);
     }
     else if(STD_ACTIVE==setHto_u8)
     {
         varStdRet_uo=rba_IoSigStm_SetHto((uint8)rba_IoSigStm_stActive_e);
     }
     else
     {
         varStdRet_uo=E_NOT_OK;//Will set only when passed value is neither active nor idle
     }
     if ( E_OK != varStdRet_uo )
     {
 #if (RBA_IOSIGIFADAPT_STM_CFG_DEV_ERROR_DETECT == STD_ON)
         (void)Det_ReportError(RBA_IOSIGIFADAPT_MODULE_ID,
                               RBA_IOSIGIFADAPT_INSTANCE_ID,
                               RBA_IOSIGIFADAPT_SERVICE_ID_STM_SETHTO,
                               RBA_IOSIGIFADAPT_E_CALLFAILED);
 #endif
     }
 }

#if(RBA_IOSIGIFADAPT_STM_PS1_CONFIGURED==STD_ON)
/*
 **********************************************************************************************************************
 * \brief   rba_IoSigIfAdapt_Stm_PsStg1_Off - Switch OFF STM relay based on the parameter passed
 *
 * \param   code    Describes which power stage, Value 1=> PsStg1
 * \return  void
 **********************************************************************************************************************
 */
FUNC(void, RBA_IOSIGIFADAPT_CODE) rba_IoSigIfAdapt_Stm_PsStg1_Off(void)

{
    Std_ReturnType varStdRet_uo;
    varStdRet_uo = rba_IoSigStm_SwitchOff(rba_IoSigStmConf_rba_IoSigStm_Signal_PwrStg_1);

    if( E_OK != varStdRet_uo )
        {
#if (RBA_IOSIGIFADAPT_STM_CFG_DEV_ERROR_DETECT == STD_ON)
            (void)Det_ReportError(RBA_IOSIGIFADAPT_MODULE_ID,
                                  RBA_IOSIGIFADAPT_INSTANCE_ID,
                                  RBA_IOSIGIFADAPT_SERVICE_ID_STM_PWRSTGOFF,
                                  RBA_IOSIGIFADAPT_E_CALLFAILED);
#endif
        }

}

/*
 **********************************************************************************************************************
 * \brief   rba_IoSigIfAdapt_Stm_PsStg1_On - Switch ON STM relay based on the parameter passed
 *
 * \param   code    Describes which power stage, Value 1=> PsStg1
 * \return  void
 **********************************************************************************************************************
 */
FUNC(void, RBA_IOSIGIFADAPT_CODE) rba_IoSigIfAdapt_Stm_PsStg1_On(void)

{
     Std_ReturnType varStdRet_uo;
     varStdRet_uo = rba_IoSigStm_SwitchOn( rba_IoSigStmConf_rba_IoSigStm_Signal_PwrStg_1);

    if( E_OK != varStdRet_uo )
        {
#if (RBA_IOSIGIFADAPT_STM_CFG_DEV_ERROR_DETECT == STD_ON)
            (void)Det_ReportError(RBA_IOSIGIFADAPT_MODULE_ID,
                                  RBA_IOSIGIFADAPT_INSTANCE_ID,
                                  RBA_IOSIGIFADAPT_SERVICE_ID_STM_PWRSTGON,
                                  RBA_IOSIGIFADAPT_E_CALLFAILED);
#endif
        }

}
#endif//#if(RBA_IOSIGIFADAPT_STM_PS1_CONFIGURED==STD_ON)

#if(RBA_IOSIGIFADAPT_STM_PS2_CONFIGURED==STD_ON)
/*
 **********************************************************************************************************************
 * \brief   rba_IoSigIfAdapt_Stm_PsStg2_On - Switch ON STM relay based on the parameter passed
 *
 * \param   code    Describes which power stage, Value 2=> PsStg2
 * \return  void
 **********************************************************************************************************************
 */
FUNC(void, RBA_IOSIGIFADAPT_CODE) rba_IoSigIfAdapt_Stm_PsStg2_On(void)

{
    Std_ReturnType varStdRet_uo;
    varStdRet_uo = rba_IoSigStm_SwitchOn( rba_IoSigStmConf_rba_IoSigStm_Signal_PwrStg_2);

    if( E_OK != varStdRet_uo )
        {
#if (RBA_IOSIGIFADAPT_STM_CFG_DEV_ERROR_DETECT == STD_ON)
            (void)Det_ReportError(RBA_IOSIGIFADAPT_MODULE_ID,
                                  RBA_IOSIGIFADAPT_INSTANCE_ID,
                                  RBA_IOSIGIFADAPT_SERVICE_ID_STM_PWRSTGON,
                                  RBA_IOSIGIFADAPT_E_CALLFAILED);
#endif
        }

}

/*
 **********************************************************************************************************************
 * \brief   rba_IoSigIfAdapt_Stm_PsStg2_Off - Switch OFF STM relay based on the parameter passed
 *
 * \param   code    Describes which power stage, Value 2=> PsStg2
 * \return  void
 **********************************************************************************************************************
 */
FUNC(void, RBA_IOSIGIFADAPT_CODE) rba_IoSigIfAdapt_Stm_PsStg2_Off(void)

{
    Std_ReturnType varStdRet_uo;

    varStdRet_uo = rba_IoSigStm_SwitchOff( rba_IoSigStmConf_rba_IoSigStm_Signal_PwrStg_2);

    if( E_OK != varStdRet_uo )
        {
#if (RBA_IOSIGIFADAPT_STM_CFG_DEV_ERROR_DETECT == STD_ON)
            (void)Det_ReportError(RBA_IOSIGIFADAPT_MODULE_ID,
                                  RBA_IOSIGIFADAPT_INSTANCE_ID,
                                  RBA_IOSIGIFADAPT_SERVICE_ID_STM_PWRSTGOFF,
                                  RBA_IOSIGIFADAPT_E_CALLFAILED);
#endif
        }

}

#endif//#if(RBA_IOSIGIFADAPT_STM_PS2_CONFIGURED==STD_ON)

/*
 **********************************************************************************************************************
 * \brief   rba_IoSigIfAdapt_Stm_GetState - get the state of STM poerstage based on the parameter passed
 *
 * \param   code    Based on this value corresponding STM Pwr stage state(ON or OFF) will be returend
 *
 * \return  boolean 0->off, 1->on
 **********************************************************************************************************************
 */
FUNC(boolean, RBA_IOSIGIFADAPT_CODE) rba_IoSigIfAdapt_Stm_GetState( const uint8 nrStmPwrStg_cu8 )
{
    Std_ReturnType varStdRet_uo = E_NOT_OK;
    rba_IoSigStm_tu8 stSignal_u8 = STD_IDLE;
    boolean valReturn_b = FALSE;

    if ( RBA_IOSIGIFADAPT_STM_PWRSTAGE_ONE == nrStmPwrStg_cu8 )
    {
 #if(RBA_IOSIGIFADAPT_STM_PS1_CONFIGURED==STD_ON)
        varStdRet_uo = rba_IoSigStm_GetPsState(rba_IoSigStmConf_rba_IoSigStm_Signal_PwrStg_1, &stSignal_u8);
#endif// #if(RBA_IOSIGIFADAPT_STM_PS1_CONFIGURED==STD_ON)
    }

    else if ( RBA_IOSIGIFADAPT_STM_PWRSTAGE_TWO == nrStmPwrStg_cu8 )
    {
 #if(RBA_IOSIGIFADAPT_STM_PS2_CONFIGURED==STD_ON)
         varStdRet_uo = rba_IoSigStm_GetPsState(rba_IoSigStmConf_rba_IoSigStm_Signal_PwrStg_2, &stSignal_u8);
#endif// #if(RBA_IOSIGIFADAPT_STM_PS2_CONFIGURED==STD_ON)
    }

    else
    {
        stSignal_u8 = STD_IDLE;
    }

    //Update the status of the signal
    if(stSignal_u8==STD_IDLE)
    {
        valReturn_b = FALSE;
    }
    else if(stSignal_u8==STD_ACTIVE)
    {
        valReturn_b = TRUE;
    }
    else
    {
        varStdRet_uo = E_NOT_OK;
    }

    if( E_OK != varStdRet_uo )
    {
#if (RBA_IOSIGIFADAPT_STM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(RBA_IOSIGIFADAPT_MODULE_ID,
                              RBA_IOSIGIFADAPT_INSTANCE_ID,
                              RBA_IOSIGIFADAPT_SERVICE_ID_STM_GETSTATE,
                              RBA_IOSIGIFADAPT_E_CALLFAILED);
#endif
        valReturn_b = FALSE;
    }

    return ( valReturn_b );
}

/*
 **********************************************************************************************************************
 * \brief   rba_IoSigIfAdapt_Stm_PwrStg_StateChange - Switch ON or OFF the STM relays based on the parameter passed
 *
 * \param   code    Describes which power stage, Value 1=> PwrStg1, 2 => PwrStg2
 * \param   stPwrStgState_cb    Based on this value Power stage will be ON or OFF. Value 0=> ON, 1 =>OFF
 * \return  void
 **********************************************************************************************************************
 */
FUNC(void, RBA_IOSIGIFADAPT_CODE) rba_IoSigIfAdapt_Stm_PwrStg_StateChange(const uint32 nrCode_cu32,
                                                                           const boolean stPwrStgState_cb)
{
    Std_ReturnType varStdRet1_uo= E_NOT_OK;
    Std_ReturnType varStdRet2_uo= E_NOT_OK;

    if(!stPwrStgState_cb)
    {
        if( RBA_IOSIGIFADAPT_STM_PWRSTAGE_ONE == nrCode_cu32 )
        {
#if(RBA_IOSIGIFADAPT_STM_PS1_CONFIGURED==STD_ON)
            varStdRet1_uo = rba_IoSigStm_SwitchOn( rba_IoSigStmConf_rba_IoSigStm_Signal_PwrStg_1);
#endif//#if(RBA_IOSIGIFADAPT_STM_PS1_CONFIGURED==STD_ON)

#if(RBA_IOSIGIFADAPT_STM_PS2_CONFIGURED==STD_ON)
            varStdRet2_uo = rba_IoSigStm_SwitchOff( rba_IoSigStmConf_rba_IoSigStm_Signal_PwrStg_2);
#endif//#if(RBA_IOSIGIFADAPT_STM_PS2_CONFIGURED==STD_ON)

        }
        else if( RBA_IOSIGIFADAPT_STM_PWRSTAGE_TWO == nrCode_cu32 )
        {
#if(RBA_IOSIGIFADAPT_STM_PS1_CONFIGURED==STD_ON)
            varStdRet1_uo = rba_IoSigStm_SwitchOff( rba_IoSigStmConf_rba_IoSigStm_Signal_PwrStg_1);
#endif//#if(RBA_IOSIGIFADAPT_STM_PS1_CONFIGURED==STD_ON)

#if(RBA_IOSIGIFADAPT_STM_PS2_CONFIGURED==STD_ON)
            varStdRet2_uo = rba_IoSigStm_SwitchOn( rba_IoSigStmConf_rba_IoSigStm_Signal_PwrStg_2);
#endif//#if(RBA_IOSIGIFADAPT_STM_PS2_CONFIGURED==STD_ON)

        }
        else //both the power stages ON
        {
#if(RBA_IOSIGIFADAPT_STM_PS1_CONFIGURED==STD_ON)
           varStdRet1_uo = rba_IoSigStm_SwitchOn( rba_IoSigStmConf_rba_IoSigStm_Signal_PwrStg_1);
#endif//#if(RBA_IOSIGIFADAPT_STM_PS1_CONFIGURED==STD_ON)

#if(RBA_IOSIGIFADAPT_STM_PS2_CONFIGURED==STD_ON)
           varStdRet2_uo = rba_IoSigStm_SwitchOn( rba_IoSigStmConf_rba_IoSigStm_Signal_PwrStg_2);
#endif//#if(RBA_IOSIGIFADAPT_STM_PS2_CONFIGURED==STD_ON)

        }
        if( (E_OK != varStdRet1_uo) || (E_OK != varStdRet2_uo) )
        {
#if (RBA_IOSIGIFADAPT_STM_CFG_DEV_ERROR_DETECT == STD_ON)
            (void)Det_ReportError(RBA_IOSIGIFADAPT_MODULE_ID,
                                  RBA_IOSIGIFADAPT_INSTANCE_ID,
                                  RBA_IOSIGIFADAPT_SERVICE_ID_STM_PWRSTGON,
                                  RBA_IOSIGIFADAPT_E_CALLFAILED);
#endif
        }
    }
    else // stPwrStgState_cb equal to RBA_IOSIGIFADAPT_STM_OFF
    {
        if( RBA_IOSIGIFADAPT_STM_PWRSTAGE_ONE == nrCode_cu32 )
        {
#if(RBA_IOSIGIFADAPT_STM_PS1_CONFIGURED==STD_ON)
            varStdRet1_uo = rba_IoSigStm_SwitchOff( rba_IoSigStmConf_rba_IoSigStm_Signal_PwrStg_1);
#endif//#if(RBA_IOSIGIFADAPT_STM_PS1_CONFIGURED==STD_ON)

#if(RBA_IOSIGIFADAPT_STM_PS2_CONFIGURED==STD_ON)
             varStdRet2_uo = rba_IoSigStm_SwitchOn( rba_IoSigStmConf_rba_IoSigStm_Signal_PwrStg_2);
#endif//#if(RBA_IOSIGIFADAPT_STM_PS2_CONFIGURED==STD_ON)

        }
        else if( RBA_IOSIGIFADAPT_STM_PWRSTAGE_TWO == nrCode_cu32 )
        {
#if(RBA_IOSIGIFADAPT_STM_PS1_CONFIGURED==STD_ON)
            varStdRet1_uo = rba_IoSigStm_SwitchOn( rba_IoSigStmConf_rba_IoSigStm_Signal_PwrStg_1);
#endif//#if(RBA_IOSIGIFADAPT_STM_PS1_CONFIGURED==STD_ON)

#if(RBA_IOSIGIFADAPT_STM_PS2_CONFIGURED==STD_ON)
            varStdRet2_uo = rba_IoSigStm_SwitchOff( rba_IoSigStmConf_rba_IoSigStm_Signal_PwrStg_2);
#endif//#if(RBA_IOSIGIFADAPT_STM_PS2_CONFIGURED==STD_ON)

        }
        else  //both the power stages OFF
        {
#if(RBA_IOSIGIFADAPT_STM_PS1_CONFIGURED==STD_ON)
            varStdRet1_uo = rba_IoSigStm_SwitchOff( rba_IoSigStmConf_rba_IoSigStm_Signal_PwrStg_1);
#endif//#if(RBA_IOSIGIFADAPT_STM_PS1_CONFIGURED==STD_ON)

#if(RBA_IOSIGIFADAPT_STM_PS2_CONFIGURED==STD_ON)
            varStdRet2_uo = rba_IoSigStm_SwitchOff( rba_IoSigStmConf_rba_IoSigStm_Signal_PwrStg_2);
#endif//#if(RBA_IOSIGIFADAPT_STM_PS2_CONFIGURED==STD_ON)

        }
        if( (E_OK != varStdRet1_uo) || (E_OK != varStdRet2_uo) )
        {
#if (RBA_IOSIGIFADAPT_STM_CFG_DEV_ERROR_DETECT == STD_ON)
            (void)Det_ReportError(RBA_IOSIGIFADAPT_MODULE_ID,
                                  RBA_IOSIGIFADAPT_INSTANCE_ID,
                                  RBA_IOSIGIFADAPT_SERVICE_ID_STM_PWRSTGOFF,
                                  RBA_IOSIGIFADAPT_E_CALLFAILED);
#endif
        }
    }

}

#endif//RBA_IOSIGIFADAPT_IODSIGSTM_API_ACTIVE


#if( RBA_IOSIGIFADAPT_CY150_MEMAPI_ACTIVE==STD_ON)
/*
 **********************************************************************************************************************
 * \brief   rba_IoSigIfAdapt_Cy150_MemGet - Get the memory register bit value from rba_IoExtCy150
 *
 * \param   const uint16 idSignal_cu16,   signal name whose value as be collected
 *
 * \return  uint16 RBA_IOSIGIFADAPT_CY150_MEMGET_SUCCESS    : Received signal is proper
 *                 RBA_IOSIGIFADAPT_CY150_MEMGET_NOTSUCCESS : Received signal is not proper
 **********************************************************************************************************************
 */
FUNC(uint16, RBA_IOSIGIFADAPT_CODE) rba_IoSigIfAdapt_Cy150_MemGet(const uint16 idSignal_cu16)
{
    uint16 valReturn_u16 = RBA_IOSIGIFADAPT_CY150_MEMGET_NOTSUCCESS ;
    rba_IoExtCy150_tu16 memGetValue_pu16;

    switch( idSignal_cu16 )
    {
        //To get the status of Enable monoflop bit from memory register
        case RBA_IOSIGIFADAPT_CY150_SIGNAL_MEMEN:
        {
            if ( E_OK == rba_IoExtCy150_MemGet(RBA_IOEXTCY150MEM_EN,&memGetValue_pu16 ) )
            {
                valReturn_u16=memGetValue_pu16;
            }
            else
            {
#if (RBA_IOSIGIFADAPT_STM_CFG_DEV_ERROR_DETECT == STD_ON)
                (void)Det_ReportError(RBA_IOSIGIFADAPT_MODULE_ID,
                                      RBA_IOSIGIFADAPT_INSTANCE_ID,
                                      RBA_IOSIGIFADAPT_SERVICE_ID_STM_CY150MEM_GET,
                                      RBA_IOSIGIFADAPT_E_CALLFAILED);
#endif
                valReturn_u16 = RBA_IOSIGIFADAPT_CY150_MEMGET_NOTSUCCESS;
            }
        }
        break;

        //To get the status of Start monoflop bit from memory register
        case RBA_IOSIGIFADAPT_CY150_SIGNAL_MEMSTART:
        {
            if ( E_OK == rba_IoExtCy150_MemGet(RBA_IOEXTCY150MEM_START,&memGetValue_pu16 ) )
            {
                valReturn_u16=memGetValue_pu16;
            }
            else
            {
#if (RBA_IOSIGIFADAPT_STM_CFG_DEV_ERROR_DETECT == STD_ON)
                (void)Det_ReportError(RBA_IOSIGIFADAPT_MODULE_ID,
                                      RBA_IOSIGIFADAPT_INSTANCE_ID,
                                      RBA_IOSIGIFADAPT_SERVICE_ID_STM_CY150MEM_GET,
                                      RBA_IOSIGIFADAPT_E_CALLFAILED);
#endif
                valReturn_u16 = RBA_IOSIGIFADAPT_CY150_MEMGET_NOTSUCCESS;
            }
        }
        break;

        //To get the status of Enable charge pump CMEM bit from memory register
        case RBA_IOSIGIFADAPT_CY150_SIGNAL_CPEN:
        {
            if ( E_OK == rba_IoExtCy150_MemGet(RBA_IOEXTCY150MEM_CPEN,&memGetValue_pu16 ) )
            {
                valReturn_u16=memGetValue_pu16;
            }
            else
            {
#if (RBA_IOSIGIFADAPT_STM_CFG_DEV_ERROR_DETECT == STD_ON)
                (void)Det_ReportError(RBA_IOSIGIFADAPT_MODULE_ID,
                                      RBA_IOSIGIFADAPT_INSTANCE_ID,
                                      RBA_IOSIGIFADAPT_SERVICE_ID_STM_CY150MEM_GET,
                                      RBA_IOSIGIFADAPT_E_CALLFAILED);
#endif
                valReturn_u16 = RBA_IOSIGIFADAPT_CY150_MEMGET_NOTSUCCESS;
            }
        }
        break;

        //To get the status of  Monoflop: timer uppermost 5 bits from memory register
        case RBA_IOSIGIFADAPT_CY150_SIGNAL_MEM:
        {
            if ( E_OK == rba_IoExtCy150_MemGet(RBA_IOEXTCY150MEM_MEM,&memGetValue_pu16 ) )
            {
                valReturn_u16=memGetValue_pu16;
            }
            else
            {
#if (RBA_IOSIGIFADAPT_STM_CFG_DEV_ERROR_DETECT == STD_ON)
                (void)Det_ReportError(RBA_IOSIGIFADAPT_MODULE_ID,
                                      RBA_IOSIGIFADAPT_INSTANCE_ID,
                                      RBA_IOSIGIFADAPT_SERVICE_ID_STM_CY150MEM_GET,
                                      RBA_IOSIGIFADAPT_E_CALLFAILED);
#endif
                valReturn_u16 = RBA_IOSIGIFADAPT_CY150_MEMGET_NOTSUCCESS;
            }
        }
        break;

        //If passed signals is none of the above existing signal then set read was not successful
        default:
        {
            valReturn_u16 = RBA_IOSIGIFADAPT_CY150_MEMGET_NOTSUCCESS;
        }
        break;
    }// end of switch

    return ( valReturn_u16 );
}
/*
 **********************************************************************************************************************
 * \brief   rba_IoSigIfAdapt_Cy150_MemSet - Set the memory register bits value into rba_IoExtCy150
 *
 * \param   const uint16 idSignal_cu16,   signal name whose value as be updated
 *          rba_IoExtCy150_tu16 memSetValue_u16 value to be set into register bit
 *
 * \return  uint16 RBA_IOSIGIFADAPT_CY150_MEMSET_SUCCESS    : Setting new value into register bit was successful
 *                  RBA_IOSIGIFADAPT_CY150_MEMSET_NOTSUCCESS: Setting new value into register bit was not successful
 **********************************************************************************************************************
 */
FUNC(uint16, RBA_IOSIGIFADAPT_CODE) rba_IoSigIfAdapt_Cy150_MemSet(const uint16 idSignal_cu16,
                                                                            rba_IoExtCy150_tu16 memSetValue_u16)
{
    uint16 valReturn_u16 =RBA_IOSIGIFADAPT_CY150_MEMSET_NOTSUCCESS;

    switch( idSignal_cu16 )
    {
        //To set bit Enable monoflop into memory register
        case RBA_IOSIGIFADAPT_CY150_SIGNAL_MEMEN:
        {
            if ( E_OK == rba_IoExtCy150_MemSet(RBA_IOEXTCY150MEM_EN,memSetValue_u16 ) )
            {
                valReturn_u16 = RBA_IOSIGIFADAPT_CY150_MEMSET_SUCCESS;
            }
            else
            {
#if (RBA_IOSIGIFADAPT_STM_CFG_DEV_ERROR_DETECT == STD_ON)
                (void)Det_ReportError(RBA_IOSIGIFADAPT_MODULE_ID,
                                      RBA_IOSIGIFADAPT_INSTANCE_ID,
                                      RBA_IOSIGIFADAPT_SERVICE_ID_STM_CY150MEM_SET,
                                      RBA_IOSIGIFADAPT_E_CALLFAILED);
#endif
                valReturn_u16 = RBA_IOSIGIFADAPT_CY150_MEMSET_NOTSUCCESS;
            }
        }
        break;

        //To set bit Start monoflop into memory register
        case RBA_IOSIGIFADAPT_CY150_SIGNAL_MEMSTART:
        {
            if ( E_OK == rba_IoExtCy150_MemSet(RBA_IOEXTCY150MEM_START,memSetValue_u16 ) )
            {
                valReturn_u16 = RBA_IOSIGIFADAPT_CY150_MEMSET_SUCCESS;
            }
            else
            {
#if (RBA_IOSIGIFADAPT_STM_CFG_DEV_ERROR_DETECT == STD_ON)
                (void)Det_ReportError(RBA_IOSIGIFADAPT_MODULE_ID,
                                      RBA_IOSIGIFADAPT_INSTANCE_ID,
                                      RBA_IOSIGIFADAPT_SERVICE_ID_STM_CY150MEM_SET,
                                      RBA_IOSIGIFADAPT_E_CALLFAILED);
#endif
                valReturn_u16 = RBA_IOSIGIFADAPT_CY150_MEMSET_NOTSUCCESS;
            }
        }
        break;

        //To set bit Enable charge pump CMEM into memory register
        case RBA_IOSIGIFADAPT_CY150_SIGNAL_CPEN:
        {
            if ( E_OK == rba_IoExtCy150_MemSet(RBA_IOEXTCY150MEM_CPEN,memSetValue_u16 ) )
            {
                valReturn_u16 = RBA_IOSIGIFADAPT_CY150_MEMSET_SUCCESS;
            }
            else
            {
#if (RBA_IOSIGIFADAPT_STM_CFG_DEV_ERROR_DETECT == STD_ON)
                (void)Det_ReportError(RBA_IOSIGIFADAPT_MODULE_ID,
                                      RBA_IOSIGIFADAPT_INSTANCE_ID,
                                      RBA_IOSIGIFADAPT_SERVICE_ID_STM_CY150MEM_SET,
                                      RBA_IOSIGIFADAPT_E_CALLFAILED);
#endif
                valReturn_u16 = RBA_IOSIGIFADAPT_CY150_MEMSET_NOTSUCCESS;
            }
        }
        break;
        //If passed signals is none of the above existing signal then set write was not successful
        default:
        {
            valReturn_u16 = RBA_IOSIGIFADAPT_CY150_MEMSET_NOTSUCCESS;
        }
        break;

    }// end of switch

    return ( valReturn_u16 );

}

/*
 **********************************************************************************************************************
 * \brief   rba_IoSigIfAdapt_Cy150_MemRegSet - Set the new value to memory register of rba_IoExtCy150
 *
 * \param   memSetRegValue_u16,   new value to be set into register bits
 *
 * \return  uint16 RBA_IOSIGIFADAPT_CY150_MEMREG_SET_SUCCESS    : Setting new value into register was successful
 *                 RBA_IOSIGIFADAPT_CY150_MEMREG_SET_NOTSUCCESS: Setting new value into register was not successful
 **********************************************************************************************************************
 */
FUNC(uint16, RBA_IOSIGIFADAPT_CODE) rba_IoSigIfAdapt_Cy150_MemRegSet(rba_IoExtCy150_tu16 memSetRegValue_u16)
{
    uint16 valReturn_u16 =RBA_IOSIGIFADAPT_CY150_MEMREG_SET_NOTSUCCESS;

    if ( E_OK == rba_IoExtCy150_MemRegSet(memSetRegValue_u16 ) )
    {
        valReturn_u16 = RBA_IOSIGIFADAPT_CY150_MEMREG_SET_SUCCESS;
    }
    else
    {
#if (RBA_IOSIGIFADAPT_STM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(RBA_IOSIGIFADAPT_MODULE_ID,
                              RBA_IOSIGIFADAPT_INSTANCE_ID,
                              RBA_IOSIGIFADAPT_SERVICE_ID_STM_CY150MEM_SET,
                              RBA_IOSIGIFADAPT_E_CALLFAILED);
#endif
        valReturn_u16 = RBA_IOSIGIFADAPT_CY150_MEMREG_SET_NOTSUCCESS;
    }

    return ( valReturn_u16 );

}

/*
 **********************************************************************************************************************
 * \brief   rba_IoSigIfAdapt_Cy150_MemRegGet - Will read the memory register value from the rba_IoExtCy150
 *
 * \param   memGetRegValue_u16,   will return actual value from memory register of rba_IoExtCy150
 *
 * \return  uint16 RBA_IOSIGIFADAPT_CY150_MEMREG_GET_SUCCESS    : Reading the value from register was successful
 *                  RBA_IOSIGIFADAPT_CY150_MEMREG_GET_NOTSUCCESS: Reading the value from register was not successful
 **********************************************************************************************************************
 */
FUNC(uint16, RBA_IOSIGIFADAPT_CODE) rba_IoSigIfAdapt_Cy150_MemRegGet(void)
{
    uint16 valReturn_u16 =RBA_IOSIGIFADAPT_CY150_MEMREG_GET_NOTSUCCESS;
    rba_IoExtCy150_tu16 memGetRegValue_pu16;

    if ( E_OK == rba_IoExtCy150_MemRegGet(&memGetRegValue_pu16 ) )
    {
        valReturn_u16 = memGetRegValue_pu16;
    }
    else
    {
#if (RBA_IOSIGIFADAPT_STM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(RBA_IOSIGIFADAPT_MODULE_ID,
                              RBA_IOSIGIFADAPT_INSTANCE_ID,
                              RBA_IOSIGIFADAPT_SERVICE_ID_STM_CY150MEM_GET,
                              RBA_IOSIGIFADAPT_E_CALLFAILED);
#endif
        valReturn_u16 = RBA_IOSIGIFADAPT_CY150_MEMREG_GET_NOTSUCCESS;
    }

    return ( valReturn_u16 );

}
#endif/* #if (RBA_IOSIGIFADAPT_CY150_MEMAPI_ACTIVE == STD_ON) */

#if(RBA_IOSIGIFADAPT_IODIAGPS_API_ACTIVE==STD_ON)

#if(RBA_IOSIGIFADAPT_STM_PS1_CONFIGURED==STD_ON)

/*
 **********************************************************************************************************************
 * \brief rba_IoSigIfAdapt_Stm_GetErrorInfoPwrStg1 Will provide error information related powerstage1
 *  which includes SCB,SCG,OL,OT errors
 * \param   void
 * \return  uint16      Error code as shown below
 * ====================================================================================================================
 *
 *                updated since last call
 *                |
 *                |
 *                |
 *                |
 *                |
 *                |               open load
 *                |               | overtemperatur
 *                |               | | short circuit to ground
 *                |               | | | short circuit to battery
 *                |               | | | |
 *                |               | | | | openload
 *                |               | | | | | overtemperature
 *                |               | | | | | | short circuit to ground
 *                |               | | | | | | | short circuit to battery
 *                |               | | | | | | | |
 *                V               V V V V V V V V
 *               +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 *  valReturn:   |N|0|0|0|0|0|0|0| | | | | | | | | valReturn
 *               +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 *               |       |       |       |       |
 *
 * ====================================================================================================================
 *
 * \\param           -
 * \\return          uint16          bit coded error information
 * \\retval                          bit0 : short circuit to battery (low side switch1)
 * \\retval                          bit1 : short circuit to ground  (low side switch1)
 * \\retval                          bit2 : overtemperature          (low side switch1)
 * \\retval                          bit3 : open load                (low side switch1)
 * \\retval                          bit15: updated since last call  (new flag)
 *
 **********************************************************************************************************************
 */
FUNC(uint16, RBA_IOSIGIFADAPT_CODE) rba_IoSigIfAdapt_Stm_GetErrorInfoPwrStg1( void )
{

    uint32 errorInfoPs1_u32=0;
    uint16 valReturn_u16 = 0;

    if( (E_OK == rba_IoDiagPs_ExeElecDiag( rba_IoSigIfAdapt_Stm_Ps1,RBA_IODIAGPS_SIGTYPE_DIO,&errorInfoPs1_u32 )))
    {
        /* Set bits for powerstage 1 */
        /* Short to battery                   */
        if ( Bfx_TstBitMask_u32u32_u8(errorInfoPs1_u32, STMHAL_ERRINFO_SCB_CONVERT_MSK) )
        {
            valReturn_u16 |= STMHAL_ERRINFO_SCB_PS1_MSK;
        }
        /* Short to ground                    */
        if ( Bfx_TstBitMask_u32u32_u8(errorInfoPs1_u32, STMHAL_ERRINFO_SCG_CONVERT_MSK) )
        {
            valReturn_u16 |= STMHAL_ERRINFO_SCG_PS1_MSK;
        }
        /* Overtemperature                    */
        if ( Bfx_TstBitMask_u32u32_u8(errorInfoPs1_u32, STMHAL_ERRINFO_OT_CONVERT_MSK) )
        {
            valReturn_u16 |= STMHAL_ERRINFO_OT_PS1_MSK;
        }
        /* Open load                          */
        if ( Bfx_TstBitMask_u32u32_u8(errorInfoPs1_u32, STMHAL_ERRINFO_OL_CONVERT_MSK) )
        {
            valReturn_u16 |= STMHAL_ERRINFO_OL_PS1_MSK;
        }
        /* Set new flag that powerstage has new error information */
        if ( (errorInfoPs1_u32  & STMHAL_ERRINFO_NEW_CONVERT_MSK) != 0u )
        {
            valReturn_u16 |= STMHAL_ERRINFO_NEW_MSK;
        }
    }
    else
    {
#if (RBA_IOSIGIFADAPT_STM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(RBA_IOSIGIFADAPT_MODULE_ID,
                              RBA_IOSIGIFADAPT_INSTANCE_ID,
                              RBA_IOSIGIFADAPT_SERVICE_ID_STM_GETERRORINFO,
                              RBA_IOSIGIFADAPT_E_CALLFAILED);
#endif
        valReturn_u16 = 0;
    }

    return( valReturn_u16 );
}
#endif//#if(RBA_IOSIGIFADAPT_STM_PS1_CONFIGURED==STD_ON)


#if(RBA_IOSIGIFADAPT_STM_PS2_CONFIGURED==STD_ON)

/*
 **********************************************************************************************************************
 * \brief rba_IoSigIfAdapt_Stm_GetErrorInfoPwrStg2 Will provide error information related powerstage2
 *  which includes SCB,SCG,OL,OT errors
 * \param   void
 * \return  uint16      Error code as shown below
 * ====================================================================================================================
 *
 *                updated since last call
 *                |
 *                |
 *                |
 *                |
 *                |
 *                |               open load
 *                |               | overtemperatur
 *                |               | | short circuit to ground
 *                |               | | | short circuit to battery
 *                |               | | | |
 *                |               | | | | openload
 *                |               | | | | | overtemperature
 *                |               | | | | | | short circuit to ground
 *                |               | | | | | | | short circuit to battery
 *                |               | | | | | | | |
 *                V               V V V V V V V V
 *               +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 *  valReturn:   |N|0|0|0|0|0|0|0| | | | | | | | | valReturn
 *               +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 *               |       |       |       |       |
 *
 * ====================================================================================================================
 *
 * \\param           -
 * \\return          uint16          bit coded error information
 * \\retval                          bit4 : short circuit to battery (low side switch2)
 * \\retval                          bit5 : short circuit to ground  (low side switch2)
 * \\retval                          bit6 : overtemperature          (low side switch2)
 * \\retval                          bit7 : open load                (low side switch2)
 * \\retval                          bit15: updated since last call  (new flag)
 *
 **********************************************************************************************************************
 */
FUNC(uint16, RBA_IOSIGIFADAPT_CODE) rba_IoSigIfAdapt_Stm_GetErrorInfoPwrStg2( void )
{

    uint32 errorInfoPs2_u32=0;
    uint16 valReturn_u16 = 0;

    if( (E_OK == rba_IoDiagPs_ExeElecDiag( rba_IoSigIfAdapt_Stm_Ps2,RBA_IODIAGPS_SIGTYPE_DIO,&errorInfoPs2_u32 )))
    {
        /* Set bits for powerstage 2 */
        /* Short to battery                   */
        if ( Bfx_TstBitMask_u32u32_u8(errorInfoPs2_u32, STMHAL_ERRINFO_SCB_CONVERT_MSK) )
        {
            valReturn_u16 |= STMHAL_ERRINFO_SCB_PS2_MSK;
        }
        /* Short to ground                    */
        if ( Bfx_TstBitMask_u32u32_u8(errorInfoPs2_u32, STMHAL_ERRINFO_SCG_CONVERT_MSK) )
        {
            valReturn_u16 |= STMHAL_ERRINFO_SCG_PS2_MSK;
        }
        /* Overtemperature                    */
        if ( Bfx_TstBitMask_u32u32_u8(errorInfoPs2_u32, STMHAL_ERRINFO_OT_CONVERT_MSK) )
        {
            valReturn_u16 |= STMHAL_ERRINFO_OT_PS2_MSK;
        }
        /* Open load                          */
        if ( Bfx_TstBitMask_u32u32_u8(errorInfoPs2_u32, STMHAL_ERRINFO_OL_CONVERT_MSK) )
        {
            valReturn_u16 |= STMHAL_ERRINFO_OL_PS2_MSK;
        }
        /* Set new flag that powerstage has new error information */
        if ( (errorInfoPs2_u32  & STMHAL_ERRINFO_NEW_CONVERT_MSK) != 0u )
        {
            valReturn_u16 |= STMHAL_ERRINFO_NEW_MSK;
        }
    }
    else
    {
#if (RBA_IOSIGIFADAPT_STM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(RBA_IOSIGIFADAPT_MODULE_ID,
                              RBA_IOSIGIFADAPT_INSTANCE_ID,
                              RBA_IOSIGIFADAPT_SERVICE_ID_STM_GETERRORINFO,
                              RBA_IOSIGIFADAPT_E_CALLFAILED);
#endif
        valReturn_u16 = 0;
    }

    return( valReturn_u16 );
}
#endif//#if(RBA_IOSIGIFADAPT_STM_PS2_CONFIGURED==STD_ON)




#if((RBA_IOSIGIFADAPT_STM_PS1_CONFIGURED==STD_ON)||(RBA_IOSIGIFADAPT_STM_PS2_CONFIGURED==STD_ON))
/*
 **********************************************************************************************************************
 * \brief rba_IoSigIfAdapt_Stm_GetErrorInfoPwrStg Will provide error information related powerstage
 *  which includes SCB,SCG,OL,OT errors
 * \param   void
 * \return  uint16      Error code as shown below
 * ====================================================================================================================
 *
 *                updated since last call
 *                |
 *                |
 *                |
 *                |
 *                |
 *                |               open load
 *                |               | overtemperatur
 *                |               | | short circuit to ground
 *                |               | | | short circuit to battery
 *                |               | | | |
 *                |               | | | | openload
 *                |               | | | | | overtemperature
 *                |               | | | | | | short circuit to ground
 *                |               | | | | | | | short circuit to battery
 *                |               | | | | | | | |
 *                V               V V V V V V V V
 *               +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 *  valReturn:   |N|0|0|0|0|0|0|0| | | | | | | | | valReturn
 *               +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 *               |       |       |       |       |
 *
 * ====================================================================================================================
 *
 * \\param           -
 * \\return          uint16          bit coded error information
 * \\retval                          bit0 : short circuit to battery (low side switch1)
 * \\retval                          bit1 : short circuit to ground  (low side switch1)
 * \\retval                          bit2 : overtemperature          (low side switch1)
 * \\retval                          bit3 : open load                (low side switch1)
 * \\retval                          bit4 : short circuit to battery (low side switch2)
 * \\retval                          bit5 : short circuit to ground  (low side switch2)
 * \\retval                          bit6 : overtemperature          (low side switch2)
 * \\retval                          bit7 : open load                (low side switch2)
 * \\retval                          bit15: updated since last call  (new flag)
 *
 **********************************************************************************************************************
 */
FUNC(uint16, RBA_IOSIGIFADAPT_CODE) rba_IoSigIfAdapt_Stm_GetErrorInfo( void )
{
    uint32 errorInfoPs1_u32=0;
    uint32 errorInfoPs2_u32=0;

    Std_ReturnType varStdRet1_uo = 0;
    Std_ReturnType varStdRet2_uo = 0;

    uint16 valReturn_u16 = 0;

#if(RBA_IOSIGIFADAPT_STM_PS1_CONFIGURED==STD_ON)
    varStdRet1_uo = rba_IoDiagPs_ExeElecDiag( rba_IoSigIfAdapt_Stm_Ps1,RBA_IODIAGPS_SIGTYPE_DIO,&errorInfoPs1_u32 );
#endif//#if(RBA_IOSIGIFADAPT_STM_PS1_CONFIGURED==STD_ON)


#if(RBA_IOSIGIFADAPT_STM_PS2_CONFIGURED==STD_ON)
    varStdRet2_uo = rba_IoDiagPs_ExeElecDiag( rba_IoSigIfAdapt_Stm_Ps2,RBA_IODIAGPS_SIGTYPE_DIO,&errorInfoPs2_u32 );
#endif//#if(RBA_IOSIGIFADAPT_STM_PS2_CONFIGURED==STD_ON)


    if( (E_OK == varStdRet1_uo) || (E_OK == varStdRet2_uo) )
    {
        /* Set bits for powerstage 1 */
        /* Short to battery                   */
        if ( Bfx_TstBitMask_u32u32_u8(errorInfoPs1_u32, STMHAL_ERRINFO_SCB_CONVERT_MSK) )
        {
            valReturn_u16 |= STMHAL_ERRINFO_SCB_PS1_MSK;
        }
        /* Short to ground                    */
        if ( Bfx_TstBitMask_u32u32_u8(errorInfoPs1_u32, STMHAL_ERRINFO_SCG_CONVERT_MSK) )
        {
            valReturn_u16 |= STMHAL_ERRINFO_SCG_PS1_MSK;
        }
        /* Overtemperature                    */
        if ( Bfx_TstBitMask_u32u32_u8(errorInfoPs1_u32, STMHAL_ERRINFO_OT_CONVERT_MSK) )
        {
            valReturn_u16 |= STMHAL_ERRINFO_OT_PS1_MSK;
        }
        /* Open load                          */
        if ( Bfx_TstBitMask_u32u32_u8(errorInfoPs1_u32, STMHAL_ERRINFO_OL_CONVERT_MSK) )
        {
            valReturn_u16 |= STMHAL_ERRINFO_OL_PS1_MSK;
        }
        /* Set bits for powerstage 2 */
        /* Short to battery                   */
        if ( Bfx_TstBitMask_u32u32_u8(errorInfoPs2_u32, STMHAL_ERRINFO_SCB_CONVERT_MSK) )
        {
            valReturn_u16 |= STMHAL_ERRINFO_SCB_PS2_MSK;
        }
        /* Short to ground                    */
        if ( Bfx_TstBitMask_u32u32_u8(errorInfoPs2_u32, STMHAL_ERRINFO_SCG_CONVERT_MSK) )
        {
            valReturn_u16 |= STMHAL_ERRINFO_SCG_PS2_MSK;
        }
        /* Overtemperature                    */
        if ( Bfx_TstBitMask_u32u32_u8(errorInfoPs2_u32, STMHAL_ERRINFO_OT_CONVERT_MSK) )
        {
            valReturn_u16 |= STMHAL_ERRINFO_OT_PS2_MSK;
        }
        /* Open load                          */
        if ( Bfx_TstBitMask_u32u32_u8(errorInfoPs2_u32, STMHAL_ERRINFO_OL_CONVERT_MSK) )
        {
            valReturn_u16 |= STMHAL_ERRINFO_OL_PS2_MSK;
        }

        /* Set new flag if at least one powerstage has new error information */
        if ( ((errorInfoPs1_u32 | errorInfoPs2_u32) & STMHAL_ERRINFO_NEW_CONVERT_MSK) != 0u )
        {
            valReturn_u16 |= STMHAL_ERRINFO_NEW_MSK;
        }
    }
    else
    {
#if (RBA_IOSIGIFADAPT_STM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(RBA_IOSIGIFADAPT_MODULE_ID,
                              RBA_IOSIGIFADAPT_INSTANCE_ID,
                              RBA_IOSIGIFADAPT_SERVICE_ID_STM_GETERRORINFO,
                              RBA_IOSIGIFADAPT_E_CALLFAILED);
#endif
        valReturn_u16 = 0;
    }

    return( valReturn_u16 );
}
#endif//#if((RBA_IOSIGIFADAPT_STM_PS1_CONFIGURED==STD_ON)||(RBA_IOSIGIFADAPT_STM_PS2_CONFIGURED==STD_ON))
#endif//#if(RBA_IOSIGIFADAPT_IODIAGPS_API_ACTIVE==STD_ON)


#define  RBA_IOSIGIFADAPT_STOP_SEC_CODE
#include RBA_IOSIGIFADAPT_MEMMAP_H


# endif /* #if (RBA_IOSIGIFADAPT_STM_CFG_MODULE_ACTIVE == STD_ON) */
