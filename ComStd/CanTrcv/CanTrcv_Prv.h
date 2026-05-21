/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, 2012 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\CanTrcv$
 * $Class_____:H$
 * $Name______:CanTrcv_Prv$
 * $Variant___:AR40.18.0.3$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/


#ifndef CANTRCV_PRV_H_
# define CANTRCV_PRV_H_
/*
***************************************************************************************************
* Includes
***************************************************************************************************
*/
#include "CanTrcv.h"

#ifdef CANTRCV_CFG_CONFIGURED
#include "CanTrcv_Cfg_IntCode.h"

/*
***************************************************************************************************
* defines
***************************************************************************************************
*/

/* Expeted version of CanTrcv generated files */
# define CANTRCV_PRV_EXPECTED_GEN_MAJOR_VERSION    18
# define CANTRCV_PRV_EXPECTED_GEN_MINOR_VERSION    0


# define CANTRCV_TRCVTYPE_DEFAULT   0
# define CANTRCV_TRCVTYPE_TJA1145   1
# define CANTRCV_TRCVTYPE_CY327     2
# define CANTRCV_TRCVTYPE_CS9XX     3
# define CANTRCV_TRCVTYPE_CDD       4

/* MISRA RULE 19.7 VIOLATION: This macro makes code easier readable  */
//# define CANTRCV_PRV_PARAM_UNUSED(param)  ((void)(param))

#define CANTRCV_VARIANT_PRECOMPILE   1
#define CANTRCV_VARIANT_LINKTIME     2
#define CANTRCV_VARIANT_POSTBUILD    3



extern CONST(uint8, CANTRCV_CFG) CanTrcv_TrcvType[];
#if (CANTRCV_CFG_CS9XX_USED == STD_ON)
extern CONST(uint8, CANTRCV_CFG) CanTrcv_CddIdMapping_au8[];
#endif
extern CONST(CanTrcv_FctP_tst, RBA_TRCV_CFG)  CanTrcv_FctP_st[];
#if CANTRCV_CFG_SPI_USED == STD_ON
extern CONST(uint8, CANTRCV_CFG) CanTrcv_Cfg_SpiPos_au8[];
extern CONST(CanTrcv_Spi_tst, CANTRCV_CFG)    CanTrcv_SpiArray_ast[];
extern CONST(Spi_DataType,CANTRCV_CFG) CanTrcv_CfgSpiChannel_ao[];
extern CONST(CanTrcv_PnTrcv_tst, CANTRCV_CFG) CanTrcv_PnTrcv_st[];
#endif

#if (CANTRCV_VARIANT == CANTRCV_VARIANT_POSTBUILD)
extern CONST (CanTrcv_ConfigType, CANTRCV_CFG) CanTrcv_ConfigData_st[];
#endif


/*  Function Definations */
/***************************************************************************************************
*
*               CAN TRANSCEIVER DRIVER SPECIFIC FUNCTIONS
*
****************************************************************************************************
*/


#if CANTRCV_CFG_DIO_DEFAULT == STD_ON
FUNC (void,           CANTRCV_CODE) CanTrcv_Init_rba( uint8 Transceiver);
FUNC (Std_ReturnType, CANTRCV_CODE) CanTrcv_SetOpMode_rba( uint8 Transceiver,
                                        CanTrcv_TrcvModeType OpMode);
FUNC (Std_ReturnType, CANTRCV_CODE) CanTrcv_GetOpMode_rba( uint8 Transceiver,
                                        P2VAR(CanTrcv_TrcvModeType, AUTOMATIC, CANTRCV_APPL_DATA) OpMode );
FUNC (Std_ReturnType, CANTRCV_CODE) CanTrcv_GetBusWuReason_rba( uint8 Transceiver,
                                        P2VAR(CanTrcv_TrcvWakeupReasonType, AUTOMATIC, CANTRCV_APPL_DATA) reason);
FUNC (Std_ReturnType, CANTRCV_CODE) CanTrcv_SetWakeupMode_rba( uint8 Transceiver,
                                        CanTrcv_TrcvWakeupModeType TrcvWakeupMode);
FUNC (Std_ReturnType, CANTRCV_CODE) CanTrcv_CheckWakeup_rba( uint8 Transceiver);
#endif
#if CANTRCV_CFG_CS9XX_USED == STD_ON
FUNC (Std_ReturnType, CANTRCV_CODE) CanTrcv_SetOpMode_CS9xx( uint8 Transceiver,
                                        CanTrcv_TrcvModeType OpMode);
