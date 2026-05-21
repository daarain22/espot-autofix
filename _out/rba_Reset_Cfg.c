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
 ***************************************************************************************************
 * \moduledescription
 *                 rba_reset_cfg.c - automatically generated configuration file for RESET.
 *
 * \scope          CONF
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "rba_Reset.h"
#include "rba_Reset_Prv.h"

/*
 ***************************************************************************************************
 * Variables and Constants
 ***************************************************************************************************
 */


/**
 tables for reset configurations 
*/

#define RBA_RESET_START_SEC_CONST_UNSPECIFIED
#include "rba_Reset_MemMap.h" 
/**
 HW reset configuration 
*/
const uint8 rba_Reset_ConfHWRTable_acu8[20] =
{
    (uint8)((uint8)(0u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(0u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(0u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(0u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(0u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(0u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(0u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(0u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(0u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(0u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(0u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(0u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(0u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(0u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(0u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(0u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(0u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(0u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(0u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(0u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)) 
};

/**
 SB reset configuration 
*/
const uint8 rba_Reset_ConfSBTable_acu8[22] =
{
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_1<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_1<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_1<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_1<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_1<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_1<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_1<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_1<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_1<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_1<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_1<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_1<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_1<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_1<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_1<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_1<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_1<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_1<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_1<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_1<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_1<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_1<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)) 
};

/**
 CB reset configuration 
*/
const uint8 rba_Reset_ConfCBTable_acu8[1] =
{
 (uint8)((uint8)(0u<<7u) | (uint8)(0u<<5u) | (uint8)(0u))
};

/**
 ASW reset configuration 
*/
const uint8 rba_Reset_ConfASWTable_acu8[119] =
{
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_2<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(0u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_1<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_2<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_2<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_1<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_0<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_2<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_2<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_2<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_2<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_2<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_2<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_2<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_2<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_2<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_2<<5u))|(uint8)(RBA_SYC_POWERUNDERVOLTAGE_RSTID_RECOVERY_FAILED_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_2<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_2<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_2<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_2<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_2<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_2<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_2<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_2<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_2<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_2<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_2<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_2<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_2<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_2<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_2<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_2<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_2<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_2<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_2<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_2<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_2<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_2<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_2<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_2<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_2<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_2<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_2<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_2<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_2<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_2<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_2<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_2<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_2<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_2<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_2<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_2<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_2<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_2<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_2<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_2<<5u))|(uint8)(RBA_RESET_DEFAULT_LOOPCOND)) 
};

/**
 ASW softreset configuration 
*/
const uint8 rba_Reset_ConfASWSoftResetTable_acu8[4] =
{
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_2<<5u))|(uint8)(RBA_RESET_SOFTRST_NOLOOP)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_2<<5u))|(uint8)(RBA_RESET_SOFTRST_NOLOOP)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_2<<5u))|(uint8)(RBA_RESET_SOFTRST_NOLOOP)),
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_2<<5u))|(uint8)(RBA_RESET_SOFTRST_NOLOOP)) 
};

/**
 trap configuration 
*/
const uint8 rba_Reset_ConfTrapTable_acu8[1] =
{
    (uint8)((uint8)(1u<<7u)|(uint8)(((uint8)RBA_RESET_DEM_2<<5u))|(uint8)(RBA_RESET_SPEC_LOOPCOND))
};

/**
table of different loopconditions
*/
const rba_Reset_LoopCond_tst rba_Reset_LoopCondTable_cst[6] =
{
    {2000000,3},
    {0,4},
    {10000000,4},
    {1000000,8},
    {0,8},
    {0,8} 
};

/**
table of different callback functions
*/
void (* const rba_Reset_CallbackFctPtrTable_acpfct[1])(void) =
{
    NULL_PTR
};

/**
 configuration tables
*/
const uint8 *const rba_Reset_ConfTables_acpcu8[6] =
{
    rba_Reset_ConfHWRTable_acu8,
    rba_Reset_ConfSBTable_acu8,
    rba_Reset_ConfCBTable_acu8,
    rba_Reset_ConfASWTable_acu8,
    rba_Reset_ConfASWSoftResetTable_acu8,
    rba_Reset_ConfTrapTable_acu8
};



/**
 Reset configuration for ASW
*/
const rba_Reset_Conf_tst rba_Reset_Conf_cst =
{
    rba_Reset_CallbackFctPtrTable_acpfct,
    rba_Reset_ConfTables_acpcu8,
    rba_Reset_LoopCondTable_cst
};


#define RBA_RESET_STOP_SEC_CONST_UNSPECIFIED
#include "rba_Reset_MemMap.h" 

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/
