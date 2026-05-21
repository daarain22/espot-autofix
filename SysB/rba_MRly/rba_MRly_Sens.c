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


/**
 * \rba_comp rba_MRly_Sens
 * \ingroup rba_MRly
 * \brief Detection of actual main relay state
 * The main relay state is measured and simulated.
 *  @{
 */

/*
***************************************************************************************************
* Includes
***************************************************************************************************
*/


#include "rba_MRly.h"

#include "rba_MRly_Prv.h"
#include "rba_MRly_Cfg_SchM.h"
#include "rba_MRly_PBcfg.h"

#ifdef RBA_MRLY_CFG_DEV_ERROR_DETECT
#include "Det.h"

// error ids
    #define RBA_MRLY_DET_ERROR_STATE_INVALID           (0)    /// state not defined

#endif


#define RBA_MRLY_START_SEC_VAR_INIT_UNSPECIFIED
#include RBA_MRLY_MEMMAP_H

/* Return value of main relay state */
static VAR(rba_MRly_Sens_States_ten, AUTOMATIC) rba_MRly_Sens_en = rba_MRly_Sens_IsOpen_e ;


#define RBA_MRLY_STOP_SEC_VAR_INIT_UNSPECIFIED
#include RBA_MRLY_MEMMAP_H


/*
***************************************************************************************************
* Functions
***************************************************************************************************
*/


#define RBA_MRLY_START_SEC_CODE
#include RBA_MRLY_MEMMAP_H


FUNC(void, AUTOMATIC) rba_MRly_Sens_Proc_10ms(void)
{

    rba_MRly_Sens_Cfg_DetecBehaviour_ten rba_MRly_Sens_DetectBehaviourTemp = rba_MRly_Pbcfg_Get_Sens_DetectBehaviour();

    rba_MRly_Sens_States_ten currentState = rba_MRly_Sens_IsOpen_e;

    /* return simulated main relay state */
    if (rba_MRly_Sens_DetectBehaviourTemp == rba_MRly_Sens_Cfg_Simulated_e)
    {
        currentState = rba_MRly_Sens_Simd_Get();
    }
    /* return always on */
    else if (rba_MRly_Sens_DetectBehaviourTemp == rba_MRly_Sens_Cfg_AlwaysOn_e)
    {
        currentState = rba_MRly_Sens_IsClosed_e;
    }
    /* return measured state */
    else if (rba_MRly_Sens_DetectBehaviourTemp == rba_MRly_Sens_Cfg_Measured_e)
    {

        currentState = rba_MRly_Sens_Measd_Get();
    }
    else
    {
        #ifdef RBA_MRLY_CFG_DEV_ERROR_DETECT
            Det_ReportError(RBA_MRLY_MODULE_ID, RBA_MRLY_INSTANCE_ID, RBA_MRLY_SENS_PROC_SERVICE_ID,
                        RBA_MRLY_DET_ERROR_STATE_INVALID);
        #endif
    }


    SchM_Enter_rba_MRly_Sens();
    rba_MRly_Sens_en = currentState;
    SchM_Exit_rba_MRly_Sens();

}


/*
***************************************************************************************************
* APIs
***************************************************************************************************
*/


/**
 * @brief Main relay actual state
 * @return Main relay actual state
 *
 * Depending on configuration the actual main relay state is measured or simulated.
 * This interfaces shall be used from external components to get the main relay actual state.
 * Configuration of rba_MRly_Sens_DetectBehaviour determines which interfaces is mapped to rba_MRly_Sens_Get()
 * Refer to rba_MRly_Sens_Simd_Get or to rba_MRly_Sens_Measd_Get() for further details
 *
 * \rba_example
 * @code
 * #include "rba_MRly.h"

 *
 * void main(void)
 * {
 *      switch (rba_MRly_Sens_Get())
 *      {
 *          case rba_MRly_Sens_IsOpen_e:
 *          // Main relay is open
 *          break;
 *
 *          case rba_MRly_Sens_IsClosed_e:
 *          // Main relay is closed
 *          break;
 *
 *          case rba_MRly_Sens_IsClosing_e:
 *          case rba_MRly_Sens_IsOpening_e:
 *          // Main relay state is undefined (transition phase)
 *          break;
 *      }
 * }
 * @endcode
 *
 */
FUNC(rba_MRly_Sens_States_ten, AUTOMATIC) rba_MRly_Sens_Get(void)
{

    rba_MRly_Sens_States_ten currentState;

    SchM_Enter_rba_MRly_Sens();
    currentState = rba_MRly_Sens_en;
    SchM_Exit_rba_MRly_Sens();

    return currentState;

}


#define RBA_MRLY_STOP_SEC_CODE
#include RBA_MRLY_MEMMAP_H

//! @}

 /*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/

