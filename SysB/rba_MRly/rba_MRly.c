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


/**
 * \rba_comp rba_MRly
 * \ingroup SysB
 * \brief Scheduling of main relay
 *  @{
 */

/*
***************************************************************************************************
* Includes
***************************************************************************************************
*/


#include "rba_MRly.h"

#include "Mcu.h"                        /* Timer */

#include "rba_MRly_Prv.h"
#include "rba_MRly_PBcfg.h"
#include "SchM_rba_MRly.h"              /* rba_MRly_MainFunction */
#ifdef RBA_MRLY_CFG_DEV_ERROR_DETECT
#include "Det.h"

// error ids
    #define RBA_MRLY_DET_ERROR_NULL_POINTER       (0)    //!< NULL POINTER ERROR

#endif
/*
 ***************************************************************************************************
 * Processes
 ***************************************************************************************************
 */


#define RBA_MRLY_START_SEC_CODE
#include RBA_MRLY_MEMMAP_H
/**
 * @brief Initialization of rba_MRly
 * @ingroup grp_Proc_Init
 *
 * @param *PbConfig_pcst pointer of type rba_MRly_ConfigType to main relay post build configuration structure
 * Must be called in EcuM_AL_DriverInitOne
 * Must be called after initialization of rba_T15 and rba_SyC
 * @warning Initialization is not reentrant. Before the initialization is not finished return values of public interfaces are invalid.
 *
 */
FUNC(void, AUTOMATIC) rba_MRly_Init(const rba_MRly_ConfigType *const PbConfig_cpcst)
{
    /* Save active post build configuration pointer */
    rba_MRly_PBcfg_Init(PbConfig_cpcst);
    rba_MRly_Ctrl_Ini();
    rba_MRly_Sens_Simd_Ini();
    rba_MRly_Sens_Measd_Ini();
    rba_MRly_Diag_Ini();
}

/**
 * @brief Cyclical process of rba_MRly
 * @ingroup grp_Proc_Cycl
 *
 * Process must be scheduled every 10ms. Must be scheduled after rba_T15 and rba_SyC.
 *
 */
FUNC(void, AUTOMATIC) rba_MRly_MainFunction(void)
{
    rba_MRly_Ctrl_Proc_10ms();
    rba_MRly_Sens_Simd_Proc_10ms();
    rba_MRly_Sens_Measd_Proc_10ms();
    rba_MRly_Sens_Proc_10ms();
    rba_MRly_Diag_Proc_10ms();
}


/*
 ***************************************************************************************************
 * APIs
 ***************************************************************************************************
 */

/*
 * @brief Start debounce
 *
 * @param deb_pst       Pointer to debounce structure
 * @param direction_e   Active direction (rba_MRly_Deb_DirectionHiLo_e or rba_MRly_Deb_DirectionLoHi_e
 *
 * Function stores current CPU time and choose debounce direction.\n
 * If rba_MRly_Deb_DirectionHiLo_e was choosen the debounce time deb_pst->DebHiLo_u64 is active\n
 * If rba_MRly_Deb_DirectionLoHi_e was choosen the debounce time deb_pst->DebLoHi_u64 is active\n
 */
FUNC(void, AUTOMATIC) rba_MRly_DebStart(rba_MRly_Deb_tst *deb_pst, rba_MRly_Deb_Direction_ten direction_e)
{

    if(deb_pst == NULL_PTR)
    {
        #ifdef RBA_MRLY_CFG_DEV_ERROR_DETECT
        Det_ReportError(RBA_MRLY_MODULE_ID, RBA_MRLY_INSTANCE_ID, RBA_MRLY_DEBSTART_SERVICE_ID,
                RBA_MRLY_DET_ERROR_NULL_POINTER);
        #endif
    }

    else
    {
        /* Store current deb_pst value */
        deb_pst->Val_u64 = Mcu_Rb_GetSysTime();

        /* Set direction */
        deb_pst->DebDirection_e = direction_e;
    }
}

/*
 * @brief Check if debounce time has elapsed
 *
 * @param Pointer to debounce structure
 * @return TRUE if debounce time has elapsed
 *
 * Function checks if selected debounce time has elapsed
 */
FUNC(boolean, AUTOMATIC) rba_MRly_DebElapsed(const rba_MRly_Deb_tst  *const deb_cpcst)
{

   rba_BswSrv_uint64 _diff_u64 = 0;
   rba_BswSrv_uint64 _debounceTime_u64;
   boolean _retVal_b = FALSE;


   if(deb_cpcst == NULL_PTR)
   {
       #ifdef RBA_MRLY_CFG_DEV_ERROR_DETECT
       Det_ReportError(RBA_MRLY_MODULE_ID, RBA_MRLY_INSTANCE_ID, RBA_MRLY_DEBELAPSED_SERVICE_ID,
               RBA_MRLY_DET_ERROR_NULL_POINTER);
       #endif
   }

   else
   {
       /* New time - old time*/
       _diff_u64 = Mcu_Rb_GetSysTime() - deb_cpcst->Val_u64;

       /* Select debounce time */
       _debounceTime_u64 = (deb_cpcst->DebDirection_e == rba_MRly_Deb_DirectionHiLo_e) ? deb_cpcst->DebHiLo_u64 : deb_cpcst->DebLoHi_u64;

       /* Timer elapsed? */
       _retVal_b = (boolean)(_diff_u64 > _debounceTime_u64) ? TRUE : FALSE;
   }
    return _retVal_b;
}

/*
 * @brief Check if debounce time has elapsed
 *
 * @param Pointer to debounce structure
 * @param hiLo_u32 => Debounce time Hi=>Lo in [ms]
 * @param loHi_u32 => Debounce time Lo=>Hi in [ms]
 *
 * Function stores debounce time in structure
 */
FUNC(void, AUTOMATIC) rba_MRly_DebSetTimes(rba_MRly_Deb_tst *deb_pst, uint32 hiLo_u32, uint32 loHi_u32)
{

    if(deb_pst == NULL_PTR)
    {
        #ifdef RBA_MRLY_CFG_DEV_ERROR_DETECT
        Det_ReportError(RBA_MRLY_MODULE_ID, RBA_MRLY_INSTANCE_ID, RBA_MRLY_DEBSETTIMES_SERVICE_ID,
                RBA_MRLY_DET_ERROR_NULL_POINTER);
        #endif
    }

    else
    {
        deb_pst->DebHiLo_u64 = MCU_RB_MS_TO_TICKS(hiLo_u32);
        deb_pst->DebLoHi_u64 = MCU_RB_MS_TO_TICKS(loHi_u32);
    }
    return;
}


#define RBA_MRLY_STOP_SEC_CODE
#include RBA_MRLY_MEMMAP_H

//! @}

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/

