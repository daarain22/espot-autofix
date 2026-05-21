#include "rba_Gtm.h"
#include "rba_IoExtFscSrv.h"


#define RBA_GTM_START_SEC_CONST_32
#include "rba_Gtm_MemMap.h"
void (* const rba_Gtm_PinIntr_acpfct[RBA_GTM_NUM_PB_VRNT_E][RBA_GTM_NUM_PININTR_E])(void) =
{
    // rba_Gtm_Config_4Cyl
    {
        &rba_IoExtFscSrv_D0_Isr_Proc,
    },

};
#define RBA_GTM_STOP_SEC_CONST_32
#include "rba_Gtm_MemMap.h"

#define RBA_GTM_START_SEC_CONST_ENUM
#include "rba_Gtm_MemMap.h"
rba_Gtm_TimId_ten const rba_Gtm_PinIntr_Lut_acen[RBA_GTM_NUM_PININTR_E] =
{
    rba_Gtm_Tim_Fsc0_PinInt,    // rba_Gtm_PinIntr_Fsc0_PinInt

};
#define RBA_GTM_STOP_SEC_CONST_ENUM
#include "rba_Gtm_MemMap.h"

#define RBA_GTM_START_SEC_CODE_FAST
#include "rba_Gtm_MemMap.h"
// ISR container for PinIntr Fsc0_PinInt
void rba_Gtm_Fsc0_PinInt_ISR(void)
{
    uint8 idxModule_qu8, idxChan_qu8;
    Std_ReturnType stRet;
    // get TIM indices for GTM access
    stRet = rba_Gtm_GetTimIdx(rba_Gtm_Tim_Fsc0_PinInt, &idxModule_qu8, &idxChan_qu8);
    if ( stRet != E_NOT_OK )
    {
        // acknowledge IRQ, clear all bits (NEWVAL or TODET bit is set in IRQ_EN)
        GTM.TIM[idxModule_qu8].CH[idxChan_qu8].IRQ_NOTIFY = 0x3F;
        // trigger call-back function, consider NULL_PTR
        if (rba_Gtm_PinIntr_acpfct[rba_Gtm_idxPbVar][rba_Gtm_PinIntr_Fsc0_PinInt] != NULL_PTR)
        {
            (void)(*rba_Gtm_PinIntr_acpfct[rba_Gtm_idxPbVar][rba_Gtm_PinIntr_Fsc0_PinInt])();
        }
    }
}

#define RBA_GTM_STOP_SEC_CODE_FAST
#include "rba_Gtm_MemMap.h"

