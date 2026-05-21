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

#ifndef RBA_MSC_CFG_PRV_H
#define RBA_MSC_CFG_PRV_H

/*
 ***********************************************************************************************************************
 * Extern declarations
 ***********************************************************************************************************************
*/

// prototypes for interim DMA upstream buffers
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern uint32, rba_Msc_Prv_xDmaUsBufHwUnit0_au32[5u]);
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern uint32, rba_Msc_Prv_xDmaUsBufHwUnit2_au32[5u]);


// prototypes for ISR wrappers
#define  RBA_MSC_START_SEC_CODE_FAST
#include "rba_Msc_Cfg_MemMap.h"
extern void rba_Msc_HwUnit0_Isr_Proc(void);
extern void rba_Msc_HwUnit2_Isr_Proc(void);
#define  RBA_MSC_STOP_SEC_CODE_FAST
#include "rba_Msc_Cfg_MemMap.h"


// prototypes for end notification functions (callback functions)
// -> they are auto-generated here as their native header is not known and they have a defined void(void) signature
extern void rba_IoExtCJ950_01_Cfg_ReadDiag_SeqCallBack(void);
extern void rba_IoExtCJ950_01_Cfg_WrConreg1516TstPls_SeqCallBack(void);
extern void rba_IoExtCJ950_02_Cfg_ReadDiag_SeqCallBack(void);
extern void rba_IoExtCJ950_02_Cfg_WrConreg1516TstPls_SeqCallBack(void);
extern void rba_IoExtCJ950_03_Cfg_ReadDiag_SeqCallBack(void);
extern void rba_IoExtCJ950_03_Cfg_WrConreg1516TstPls_SeqCallBack(void);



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
