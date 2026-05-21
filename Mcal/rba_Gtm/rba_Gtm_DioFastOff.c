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

#include "Std_Types.h"
#include "rba_Gtm.h"

#ifdef RBA_GTM_MCS_FUNC_DIOFASTOFF_CONF

#define RBA_GTM_START_SEC_VAR_CLEARED_32
#include "rba_Gtm_MemMap.h"
/* MR12 RULE 8.4 VIOLATION: this basically private variable needs to be accessed in the test-driver */
struct
{
    rba_Gtm_DioFastOff_tst* dataMcs_pst;
    uint32                  swtInversion_u32;
} rba_Gtm_DioFastOff_ast[RBA_GTM_NUM_DIOFASTOFF_E];
#define RBA_GTM_STOP_SEC_VAR_CLEARED_32
#include "rba_Gtm_MemMap.h"

#endif

#define RBA_GTM_START_SEC_CODE_SLOW
#include "rba_Gtm_MemMap.h"
void rba_Gtm_DioFastOff_ProcIni(void)
{
#ifdef RBA_GTM_MCS_FUNC_DIOFASTOFF_CONF
    uint8_least        i;
    rba_Gtm_TimId_ten  idTim_en;
    rba_Gtm_McsId_ten  idMcs_en;
    rba_Gtm_AtomId_ten idAtom_en;
    uint8              numTim_u8;
    uint8              numTimCh_u8;
    uint32             regCtrl_u32;
    // loop through all signals
    for (i = 0; i < (uint8_least)RBA_GTM_NUM_DIOFASTOFF_E; i++)
    {
        // get TIM, MCS & ATOM IDs
        idTim_en  = rba_Gtm_Prv_DioFastOff_acst[i].idTim_en;
        idMcs_en  = rba_Gtm_Prv_DioFastOff_acst[i].idMcs_en;
        idAtom_en = rba_Gtm_Prv_DioFastOff_acst[i].idAtom_en;

        // check for not configured signals
        if (    (idMcs_en  < RBA_GTM_MCS_INVALID_E)
             && (idAtom_en < RBA_GTM_ATOM_INVALID_E)
             && (idTim_en  < RBA_GTM_TIM_INVALID_E)
           )
        {
            uint32 tiTbu0_u32;
            // resolve TIM indices
            if (E_NOT_OK == rba_Gtm_GetTimIdx(idTim_en, &numTim_u8, &numTimCh_u8))
            {
                // pointless to handle this DioFastOff instance any more, continue with next one
                rba_Gtm_DioFastOff_ast[i].dataMcs_pst = NULL_PTR;
                /* MISRA RULE 14.5 VIOLATION: continue is used to keep maintainability */
                continue;
            }
            // set input to 0 (use INPUTSRCx), 1001b = 0x9
            // MODE = 10b --> use VAL
            // VAL  = 01b --> '0'
            GTM.TIM[numTim_u8].GC.IN_SRC = 0x9u << (numTimCh_u8 * 4);
            // get TBU_TS0 timestamp for waiting 2us
            tiTbu0_u32 = rba_Gtm_GetTbuTs0();
            // enable ATOM & output
            if (E_NOT_OK == rba_Gtm_SetAtomEndisStat(idAtom_en, 0x2))
            {
                // pointless to handle this DioFastOff instance any more, continue with next one
                rba_Gtm_DioFastOff_ast[i].dataMcs_pst = NULL_PTR;
                /* MISRA RULE 14.5 VIOLATION: continue is used to keep maintainability */
                continue;
            }
            (void)rba_Gtm_SetAtomOutenStat(idAtom_en, 0x2);
            // meanwhile get the inversion info from the already initialised ATOM (bit CTRL.SL)
            // get CTRL register
            (void)rba_Gtm_GetAtomReg(idAtom_en, RBA_GTM_ATOM_CH_CTRL, &regCtrl_u32);
            // mask SL bit and use it as inversion status information
            rba_Gtm_DioFastOff_ast[i].swtInversion_u32 = regCtrl_u32 & (1uL << RBA_REG_GTM_ATOMx_CHx_CTRL_SL_POS);
            // wait until the 2us have passed
            {
                uint32 var_u32 = rba_Gtm_GetTbuTs0();
                while ( ((var_u32 - tiTbu0_u32) & 0x00FFFFFFu) < 5u )
                {
                    var_u32 = rba_Gtm_GetTbuTs0();
                }
            }
            // set input to 1 (use INPUTSRCx), 1010b = 0xA
            // MODE = 10b --> use VAL
            // VAL  = 10b --> '1'
            GTM.TIM[numTim_u8].GC.IN_SRC = 0xAu << (numTimCh_u8 * 4);
            // get TBU_TS0 timestamp for waiting 2us
            tiTbu0_u32 = rba_Gtm_GetTbuTs0();
            // resolve MCS channel data (to save some runtime later on)
            /* MR12 RULE 11.5 VIOLATION: void pointers are used as pointers to different structure types */
            if (E_NOT_OK == rba_Gtm_GetPtrToMcsVars(idMcs_en, (void*)&rba_Gtm_DioFastOff_ast[i].dataMcs_pst))
            {
                rba_Gtm_DioFastOff_ast[i].dataMcs_pst = NULL_PTR;
                /* MISRA RULE 14.5 VIOLATION: continue is used to keep maintainability */
                continue;
            }
            // wait for >= ARU round-trip-time (worst case Dev4 ~ 2us)
            {
                uint32 var_u32 = rba_Gtm_GetTbuTs0();
                while ( ((var_u32 - tiTbu0_u32) & 0x00FFFFFFu) < 5u )
                {
                    var_u32 = rba_Gtm_GetTbuTs0();
                }
            }
            // set TIM input back to Port, 0100b = 0x4
            // MODE = 01b --> use port input
            // VAL  = 01b --> use normal TIM input ('1' would be AUX_IN]
            GTM.TIM[numTim_u8].GC.IN_SRC = 0x5u << (numTimCh_u8 * 4);
            // finally enable MCS
            (void)rba_Gtm_EnableMcsCh(idMcs_en);
        }
        else
        {
            // pointless to handle this DioFastOff instance any more, continue with next one
            rba_Gtm_DioFastOff_ast[i].dataMcs_pst = NULL_PTR;
        }
    }
#endif
}
#define RBA_GTM_STOP_SEC_CODE_SLOW
#include "rba_Gtm_MemMap.h"

