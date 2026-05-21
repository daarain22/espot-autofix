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

/*-------------------------------------------------------------------------------------------------------------------*
 * Includes
 *-------------------------------------------------------------------------------------------------------------------*/
#include "Dio.h"
#include "rba_Reg.h"

#if(MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
#include RBA_REG_PORT_H
#endif

#define DIO_START_SEC_DEFAULT_CONST_UNSPECIFIED
#include DIO_MEMMAP_H
static const Dio_SignalConfig_tst DioConfig_4Cyl_ChannelId_acst[17] = {
    {   0,    4}, /* CRCMNSWT_I_D                   Port: 00 Pin: 04 */
    {   0,    8}, /* ClthIntrLck_I_D                Port: 00 Pin: 08 */
    {   2,    4}, /* Clth_I_D                       Port: 11 Pin: 04 */
    {   0,    2}, /* DIR_ThrVlv_O_T_B1              Port: 00 Pin: 02 */
    {   3,    7}, /* DIR_TrbCh_O_T_B1               Port: 14 Pin: 07 */
    {   0,    3}, /* DIS_ThrVlv_O_T_B1              Port: 00 Pin: 03 */
    {   2,   13}, /* DIS_TrbCh_O_T_B1               Port: 11 Pin: 13 */
    {   1,   10}, /* EpmCaSI1_I_D                   Port: 10 Pin: 10 */
    {   0,   12}, /* HEGO_adS2B1BiDirRi             Port: 00 Pin: 12 */
    {   0,    0}, /* OilP2_I_D                      Port: 00 Pin: 00 */
    {   0,    4}, /* PBCFG_0_1_Port1Pin0_Port1Pin1  Port: 00 Pin: 04 */
    {   1,    8}, /* RST5_IN_DIO                    Port: 10 Pin: 08 */
    {   4,    8}, /* SMU_ErrorPin                   Port: 33 Pin: 08 */
    {   0,    8}, /* Stm_LockSignal                 Port: 00 Pin: 08 */
    {   4,   14}, /* Stm_StartSignal                Port: 33 Pin: 14 */
    {   0,   14}, /* T50Rx_I_D                      Port: 00 Pin: 14 */
    {   4,    2}, /* rba_IoExtCj135_Isr_Toggle_Pin  Port: 33 Pin: 02 */
};







const Dio_ConfigType DioConfig_4Cyl = {
    DioConfig_4Cyl_ChannelId_acst,
    NULL_PTR,
    NULL_PTR,
};



/* MISRA RULE 11.4 VIOLATION: Cast is needed her because we need an array of all port base addresses but each port has its own type (rba_Reg_Pxx_tst) */
uint32* const Dio_PortInfo_acpu32[5] = {
    (uint32*) &P00, /* Index 00 */
    (uint32*) &P10, /* Index 01 */
    (uint32*) &P11, /* Index 02 */
    (uint32*) &P14, /* Index 03 */
    (uint32*) &P33, /* Index 04 */
};

#define DIO_STOP_SEC_DEFAULT_CONST_UNSPECIFIED
#include DIO_MEMMAP_H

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
