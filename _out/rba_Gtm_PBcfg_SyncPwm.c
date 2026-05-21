#include "rba_Gtm.h"
#include "rba_Gtm_Cfg_Prv.h"
#include "rba_Gtm_Cfg_Prv_SyncPwm.h"
// additional headers
#include "rba_IoExtCj135.h"


#if (RBA_GTM_NUM_SYNCPWMS > 0)
/* list (array) of ATOM output channels attached to one TIM input */
#define RBA_GTM_START_SEC_VAR_INIT_32
#include "rba_Gtm_MemMap.h"
rba_Gtm_SyncPwm_Out_tst* const rba_Gtm_SyncPwm_rba_IoExtCj135_HtrCtrl_acpst[RBA_GTM_NUM_PB_VRNT_E][1] =
{
    {
        &rba_Gtm_SyncPwm_Out_ast[rba_Gtm_SyncPwmOut_rba_IoExtCj135_HtrCtrl0],
    },
};

#define RBA_GTM_STOP_SEC_VAR_INIT_32
#include "rba_Gtm_MemMap.h"

#define RBA_GTM_START_SEC_VAR_INIT_32
#include "rba_Gtm_MemMap.h"
/* runtime structure for each SyncPwm/TIM input */
rba_Gtm_SyncPwm_In_tst rba_Gtm_SyncPwm_rba_IoExtCj135_HtrCtrl_st =
{
    RBA_GTM_SYNCPWM_MODE_DSBL_E,
    10000,
    FALSE
};


/* runtime structure for each ATOM output channel */
rba_Gtm_SyncPwm_Out_tst rba_Gtm_SyncPwm_Out_ast[RBA_GTM_NUM_SYNCPWMOUT_E] =
{
// output rba_IoExtCj135_HtrCtrl0 belonging to group rba_IoExtCj135_HtrCtrl
    {
        rba_Gtm_SyncPwmOut_rba_IoExtCj135_HtrCtrl0,                      // SyncPwm Out ID
        &rba_Gtm_SyncPwm_rba_IoExtCj135_HtrCtrl_st.swtModeCurr_en,         // current mode of group (points to input structure)
        0,                                            // programmed delay for ASYNC mode [us]
        0,                                            // programmed pulse length [us]
        0,                                            // programmed period length for ASYNC mode [us]
        RBA_GTM_SYNCPWM_MODE_DSBL_E,                  // current mode of this output
        rba_Gtm_SyncPwm_ChNotif_None_e,               // active notification(s)
        0xF,                                          // initialisation status, set to zero on success
    },

};
#define RBA_GTM_STOP_SEC_VAR_INIT_32
#include "rba_Gtm_MemMap.h"

/* main SyncPwm configuration structure / constant table */
#define RBA_GTM_START_SEC_CONST_32
#include "rba_Gtm_MemMap.h"
rba_Gtm_SyncPwm_tst const rba_Gtm_SyncPwm_acst[RBA_GTM_NUM_PB_VRNT_E][RBA_GTM_NUM_SYNCPWMS_E] =
{
    // rba_Gtm_Config_4Cyl
    {
        {
            RBA_GTM_SYNCPWM_PRV_NOTIMFLT_U32,                           // TIM CTRL register content
            &rba_Gtm_SyncPwm_rba_IoExtCj135_HtrCtrl_st,                 // pointer to group / input runtime structure
            &rba_Gtm_SyncPwm_rba_IoExtCj135_HtrCtrl_acpst[rba_Gtm_Config_4Cyl_E][0],// pointer to array of attached Atoms
            &rba_IoExtCj135_ISR,                                        // input notification function
            rba_Gtm_Tim_rba_IoExtCj135_HtrCtrl,                         // TIM channel ID
            FALSE,                                                      // interrupt in ASYNC mode
            RBA_GTM_SYNCPWM_FALLING_INPUT_TRIG,                         // TIM trigger edge
            1,                                                          // number of output channels
        },
    },

};

/* look-up table to connect output ID to SyncPwm ID, ATOM & MCS channel name */
rba_Gtm_SyncPwm_Lut_tst const rba_Gtm_SyncPwm_Lut_acst[RBA_GTM_NUM_PB_VRNT_E][RBA_GTM_NUM_SYNCPWMOUT_E] =
{
    // rba_Gtm_Config_4Cyl
    {
        // output: rba_IoExtCj135_HtrCtrl0 (part of group: rba_IoExtCj135_HtrCtrl)
        {
            &rba_Gtm_SyncPwm_Out_ast[rba_Gtm_SyncPwmOut_rba_IoExtCj135_HtrCtrl0],     // pointer to output runtime structure
            NULL_PTR,                                 // pointer to output call-back
            rba_Gtm_SyncPwm_rba_IoExtCj135_HtrCtrl,                  // SyncPwm group ID
            rba_Gtm_Atom_rba_IoExtCj135_HtrCtrl0,                // output ATOM ID
            rba_Gtm_Mcs_rba_IoExtCj135_HtrCtrl0,                // output MCS ID
            rba_Gtm_BrcOut_rba_IoExtCj135_HtrCtrl0,               // BRC output channel symbolic name
            0,                                // output polarity (this is the active level)
            1                                 // output signal span
        },
    },

};
#define RBA_GTM_STOP_SEC_CONST_32
#include "rba_Gtm_MemMap.h"

/* pointers to MCS runtime variables of each configured output signal */
#define RBA_GTM_START_SEC_VAR_CLEARED_32
#include "rba_Gtm_MemMap.h"
rba_Gtm_SyncPwmMcs_tst* rba_Gtm_SyncPwm_McsStruct_apst[RBA_GTM_NUM_SYNCPWMOUT_E];
#define RBA_GTM_STOP_SEC_VAR_CLEARED_32
#include "rba_Gtm_MemMap.h"

// (RBA_GTM_NUM_SYNCPWMS > 0)
#endif

#define RBA_GTM_START_SEC_CODE_FAST
#include "rba_Gtm_MemMap.h"
// ISR container for SyncPwm rba_IoExtCj135_HtrCtrl
void rba_Gtm_rba_IoExtCj135_HtrCtrl_ISR(void)
{
    uint8 idxModule_qu8, idxChan_qu8;
    Std_ReturnType stRet;
    // get TIM indices for GTM access
    stRet = rba_Gtm_GetTimIdx(rba_Gtm_Tim_rba_IoExtCj135_HtrCtrl, &idxModule_qu8, &idxChan_qu8);
    if ( stRet != E_NOT_OK )
    {
        // acknowledge IRQ, clear all bits (NEWVAL or TODET bit is set in IRQ_EN)
        GTM.TIM[idxModule_qu8].CH[idxChan_qu8].IRQ_NOTIFY = 0x3F;
        // trigger call-back function, consider NULL_PTR
        if (rba_Gtm_SyncPwm_acst[rba_Gtm_idxPbVar][rba_Gtm_SyncPwm_rba_IoExtCj135_HtrCtrl].adrIsr_pfct != NULL_PTR)
        {
            (void)(*rba_Gtm_SyncPwm_acst[rba_Gtm_idxPbVar][rba_Gtm_SyncPwm_rba_IoExtCj135_HtrCtrl].adrIsr_pfct)();
        }
    }
}



#define RBA_GTM_STOP_SEC_CODE_FAST
#include "rba_Gtm_MemMap.h"

