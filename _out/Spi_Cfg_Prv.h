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

#ifndef SPI_CFG_PRV_H
#define SPI_CFG_PRV_H

/*
 ***********************************************************************************************************************
 * Defines/Macros
 ***********************************************************************************************************************
*/

// HW dependent configuration macros
#define SPI_CFG_NUM_DEV_CFG                                 9u


// macros for shut down transmission
// -> not configured



/*
 ***********************************************************************************************************************
 * Extern declarations
 ***********************************************************************************************************************
*/

// prototypes for ISR wrappers
#define  SPI_START_SEC_CODE_FAST
#include "Spi_Cfg_MemMap.h"
extern void Spi_RbHwUnit3Hndlr_Isr_Proc(void);
extern void Spi_RbHwUnit4Hndlr_Isr_Proc(void);
#define  SPI_STOP_SEC_CODE_FAST
#include "Spi_Cfg_MemMap.h"


// prototypes for end notification functions (callback functions)
// -> they are auto-generated here as their native header is not known and they have a defined void(void) signature
extern void rba_IoExtCy327_0_ASWSet_Seq_Callback_wrapper(void);
extern void rba_IoExtCy327_0_QERGet_Seq_Callback_wrapper(void);
extern void rba_IoExtCy327_0_TIMSet_Seq_Callback_wrapper(void);
extern void rba_IoExtFscSrv_Clb0_wrapper(void);
extern void rba_IoExtFscSrv_Clb10_wrapper(void);
extern void rba_IoExtFscSrv_Clb11_wrapper(void);
extern void rba_IoExtFscSrv_Clb12_wrapper(void);
extern void rba_IoExtFscSrv_Clb13_wrapper(void);
extern void rba_IoExtFscSrv_Clb14_wrapper(void);
extern void rba_IoExtFscSrv_Clb15_wrapper(void);
extern void rba_IoExtFscSrv_Clb16_wrapper(void);
extern void rba_IoExtFscSrv_Clb17_wrapper(void);
extern void rba_IoExtFscSrv_Clb18_wrapper(void);
extern void rba_IoExtFscSrv_Clb19_wrapper(void);
extern void rba_IoExtFscSrv_Clb1_wrapper(void);
extern void rba_IoExtFscSrv_Clb20_wrapper(void);
extern void rba_IoExtFscSrv_Clb21_wrapper(void);
extern void rba_IoExtFscSrv_Clb22_wrapper(void);
extern void rba_IoExtFscSrv_Clb23_wrapper(void);
extern void rba_IoExtFscSrv_Clb24_wrapper(void);
extern void rba_IoExtFscSrv_Clb25_wrapper(void);
extern void rba_IoExtFscSrv_Clb26_wrapper(void);
extern void rba_IoExtFscSrv_Clb27_wrapper(void);
extern void rba_IoExtFscSrv_Clb28_wrapper(void);
extern void rba_IoExtFscSrv_Clb29_wrapper(void);
extern void rba_IoExtFscSrv_Clb2_wrapper(void);
extern void rba_IoExtFscSrv_Clb30_wrapper(void);
extern void rba_IoExtFscSrv_Clb31_wrapper(void);
extern void rba_IoExtFscSrv_Clb32_wrapper(void);
extern void rba_IoExtFscSrv_Clb33_wrapper(void);
extern void rba_IoExtFscSrv_Clb34_wrapper(void);
extern void rba_IoExtFscSrv_Clb35_wrapper(void);
extern void rba_IoExtFscSrv_Clb36_wrapper(void);
extern void rba_IoExtFscSrv_Clb37_wrapper(void);
extern void rba_IoExtFscSrv_Clb38_wrapper(void);
extern void rba_IoExtFscSrv_Clb39_wrapper(void);
extern void rba_IoExtFscSrv_Clb3_wrapper(void);
extern void rba_IoExtFscSrv_Clb40_wrapper(void);
extern void rba_IoExtFscSrv_Clb41_wrapper(void);
extern void rba_IoExtFscSrv_Clb4_wrapper(void);
extern void rba_IoExtFscSrv_Clb5_wrapper(void);
extern void rba_IoExtFscSrv_Clb6_wrapper(void);
extern void rba_IoExtFscSrv_Clb7_wrapper(void);
extern void rba_IoExtFscSrv_Clb8_wrapper(void);
extern void rba_IoExtFscSrv_Clb9_wrapper(void);
extern void rba_IoExtL9959_1_1_MonWrStatconBug_Seq_SpiCallBack(void);
extern void rba_IoExtL9959_1_1_ReadDia_Seq_SpiCallBack(void);
extern void rba_IoExtL9959_2_1_MonWrStatconBug_Seq_SpiCallBack(void);
extern void rba_IoExtL9959_2_1_ReadDia_Seq_SpiCallBack(void);



#endif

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