FUNC (Std_ReturnType, CANTRCV_CODE) CanTrcv_GetOpMode_CS9xx( uint8 Transceiver,
                                        P2VAR(CanTrcv_TrcvModeType, AUTOMATIC, CANTRCV_APPL_DATA) OpMode );
FUNC (Std_ReturnType, CANTRCV_CODE) CanTrcv_GetBusWuReason_CS9xx( uint8 Transceiver,
                                        P2VAR(CanTrcv_TrcvWakeupReasonType, AUTOMATIC, CANTRCV_APPL_DATA) reason);
FUNC (Std_ReturnType, CANTRCV_CODE) CanTrcv_SetWakeupMode_CS9xx( uint8 Transceiver,
                                        CanTrcv_TrcvWakeupModeType TrcvWakeupMode);
FUNC (Std_ReturnType, CANTRCV_CODE) CanTrcv_CheckWakeup_CS9xx( uint8 Transceiver);
#endif
#if CANTRCV_CFG_CY327_USED == STD_ON
FUNC (void,           CANTRCV_CODE) CanTrcv_Init_CY327( uint8 Transceiver);
FUNC (Std_ReturnType, CANTRCV_CODE) CanTrcv_SetOpMode_CY327( uint8 Transceiver,
                                        CanTrcv_TrcvModeType OpMode);
FUNC (Std_ReturnType, CANTRCV_CODE) CanTrcv_GetOpMode_CY327( uint8 Transceiver,
                                        P2VAR(CanTrcv_TrcvModeType, AUTOMATIC, CANTRCV_APPL_DATA) OpMode );
FUNC (Std_ReturnType, CANTRCV_CODE) CanTrcv_GetBusWuReason_CY327( uint8 Transceiver,
                                        P2VAR(CanTrcv_TrcvWakeupReasonType, AUTOMATIC, CANTRCV_APPL_DATA) reason);
FUNC (Std_ReturnType, CANTRCV_CODE) CanTrcv_SetWakeupMode_CY327( uint8 Transceiver,
                                        CanTrcv_TrcvWakeupModeType TrcvWakeupMode);
FUNC (Std_ReturnType, CANTRCV_CODE) CanTrcv_CheckWakeup_CY327( uint8 Transceiver);
#endif
#if CANTRCV_CFG_SPI_TJA1145_USED == STD_ON
FUNC (void,           CANTRCV_CODE) CanTrcv_Init_TJA1145( uint8 Transceiver);
FUNC (Std_ReturnType, CANTRCV_CODE) CanTrcv_SetOpMode_TJA1145( uint8 Transceiver,
                                        CanTrcv_TrcvModeType OpMode);
FUNC (Std_ReturnType, CANTRCV_CODE) CanTrcv_GetOpMode_TJA1145( uint8 Transceiver,
                                        P2VAR(CanTrcv_TrcvModeType, AUTOMATIC, CANTRCV_APPL_DATA) OpMode );
FUNC (Std_ReturnType, CANTRCV_CODE) CanTrcv_GetBusWuReason_TJA1145( uint8 Transceiver,
                                        P2VAR(CanTrcv_TrcvWakeupReasonType, AUTOMATIC, CANTRCV_APPL_DATA) reason);
FUNC (Std_ReturnType, CANTRCV_CODE) CanTrcv_SetWakeupMode_TJA1145( uint8 Transceiver,
                                        CanTrcv_TrcvWakeupModeType TrcvWakeupMode);
FUNC (Std_ReturnType, CANTRCV_CODE) CanTrcv_CheckWakeup_TJA1145( uint8 Transceiver);
#endif



#endif  // CANTRCV_CFG_CONFIGURED
#endif  /* CAN_TRCV_H_ */

/*<BASDKey>
 **********************************************************************************************************************
* $History___:
* 
* AR40.18.0.3; 0     18.09.2015 SUJ1SI
*   CSCRM00983749 [ComStd][CanTrcv] TJA1145 startup may not work correct
*   CSCRM00983727 [ComStd][CanTrcv][FrTrcv] Forwarding Errors due to SPI 
*   dependency by usage of NON-SPI Transceiver
* 
* AR40.18.0.1; 1     11.08.2015 SUJ1SI
*   update version
* 
* AR40.18.0.1; 0     27.07.2015 SUJ1SI
*   update space. No function change
* 
* AR40.18.0.0; 0     06.07.2015 SUJ1SI
*   update according CSCRM and review
* 
* AR40.17.1.2; 0     27.05.2015 SUJ1SI
*   
* 
* $
**********************************************************************************************************************
</BASDKey>*/