#define RBA_GTM_START_SEC_CODE_NORMAL
#include "rba_Gtm_MemMap.h"


Std_ReturnType rba_Gtm_DioFastOff_Get(rba_Gtm_DioFastOff_Id_ten idChannel_en, rba_Gtm_DioFastOff_stSignal_ten* stOut_pen)
{
    Std_ReturnType stRet = E_NOT_OK;
#ifdef RBA_GTM_MCS_FUNC_DIOFASTOFF_CONF
    uint32         swtInversion_u32;
    uint32         stOut_u32;
    // check for valid channel ID and valid parameter stOut_pen
    if ( (idChannel_en < RBA_GTM_NUM_DIOFASTOFF_E)  && (stOut_pen != NULL_PTR) )
    {
        // check for valid MCS resolving (might fail due to post-build reasons)
        if (NULL_PTR != rba_Gtm_DioFastOff_ast[idChannel_en].dataMcs_pst)
        {
            // get idle level (i.e. configured output inversion yes/no)
            swtInversion_u32 = rba_Gtm_DioFastOff_ast[idChannel_en].swtInversion_u32;
            // read ATOM_CH_STAT register to get output level (bit OL)
            if (E_OK == rba_Gtm_GetAtomReg(rba_Gtm_Prv_DioFastOff_acst[idChannel_en].idAtom_en, RBA_GTM_ATOM_CH_STAT, &stOut_u32))
            {
                // mask OL bit
                stOut_u32 &= 1uL << RBA_REG_GTM_ATOMx_CHx_STAT_OL_POS;
                // determine output state depending on stOut_u32 and swtInversion_u32
                if ( (stOut_u32 == 0u) && (swtInversion_u32 == 0u) )
                {
                    *stOut_pen = rba_Gtm_DioFastOff_stIdle_e;
                }
                else if ( (stOut_u32 != 0u) && (swtInversion_u32 == 0u) )
                {
                    *stOut_pen = rba_Gtm_DioFastOff_stActive_e;
                }
                else if ( (stOut_u32 == 0u) && (swtInversion_u32 != 0u) )
                {
                    *stOut_pen = rba_Gtm_DioFastOff_stActive_e;
                }
                else  // _if_ ( (stOut_u32 != 0u) && (swtInversion_u32 != 0u) )
                {
                    *stOut_pen = rba_Gtm_DioFastOff_stIdle_e;
                }
                // set return status
                stRet = E_OK;
            }
        }
    }
#else
    (void)idChannel_en;
    (void)stOut_pen;
#endif
    return stRet;
}


