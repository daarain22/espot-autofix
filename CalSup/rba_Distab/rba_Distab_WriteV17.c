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

#ifdef RBA_DISTAB_ENABLE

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
#define RBA_DISTAB_START_SEC_CODE
#include RBA_DISTAB_MEMMAP_H

# if (RBA_DISTAB_TYPE == RBA_DISTAB_V17)
/**
 ***************************************************************************************************
 * rba_Distab_WriteV17 - copy measurement data
 *
 * copy measurement data
 *
 * \param   const uint32   Index to Event config in Event list
 * \return  uint32
 * \retval  0:    Distab did not send data to tool: Distab inactive or buggy
 * \retval  else: Distab succesfully processed
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
void rba_Distab_WriteV17(const uint32 Index_cu32)
{
    const rba_Distab_EvtCfgV17_tst *EvtCfgV17_pcst;
    uint32 stActive_u32;
    /* check Etks is active */
    if (rba_Etks_IsActive() != 0u )
    {
        stActive_u32 = rba_Distab_EvtList_cau32[Index_cu32] & 0x1uL; /* LSB contains state */
        if (stActive_u32 == 0x1uL)
        {
            /* MISRA RULE 11.3 VIOLATION: Cast must place here. Address is written by Etks.
             * MR12 RULE 11.4 VIOLATION: Cast must place here. Address is written by Etks.
             * Array is defined as array of uint32 because structure has to support
             * header information as well as the addresses */
            EvtCfgV17_pcst = (rba_Distab_EvtCfgV17_tst*) (rba_Distab_EvtList_cau32[Index_cu32] & (~(0x1uL)));
            if (EvtCfgV17_pcst != NULL_PTR)
            {
                rba_Distab_EvtCfgV17_tst EvtCfgStackV17_st;
                uint32 adOutputTable_u32;
                /* only leading 128 bit = 4*32 bit of structure are copied by intention! */
                /* MISRA RULE 11.4 VIOLATION: Cast must place here. Copy routine is using 32Bit std types as parameter*/
                /* MR12 RULE 11.3 VIOLATION: Cast must place here. Copy routine is using 32Bit std types as parameter*/
                rba_Distab_Copy128((uint32*)&EvtCfgStackV17_st, (const uint32*)EvtCfgV17_pcst);
                /* use local copy to prevent additional read accesses */
                /* Check TDM Bit set */
                if (( EvtCfgStackV17_st.Config_u8 & RBA_DISTAB_DISTAB17_CONFIG_TDM ) != RBA_DISTAB_DISTAB17_CONFIG_TDM)
                {
                    /* Distab17 measurement */
                    adOutputTable_u32 = EvtCfgStackV17_st.adOutputTable_u32;
                    if ( adOutputTable_u32 != 0uL )
                    {
                        /* set coping is started to ECU status*/
                        /* MISRA RULE 11.3 VIOLATION: Cast must place here. Address is written by Etks.
                         * MR12 RULE 11.4 VIOLATION: Cast must place here. Address is written by Etks.
                         * Array is defined as array of uint32 because structure has to support header information
                         * as well as the addresses */
                        ((rba_Distab_EvtOutputV17_tst*)adOutputTable_u32)->EcuStatus_u32 = 1uL;

                        /* Copy measurements */
#  if (RBA_DISTAB_ASMCOPY_ENABLE == STD_ON)
                        rba_Distab_CopyV17Asm( &EvtCfgStackV17_st, &(EvtCfgV17_pcst->adMeasure_au32[0]),
                                               (adOutputTable_u32 + 8uL));
#  else
                        rba_Distab_CopyV17( &EvtCfgStackV17_st, &(EvtCfgV17_pcst->adMeasure_au32[0]),
                                            (adOutputTable_u32 + 8uL));
#  endif

                        rba_Distab_WriteTrigger (EvtCfgStackV17_st.Trigger_u16);

                        /* set coping is done to ECU status*/
                        /* MISRA RULE 11.3 VIOLATION: Cast must place here. Address is written by Etks.
                         * MR12 RULE 11.4 VIOLATION: Cast must place here. Address is written by Etks.
                         * Array is defined as array of uint32 because structure has to support header information
                         * as well as the addresses */
                        ((rba_Distab_EvtOutputV17_tst*)adOutputTable_u32)->EcuStatus_u32 = 0uL;
                    }
                }
                else
                {
                    rba_Distab_WriteTrigger (EvtCfgStackV17_st.Trigger_u16);
                }
            }
        }
    }
    return;
}
/**
 ***************************************************************************************************
 * rba_Distab_WriteTrigger - trigger measurement
 *
 * Call depends on trigger value rba_Etks_Trigger for HW trigger or
 * write trace trigger if trigger value is greater then RBA_DISTAB_ECU_ID
 *
 * \param   uint16   trigger value
 * \return  void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
void rba_Distab_WriteTrigger (uint16 Trigger_u16)
{
#  if (RBA_DISTAB_TBM_ENABLE == STD_ON)
    /* check trace trigger or HW trigger */
    if (Trigger_u16 > RBA_DISTAB_ECU_ID)
    {
        /* write trace trigger */
        rba_Distab_TBMTrigger_u32 = Trigger_u16 - RBA_DISTAB_ECU_ID;
    }
    else
#  endif
    {
        /* write Etks trigger */
        if (Trigger_u16 > 0u)
        {
            /* Pinless Trigger on ETK-S: ctTrig_u32 starts from 1 like in a2l file, Trigger_u8 start from 0 */
            rba_Etks_Trigger(Trigger_u16 - 1u);
        }
    }
    return;
}

/* (RBA_DISTAB_TYPE == RBA_DISTAB_V17) */
# endif

#define RBA_DISTAB_STOP_SEC_CODE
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
