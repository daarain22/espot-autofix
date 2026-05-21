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

/*!
 * \rba_comp rba_Distab
 *  @{
 */

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
#include "rba_Distab.h"
#include "rba_Etks.h"
#include "rba_BswSrv.h"
#include "rba_Reg.h" /* required by rba_Distab_Prv.h */
#include "Mcu.h" /* required by rba_Distab_Prv.h */
#include "rba_Distab_Prv.h"
#include "rba_Distab_Cfg_SchM.h"

/*
 **********************************************************************************************************************
 * Defines/Macros
 **********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Type definitions
 **********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Variables
 **********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Function definitions
 **********************************************************************************************************************
*/
#ifdef RBA_DISTAB_ENABLE

#define  RBA_DISTAB_START_SEC_CODE
#include RBA_DISTAB_MEMMAP_H

# if (RBA_DISTAB_TYPE == RBA_DISTAB_V17)

#  if (RBA_DISTAB_SVBB_ENABLE == STD_ON)

/**
 ***************************************************************************************************
 * rba_Distab_WriteSvbbV17 - copy measurement data for Svbb
 *
 * copy measurement data for Service Based Bypass and set trigger, indirect and direct trigger
 *
 * \param   const uint32   Index to Event config in Event list
 * \return  uint32
 * \retval  RBA_DISTAB_SVBB_OK:          0  Copy of data done, trigger is set successfully
 * \retval  RBA_DISTAB_SVBB_ERR_CONFIG:  1 Error Config, one pointer is NULL_PTR
 * \retval  RBA_DISTAB_SVBB_ERR_TIMEOUT: 2 Error Timeout
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
uint32 rba_Distab_WriteSvbbV17(const rba_Distab_EvtCfgV17_tst* EvtCfgV17_pcst, uint8* Trigger_pu8,
                               uint8 TriggerValue_u8, const uint32 Tmin_cu32 )
{
    uint32 retval_u32 = RBA_DISTAB_SVBB_ERR_CONFIG; /* most of is statements below results in else path
                                                       to return of RBA_DISTAB_SVBB_CONFIG */
    uint32 Tstart_u32;
    uint32 Tcurrent_u32;
    uint32 stTrigger_u32 = 0uL;

    /* Check pointer to Event config is not NULL_PTR */
    if (EvtCfgV17_pcst != NULL_PTR)
    {
        rba_Distab_EvtCfgV17_tst EvtCfgStackV17_st;
		/* MISRA RULE 11.4 VIOLATION: Cast must place here. Copy routine is using 32Bit std types as parameter */
        /* MR12 RULE 11.3 VIOLATION: Cast must place here. Copy routine is using 32Bit std types as parameter */
        /* only leading 128 bit = 4*32 bit of structure are copied by intention! */
        rba_Distab_Copy128((uint32*)&EvtCfgStackV17_st, (const uint32*)EvtCfgV17_pcst);
        /* Check HW Trigger number is set */
        if (EvtCfgStackV17_st.Trigger_u16 != 0u)
        {
            uint32 adOutputTable_u32 = EvtCfgStackV17_st.adOutputTable_u32; /* use local copy to prevent additional read accesses */
            /* Check pointer to Event output is not NULL_PTR */
            if ( adOutputTable_u32 != 0uL )
            {
                /* Check pointer to Trigger is not NULL_PTR */
                if (Trigger_pu8 != NULL_PTR)
                {
                    /* Copy measurements */
#   if (RBA_DISTAB_ASMCOPY_ENABLE == STD_ON)
                    rba_Distab_CopyV17Asm( &EvtCfgStackV17_st, &(EvtCfgV17_pcst->adMeasure_au32[0]),
                                           (adOutputTable_u32 + 8uL));
#   else
                    rba_Distab_CopyV17( &EvtCfgStackV17_st, &(EvtCfgV17_pcst->adMeasure_au32[0]),
                                        (adOutputTable_u32 + 8uL));
#   endif
                    /* get start time */
                    Tstart_u32 = Mcu_Rb_GetSysTicks();

                    /* check trigger can be written. repeat until it can be written or timeout */
                    do
                    {
                        /* lock in MultiCore and SingleCore system necessary */
                        SchM_Enter_rba_Distab_SvbbTrigger();

                        /* Read Trigger and check */
                        if ( *Trigger_pu8 == 0u )
                        {
                            /* Trigger free and can be written */
                            *Trigger_pu8 = TriggerValue_u8;
                            stTrigger_u32 = 1uL;
                            /* write Etks trigger */
                            /* Pinless Trigger on ETK-S: ctTrig_u32 starts from 1 like in a2l file, Trigger_u8 start from 0 */
                            rba_Etks_Trigger(EvtCfgStackV17_st.Trigger_u16 - 1u);
                        }

                        /* get current timestamp */
                        Tcurrent_u32 = Mcu_Rb_GetSysTicks();

                        /* lock in MultiCore and SingleCore system neccessary */
                        SchM_Exit_rba_Distab_SvbbTrigger();

                        /* exit loop if timeout or trigger could be set */
                    } while ( ((Tcurrent_u32 - Tstart_u32) < Tmin_cu32) && (stTrigger_u32 != 1uL) );

                    if ( stTrigger_u32 != 1uL )
                    {
                        /* return error timeout */
                        retval_u32 = RBA_DISTAB_SVBB_ERR_TIMEOUT;
                    }
                    else
                    {
                        /* return trigger could be set after coping measurements */
                        retval_u32 = RBA_DISTAB_SVBB_OK;
                    }
                }
            }
        }
    }
    return retval_u32;
}
/* (RBA_DISTAB_SVBB_ENABLE == STD_ON) */
#  endif

/* (RBA_DISTAB_TYPE == RBA_DISTAB_V17) */
# endif

#define  RBA_DISTAB_STOP_SEC_CODE
#include RBA_DISTAB_MEMMAP_H

/* RBA_DISTAB_ENABLE */
#endif

/*! @} */

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
