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
 *************************************************************************
</RBHead>*/

#ifndef RBA_IOEXTL9959_CFG_H
#define RBA_IOEXTL9959_CFG_H

/*
**********************************************************************************************************************
* Defines/Marcos
**********************************************************************************************************************
*/
#define RBA_IOEXTL9959_CFG_MODULE_ACTIVE STD_ON

#define RBA_IOEXTL9959_MAX_DEVICES          2

#define RBA_IOEXTL9959_CFG_DEV_ERROR_DETECT STD_ON
#define RBA_IOEXTL9959_CFG_DIAG_API         STD_ON
#define RBA_IOEXTL9959_CFG_PVMT_API         STD_ON
#define RBA_IOEXTL9959_CFG_VERSION_INFO_API STD_ON

// PVMT signal IDs
#define rba_IoExtL9959Conf_rba_IoExtL9959_SignalPvmt_rba_IoSigPwr_SignalPvmtMain 0x00

// Hbr signal IDs for post-build configuration
#define rba_IoExtL9959Conf_rba_IoExtL9959_SignalHbr_ThrVlv_O_T_B1                        0x00
#define rba_IoExtL9959Conf_rba_IoExtL9959_SignalHbr_TrbCh_O_T_B1                         0x01

//Device index of internal ram variables for post-build configuration
#define rba_IoExtL9959_1_1                                                               0x00
#define rba_IoExtL9959_2_1                                                               0x01

// Jump table index Signal IDs
#define rba_IoExtL9959_1_1_4Cyl                                                          0x00
#define rba_IoExtL9959_2_1_4Cyl                                                          0x01
#define rba_IoExtL9959_DummyDevice                                                       0xFF


/*
**********************************************************************************************************************
* Extern declarations
**********************************************************************************************************************
*/
#define  RBA_IOEXTL9959_START_SEC_CODE_FAST
#include RBA_IOEXTL9959_MEMMAP_H
/* Declare SPI call back functions */
extern void rba_IoExtL9959_1_1_ReadDia_Seq_SpiCallBack(void);
extern void rba_IoExtL9959_2_1_ReadDia_Seq_SpiCallBack(void);

extern void rba_IoExtL9959_1_1_MonWrStatconBug_Seq_SpiCallBack(void);
extern void rba_IoExtL9959_2_1_MonWrStatconBug_Seq_SpiCallBack(void);

#define  RBA_IOEXTL9959_STOP_SEC_CODE_FAST
#include RBA_IOEXTL9959_MEMMAP_H
#endif

