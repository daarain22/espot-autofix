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
</RBHead>*/

#ifndef DIO_CFG_H
#define DIO_CFG_H

/*-------------------------------------------------------------------------------------------------------------------*
 * Macros
 *-------------------------------------------------------------------------------------------------------------------*/

/* General Configuration switches */
#define DIO_VERSION_INFO_API                                                             STD_ON
#define DIO_DEV_ERROR_DETECT                                                             STD_ON
#define DIO_MEDC17_LEGACY_HEADER                                                         STD_ON


/* Number of configured signals in all PostBuid configurations = PostBuild array length */
#define DIO_NUMBER_OF_SIGNALS                                                            17


/* Number of configured PortNames in all PostBuid configurations = PostBuild array length */
#define DIO_NUMBER_OF_PORTNAMES                                                          0


/* Number of configured PinPositions in all PostBuid configurations = PostBuild array length */
#define DIO_NUMBER_OF_PINPOS                                                             0


/* Dio ChannelId's */
#define DioConf_DioChannel_CRCMNSWT_I_D                                                  0
#define DioConf_DioChannel_ClthIntrLck_I_D                                               1
#define DioConf_DioChannel_Clth_I_D                                                      2
#define DioConf_DioChannel_DIR_ThrVlv_O_T_B1                                             3
#define DioConf_DioChannel_DIR_TrbCh_O_T_B1                                              4
#define DioConf_DioChannel_DIS_ThrVlv_O_T_B1                                             5
#define DioConf_DioChannel_DIS_TrbCh_O_T_B1                                              6
#define DioConf_DioChannel_EpmCaSI1_I_D                                                  7
#define DioConf_DioChannel_HEGO_adS2B1BiDirRi                                            8
#define DioConf_DioChannel_OilP2_I_D                                                     9
#define DioConf_DioChannel_PBCFG_0_1_Port1Pin0_Port1Pin1                                 10
#define DioConf_DioChannel_RST5_IN_DIO                                                   11
#define DioConf_DioChannel_SMU_ErrorPin                                                  12
#define DioConf_DioChannel_Stm_LockSignal                                                13
#define DioConf_DioChannel_Stm_StartSignal                                               14
#define DioConf_DioChannel_T50Rx_I_D                                                     15
#define DioConf_DioChannel_rba_IoExtCj135_Isr_Toggle_Pin                                 16


/* Dio PortNameId's */


/* Dio PinPosId's */


/* Redefinition macros required for PostBuildSelectable configuration approach according to AR4.2.1 */
#define Dio_Config                                                                       DioConfig_4Cyl


/* External Declaration for PostBuild configurations */
#define DIO_START_SEC_DEFAULT_CONST_UNSPECIFIED
#include DIO_MEMMAP_H

extern const Dio_ConfigType DioConfig_4Cyl;
extern uint32* const        Dio_PortInfo_acpu32[5];

#define DIO_STOP_SEC_DEFAULT_CONST_UNSPECIFIED
#include DIO_MEMMAP_H

/* Function which is only allowed to be called by ECUM for PostBuild Config detection */
#define Dio_Rb_InitPbDetermine()                                                         Dio_Init(&DioConfig_4Cyl)


#endif
/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/

/*<RBHead>
 **********************************************************************************************************************
 * End of header file: $Name______:$
 **********************************************************************************************************************
</RBHead>*/
