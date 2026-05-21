 
/*<BASDKey>
 **********************************************************************************************************************
*
* COPYRIGHT RESERVED, 2011 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\rba_Trcv$
* $Class_____:XPT$
* $Name______:rba_Trcv_comment$
* $Variant___:AR40.18.0.1$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

/*<VersionHead>
 * This Configuration File is generated using versions (automatically filled in) as listed below.
 *
 * $Generator__: B_BSW_AR40.18.0.0           Module Package Version
 * $Editor_____: ECU.WorX_2015.1.1             Tool Version
 * $Model______: 2.3.0.4              ECU Parameter Definition Version
 *

 </VersionHead>*/

/**
 ***************************************************************************************************
 * \moduledescription
 *                      rba_Tcv rba_Trcv Auto generated configuration header file
 *
 * \scope               CONF
 ***************************************************************************************************
 */

#ifndef RBA_TRCV_CFG_H_
# define RBA_TRCV_CFG_H_

/*
 ***************************************************************************************************
 * Protected  Includes
 ***************************************************************************************************
 */
#include "ComStack_Types.h"
#include "Can_GeneralTypes.h"
#include "Dio.h"

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

#define RBA_TRCV_PRV_GEN_MAJOR_VERSION          18
#define RBA_TRCV_PRV_GEN_MINOR_VERSION          0
#define RBA_TRCV_PRV_GEN_PATCH_VERSION          0

#define RBA_TRCV_CFG_CONFIGURED
#define RBA_TRCV_FR_USED   STD_OFF
#define RBA_TRCV_CAN_USED  STD_ON
#define RBA_TRCV_LIN_USED  STD_OFF

#define RBA_TRCV_VARIANT    RBA_TRCV_VARIANT_PRECOMPILE    // Tool does not support Postbuild

#define RBA_TRCV_BUSTYPE_CAN    0

/* suj1si to do: remove next line and add real index */
#define trcv_idx (0)

#define RBA_TRCV_CANTRCV_CY327    0
#define RBA_TRCV_CANTRCV_TJA1042    1
#define RBA_TRCV_IDX_LIST RBA_TRCV_CANTRCV_CY327,RBA_TRCV_CANTRCV_TJA1042


#define RBA_TRCV_CFG_NUMBER_OF_TRCV     2u
#define RBA_TRCV_CFG_NUMBER_OF_CANTRCV  2u
#define RBA_TRCV_CFG_NUMBER_OF_LINTRCV  0u
#define RBA_TRCV_CFG_NUMBER_OF_FRTRCV   0u
#define RBA_TRCV_CFG_NUMBER_OF_BUSTYPES 1u
#define RBA_TRCV_CFG_MODE_MAX           4u

/* Enable/disable DET */
#define RBA_TRCV_CFG_DET_ENABLE             STD_ON

/* Enable/disable WAKEUP SUPPORT */
#define RBA_TRCV_CFG_WAKEUP_BY_NODE_USED    STD_OFF

/* Enable/disable CLEAR_WUPREASON_API */
#define RBA_TRCV_CFG_CLEAR_WUPREASON_API_USED    STD_OFF

/* Enable/disable DEM */
#define RBA_TRCV_CFG_DEM_ENABLED            STD_OFF

/* Enable/disable Check in Init-Function */
#define RBA_TRCV_CFG_ERROR_CHECK_IN_INIT     STD_OFF

/* Enable/disable SPI functionality (internal usage) */
#define RBA_TRCV_CFG_SPI_USED               STD_OFF

#define RBA_TRCV_SPI_SEQ_MAX                0
#define RBA_TRCV_ERRORBITSTRUCT_USED        STD_OFF


/* Enable/disable DIO functionality (internal usage) */
#define RBA_TRCV_CFG_DIO_USED               STD_ON

#define RBA_TRCV_SETTRANSCEIVERMODE_FUNCTION_SWITCH_USED STD_OFF
#define RBA_TRCV_SETTRANSCEIVERMODE_FUNCTION_NR0_USED    STD_ON
#define RBA_TRCV_SETTRANSCEIVERMODE_FUNCTION_NR1_USED    STD_OFF

#define RBA_TRCV_GETTRANSCEIVERMODE_FUNCTION_SWITCH_USED STD_OFF
#define RBA_TRCV_GETTRANSCEIVERMODE_FUNCTION_NR0_USED    STD_ON
#define RBA_TRCV_GETTRANSCEIVERMODE_FUNCTION_NR1_USED    STD_OFF

#define RBA_TRCV_GETTRANSCEIVERERROR_USED                 STD_OFF
#define RBA_TRCV_GETTRANSCEIVERERROR_FUNCTION_SWITCH_USED STD_OFF
#define RBA_TRCV_GETTRANSCEIVERERROR_FUNCTION_NR0_USED    STD_OFF
#define RBA_TRCV_GETTRANSCEIVERERROR_FUNCTION_NR1_USED    STD_OFF

#define RBA_TRCV_CHECKWAKEUPBYTRANSCEIVER_FUNCTION_SWITCH_USED STD_ON
#define RBA_TRCV_CHECKWAKEUPBYTRANSCEIVER_FUNCTION_NR0_USED  STD_ON
#define RBA_TRCV_CHECKWAKEUPBYTRANSCEIVER_FUNCTION_NR1_USED  STD_ON

/* IF at one CanTrcv or LinTrcv or FrTrcv GetVersionInfo is used then rba_Trcv is used too.*/
#define RBA_TRCV_GET_VERSION_INFO STD_OFF

#define RBA_TRCV_CHANGE_MODE_FUNCTION1_USED              STD_ON
#define RBA_TRCV_CHANGE_MODE_FUNCTION2_USED              STD_OFF
#define RBA_TRCV_CHANGE_MODE_FUNCTION3_USED              STD_OFF
#define RBA_TRCV_CHANGE_MODE_FUNCTION4_USED              STD_OFF
#define RBA_TRCV_CHANGE_MODE_FUNCTION_ENTERCRITICAL_USED STD_OFF
#define RBA_TRCV_CHANGE_MODE_FUNCTION_LEAVECRITICAL_USED STD_OFF

/*
 ***************************************************************************************************
 * Configurable Function Prototypes
 ***************************************************************************************************
 */
extern FUNC (void, RBA_TRCV_CODE) rba_Trcv_SchM_Enter_CanTrcv_Resource(void);
extern FUNC (void, RBA_TRCV_CODE) rba_Trcv_SchM_Exit_CanTrcv_Resource(void);

#endif     // RBA_TRCV_CFG_H_

