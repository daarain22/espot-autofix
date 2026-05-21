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
 * \rba_comp rba_T15
 * \ingroup SysB
 * \brief Scheduling of Terminal 15
 *  @{
 */

#include "rba_T15.h"
#include "SchM_rba_T15.h"               /* rba_T15_MainFunction */


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Functions
 ***************************************************************************************************
 */

#define RBA_T15_START_SEC_CODE
#include "rba_T15_Cfg_MemMap.h"

/**
 * @brief Initialization of rba_T15
 * @ingroup grp_Proc_Init
 *
 * Task must be calculated in BSW initialization (EcuM_DriverInitOne). Must be called after the initialization of components which provide terminal 15 signals (e.g. Cy327)
 *
 */
FUNC(void, AUTOMATIC) rba_T15_Init(void)
{
    rba_T15_Signal_Init();
    rba_T15_Diag_Init();
}

/**
 * @brief Cyclical process of rba_T15
 * @ingroup grp_Proc_Cycl
 *
 * Task must be scheduled every 10ms. Must be called after the initialization of components which provide terminal 15 signals (e.g. Cy327)
 *
 */
FUNC(void, AUTOMATIC) rba_T15_MainFunction(void)
{
    rba_T15_Signal_MainFunction();
    rba_T15_Diag_MainFunction();
}

#define RBA_T15_STOP_SEC_CODE
#include "rba_T15_Cfg_MemMap.h"

//! @}

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/


