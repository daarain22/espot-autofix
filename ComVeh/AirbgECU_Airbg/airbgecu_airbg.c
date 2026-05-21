/*<RBHead>
 ************************************************************************* 
 *                                                                       * 
 *                      ROBERT BOSCH GMBH                                * 
 *                          STUTTGART                                    * 
 *                                                                       * 
 *          Alle Rechte vorbehalten - All rights reserved                * 
 *                                                                       * 
 ************************************************************************* 
																		    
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
 * $Generated_:$ 
 ************************************************************************* 
 * 
 * $UniqueName:$ 
 * $Component_:$ 
 * 
 * 
 ************************************************************************* 
 * List Of Changes 
 * 
 * $History$ 
 * 
 ************************************************************************* 
 </RBHead>*/
/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
/* global types */
#include "common.h"
/* module interface */
#include "airbgecu_airbg_inf.h"
#include "airbgecu_airbg_priv.h"

/*
 **************************************************************************************************
 * Variables                                    -
 **************************************************************************************************
 */

__PRAGMA_USE__comcil__20ms__RAM__x32__START
static SrvX_DebounceState_t stDebFrmRx;           /* Airbg_bFrmRx message debounce structure */
__PRAGMA_USE__comcil__20ms__RAM__x32__END

/**
 **************************************************************************************************
 * AirbgECU_Airbg_Proc_Ini.
 *
 * Initialization process for AirbgECU_Airbg function.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso SrvX_DebounceInit, initValueRAM
 **************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__LowSpeed__START
void AirbgECU_Airbg_Proc_Ini(void)
{
    /* initialize old value and timer of stAirbgFrmRx structure to zero */
    SrvX_DebounceInit(&stDebFrmRx, 0, 0);
    /* initialize Airbag_1 or Airbag_01 receive frame status message */
    initValueRAM(0,  &Airbg_bFrmRx);
}
__PRAGMA_USE__CODE__comcil__LowSpeed__END
/**
 ***************************************************************************************************
 * AirbgECU_Airbg_Proc
 *
 * This is a 20msec process, which updates the ASW message Airbg_bFrmRx whether frame Airbg_1 or
 * Airbg_01 is received from AirbgECU independent from activation-deactivation of the frames.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso ComCIL_GetFrmEna, ComCIL_IsFrmReceived, SrvX_DebounceSetparam, SrvX_Debounce
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START
void AirbgECU_Airbg_Proc(void)
{
    SrvX_DebounceParam_t DebParam;               /* Debounce parameter structure for High-Low
                                                    and Low-High transition resp. in 10ms */
    uint8 bFrmRx;        /* local variable for Airbag_1 or Airbag_01 received information */

    /* init debounce parameter for Airbg_bFrmRx message: H-L=40 ms and L-H=40 ms */
    SrvX_DebounceSetparam(&DebParam, HIGHLOW_TO, LOWHIGH_TO);

    /* Check whether Airbg_1 or Airbg_01 frame is received independent from enabling */
    if (ComCIL_IsFrmReceived(COM_RXFRM_AIRBG1_BP) || ComCIL_IsFrmReceived(COM_RXFRM_AIRBG01_BP))
    {
        /* Set status for received message to true */
        bFrmRx = 1;
    }
    else
    {
        bFrmRx = 0;
    }

    Airbg_bFrmRx = SrvX_Debounce(bFrmRx, &stDebFrmRx, &DebParam, DT);
}
__PRAGMA_USE__CODE__comcil__NormalSpeed__END
