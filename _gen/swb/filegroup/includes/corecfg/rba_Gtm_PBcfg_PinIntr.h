#ifndef RBA_GTM_PBCFG_PININTR_H
#define RBA_GTM_PBCFG_PININTR_H

/* PinIntr group structure */
typedef struct
{
    void (*adrIsr_pfct)(void);                    // pointer to configured call-back function
    rba_Gtm_TimId_ten         idxTim_en;          // TIM channel
} rba_Gtm_PinIntr_tst;

typedef enum
{
    rba_Gtm_PinIntr_Fsc0_PinInt,
    RBA_GTM_NUM_PININTR_E
} rba_Gtm_PinIntr_Id_ten;

#define RBA_GTM_PININTR_FSC0_PININT 42


#define RBA_GTM_START_SEC_CODE_FAST
#include "rba_Gtm_MemMap.h"
// extern declarations for PinIntr ISR routines and wrappers
extern void rba_Gtm_Fsc0_PinInt_ISR(void);

#define RBA_GTM_STOP_SEC_CODE_FAST
#include "rba_Gtm_MemMap.h"

#define RBA_GTM_START_SEC_CONST_32
#include "rba_Gtm_MemMap.h"
extern void (* const rba_Gtm_PinIntr_acpfct[RBA_GTM_NUM_PB_VRNT_E][RBA_GTM_NUM_PININTR_E])(void);
#define RBA_GTM_STOP_SEC_CONST_32
#include "rba_Gtm_MemMap.h"
#define RBA_GTM_START_SEC_CONST_ENUM
#include "rba_Gtm_MemMap.h"
extern rba_Gtm_TimId_ten const rba_Gtm_PinIntr_Lut_acen[RBA_GTM_NUM_PININTR_E];
#define RBA_GTM_STOP_SEC_CONST_ENUM
#include "rba_Gtm_MemMap.h"

#endif