Std_ReturnType rba_Gtm_DioFastOff_GetErr(rba_Gtm_DioFastOff_Id_ten idChannel_en, boolean* stErr_pb)
{
    Std_ReturnType stRet = E_NOT_OK;
#ifdef RBA_GTM_MCS_FUNC_DIOFASTOFF_CONF
    // check parameters: valid channel ID & NULL_PTR
    if ( (idChannel_en < RBA_GTM_NUM_DIOFASTOFF_E) && (stErr_pb != NULL_PTR) )
    {
        // check for valid MCS resolving (might fail due to post-build reasons)
        if (NULL_PTR != rba_Gtm_DioFastOff_ast[idChannel_en].dataMcs_pst)
        {
            if (rba_Gtm_DioFastOff_ast[idChannel_en].dataMcs_pst->stFastOff != 0u)
            {
                *stErr_pb = TRUE;
                // clear error, but first set output request to 'idle'. Hint: clearing the error turns the MCS channel
                // into normal operation again, so setting stOutSoll to 'idle' prevents immediate re-activation.
                rba_Gtm_DioFastOff_ast[idChannel_en].dataMcs_pst->stOutSoll = 0x0u;
                rba_Gtm_DioFastOff_ast[idChannel_en].dataMcs_pst->stFastOff = 0x0u;
            }
            else
            {
                *stErr_pb = FALSE;
            }
            stRet = E_OK;
        }
    }
#else
    (void)idChannel_en;
    (void)stErr_pb;
#endif
    return stRet;
}



Std_ReturnType rba_Gtm_DioFastOff_Set(rba_Gtm_DioFastOff_Id_ten idChannel_en, rba_Gtm_DioFastOff_stSignal_ten stOut_en)
{
    Std_ReturnType stRet = E_NOT_OK;
#ifdef RBA_GTM_MCS_FUNC_DIOFASTOFF_CONF
    // check for valid channel ID
    if (idChannel_en < RBA_GTM_NUM_DIOFASTOFF_E)
    {
        // check for valid MCS resolving (might fail due to post-build reasons)
        if (NULL_PTR != rba_Gtm_DioFastOff_ast[idChannel_en].dataMcs_pst)
        {
            // first check error status
            if (rba_Gtm_DioFastOff_ast[idChannel_en].dataMcs_pst->stFastOff == 0u)
            {
                // write output state request into MCS RAM,
                // actual output level depends on rba_Gtm_DioFastOff_2_OutInvert configuration:
                // -----------------------+-------------------- +-----------
                // stOut_en     OutInvert | actual output level | value written to stOutSoll
                // -----------------------+---------------------+-----------
                // STD_ACTIVE   0         | 1                   | 1
                // STD_ACTIVE   1         | 0                   | 1
                // STD_IDLE     0         | 0                   | 0
                // STD_IDLE     1         | 1                   | 0
                if ( stOut_en == rba_Gtm_DioFastOff_stActive_e )
                {
                    rba_Gtm_DioFastOff_ast[idChannel_en].dataMcs_pst->stOutSoll = 1u;
                }
                else // _if_ ( stOut_en == rba_Gtm_DioFastOff_stIdle_e )
                {
                    rba_Gtm_DioFastOff_ast[idChannel_en].dataMcs_pst->stOutSoll = 0u;
                }
            }
            else
            {
                // ignore request as output is idle and must not be activated until error status is read
                // with rba_Gtm_DioFastOff_GetErr()
                // despite the request is ignored E_OK is reported anyway
            }
            stRet = E_OK;
        }
    }
#else
    (void)idChannel_en;
    (void)stOut_en;
#endif
    return stRet;
}

#define RBA_GTM_STOP_SEC_CODE_NORMAL
#include "rba_Gtm_MemMap.h"

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
