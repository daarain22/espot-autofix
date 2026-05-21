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
 * @file rba_MRly_Types.h
 * @brief Common types for main relay
 */

#ifndef RBA_MRLY_TYPES_H_
#define RBA_MRLY_TYPES_H_

/*
 ***********************************************************************************************************************
 * Includes
 ***********************************************************************************************************************
 */


#include "Std_Types.h"

/*
 ***********************************************************************************************************************
 * Typedefs (for PostBuild configuration)
 ***********************************************************************************************************************
 */

/***
 * @brief Typedef representing rba_MRly_Ctrl_SwitchBehaviour
 * If rba_MRly_Ctrl_SwitchBehaviour is configured to "AlwaysOn":\n
 * The main relay will be closed until ShutDown is active. Normally this is the right configuration
 * for non permanently supplied systems (Terminal 87 is connected to UB of CY32X).\n
 * If rba_MRly_Ctrl_SwitchBehaviour is configured to "CallOut":\n
 * The main relay state depends on the callouts rba_MRly_Ctrl_Ini(), rba_MRly_Ctrl_Close()
 * and rba_MRly_Ctrl_Open(). Normally this is the right configuration for permanently supplied
 * systems (Terminal 30 is connected to UB of CY32X) or if a emergency switch off possibility is required. *
 */
typedef enum
{
    rba_MRly_Ctrl_Cfg_AlwaysOn_e = 0,               //!< Main relay is always closed (NPSS)
    rba_MRly_Ctrl_Cfg_CallOut_e = 1,                //!< Main relay state depends on callouts (PSS)
    rba_MRly_Ctrl_Cfg_OpenInWait_e = 2,             //!< Main realy will be opened in WAIT while proceeding to shutdown
    rba_MRly_Ctrl_Cfg_OpenInPrepareShutdown_e = 3   //!< Main realy will be opened in PREPARE_SHUTDOWN while proceeding to shutdown

} rba_MRly_Ctrl_Cfg_SwitchBehaviour_ten;

/***
 * @brief Typedef representing rba_MRly_SensBehaviour
 *
 * The main relay state is measured (rba_MRly_Sens_GetMeasd) and simulated
 * (rba_MRly_SensSimd). Depending on this configuration the main relay actual
 * state (rba_MRly_Sens_Get) is derived from simulated or from measured state.
 */
typedef enum
{
    rba_MRly_Sens_Cfg_AlwaysOn_e  = 0,          //!< Main relay state is always on (NPSS)
    rba_MRly_Sens_Cfg_Simulated_e,              //!< Main relay state is simulated (MED17 PSS)
    rba_MRly_Sens_Cfg_Measured_e                //!< Main relay state is measured (EDCD17 PSS)

} rba_MRly_Sens_Cfg_DetecBehaviour_ten;

/***
 * @brief Typedef representing rba_MRly_DiagStk behaviour
 * Sticky diagnosis of main relay can be:
 * - disabled
 * - performed in In ShutDown
 * - performed in UpPhase (Once per driving cycle)
 * Dependencies:
 * If diagnosis is performed in ShutDown non permanently supplied system layout is required.
 * If diagnosis is performed in UpPhase a valid battery voltage must be provided for rba_MRly_Sens_Measd
 */
typedef enum
{
    rba_MRly_Diag_Cfg_Stk_Disabled_e  = 0,       //!< Main relay sticky diagnosis is off
    rba_MRly_Diag_Cfg_Stk_ShutDown_e,            //!< Main relay sticky diagnosis performed in shutdown
    rba_MRly_Diag_Cfg_Stk_UpPhase_e              //!< Main relay sticky diagnosis performed in UpPhase

} rba_MRly_Diag_Cfg_StkBehaviour_ten;

/***
 * @brief Structure for main relay post build configuration
 */
typedef struct
{
    rba_MRly_Ctrl_Cfg_SwitchBehaviour_ten  rba_MRly_Ctrl_Cfg_SwitchBehaviour_en;   //!< rba_MRly_Ctrl_SwitchBehaviour
    rba_MRly_Sens_Cfg_DetecBehaviour_ten   rba_MRly_Sens_Cfg_DetecBehaviour_en;    //!< rba_MRly_Sens_DetectBehaviour
    rba_MRly_Diag_Cfg_StkBehaviour_ten     rba_MRly_Diag_Cfg_StkBehaviour_en;      //!< rba_MRly_Diag_StkBehaviour
} rba_MRly_ConfigType;

#endif /* RBA_MRLY_TYPES_H_ */

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/

/*<RBHead>
 ***********************************************************************************************************************
 * End of header file: $Name______:$
 ***********************************************************************************************************************
</RBHead>*/


