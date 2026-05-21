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

/**
 ***************************************************************************************************
 * \file
 ***************************************************************************************************
 */

/**
 * \addtogroup rba_Gtm
 *  @{
 */


/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "rba_Gtm.h"
#include "rba_Gtm_Cfg_Prv.h"

#define RBA_GTM_START_SEC_CODE_NORMAL
#include "rba_Gtm_MemMap.h"
Std_ReturnType rba_Gtm_GetMcsIdx (rba_Gtm_McsId_ten const idChan_cen,
                                  uint8*            const ptrUnitVal_cpu8,
                                  uint8*            const ptrChVal_cpu8)
{
    Std_ReturnType xRet = E_NOT_OK;
#if ( RBA_GTM_NUM_MCSIDS > 0 )
    uint8_least    idxUnit_qu8;
    uint8_least    idxCh_qu8;
    if ( idChan_cen < RBA_GTM_NUM_MCSIDS_E )
    {
        idxUnit_qu8 = rba_Gtm_McsRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxMcs_u8;
        idxCh_qu8   = rba_Gtm_McsRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxChan_u8;
        // check for valid channel index (< 0xFF!)
        if ( (idxUnit_qu8 < RBA_GTM_NUM_MCS_MODULES) && (idxCh_qu8 < RBA_GTM_NUM_MCS_CHANS) )
        {
            *ptrUnitVal_cpu8 = (uint8)idxUnit_qu8;      // write unit value
            *ptrChVal_cpu8   = (uint8)idxCh_qu8;        // write channel value
            xRet             = E_OK;                    // set status
        }
    }
#else
    (void)idChan_cen;
    (void)ptrUnitVal_cpu8;
    (void)ptrChVal_cpu8;
#endif
    return xRet;
}

Std_ReturnType rba_Gtm_GetMcsModNum (rba_Gtm_McsId_ten const idChan_cen,
                                     uint8*            const ptrIdxVal_cpu8)
{
    Std_ReturnType xRet = E_NOT_OK;
#if ( RBA_GTM_NUM_MCSIDS > 0 )
    uint8_least    idxVal_qu8;
    if ( idChan_cen < RBA_GTM_NUM_MCSIDS_E )
    {
        idxVal_qu8 = rba_Gtm_McsRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxMcs_u8;
        // check for valid channel index, e.g. if MCS 0 .. 3 RBA_GTM_NUM_MCS_MODULES = 4
        if ( idxVal_qu8 < RBA_GTM_NUM_MCS_MODULES )
        {
            *ptrIdxVal_cpu8 = (uint8)idxVal_qu8;       // write value
            xRet            = E_OK;                    // set status
        }
    }
    return xRet;
#else
    (void)idChan_cen;
    (void)ptrIdxVal_cpu8;
#endif
}

Std_ReturnType rba_Gtm_GetMcsChanNum (rba_Gtm_McsId_ten const idChan_cen,
                                      uint8*            const ptrIdxVal_cpu8)
{
    Std_ReturnType xRet = E_NOT_OK;
#if ( RBA_GTM_NUM_MCSIDS > 0 )
    uint8_least    idxVal_qu8;
    if ( idChan_cen < RBA_GTM_NUM_MCSIDS_E )
    {
        idxVal_qu8 = rba_Gtm_McsRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxChan_u8;
        // check for valid channel index, e.g. if TIM 0 .. 3 RBA_GTM_NUM_TIM_MODULES = 4
        if ( idxVal_qu8 < RBA_GTM_NUM_MCS_CHANS )
        {
            *ptrIdxVal_cpu8 = (uint8)idxVal_qu8;       // write value
            xRet            = E_OK;                    // set status
        }
    }
#else
    (void)idChan_cen;
    (void)ptrIdxVal_cpu8;
#endif
    return xRet;
}



Std_ReturnType rba_Gtm_EnableMcsCh (rba_Gtm_McsId_ten const idChan_cen)
{
    Std_ReturnType xRet = E_NOT_OK;
#if ( RBA_GTM_NUM_MCSIDS > 0 )
    uint8_least numMcs_qu8;
    uint8_least numCh_qu8;
    if ( idChan_cen < RBA_GTM_NUM_MCSIDS_E )
    {
        // get data from look-up table
        numMcs_qu8 = rba_Gtm_McsRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxMcs_u8;
        numCh_qu8  = rba_Gtm_McsRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxChan_u8;
        // check for valid module & channel index
        if ( (numMcs_qu8 < RBA_GTM_NUM_MCS_MODULES) && (numCh_qu8 < RBA_GTM_NUM_MCS_CHANS) )
        {
            // set EN bit in CTRL register
            GTM.MCS[numMcs_qu8].CH[numCh_qu8].CTRL |= 1uL << RBA_REG_GTM_MCSx_CHy_CTRL_EN_POS;
            xRet                                   = E_OK;
        }
    }
#else
    (void)idChan_cen;
#endif
    return xRet;
}

Std_ReturnType rba_Gtm_DisableMcsCh (rba_Gtm_McsId_ten const idChan_cen)
{
    Std_ReturnType xRet = E_NOT_OK;
#if ( RBA_GTM_NUM_MCSIDS > 0 )
    uint8_least numMcs_qu8;
    uint8_least numCh_qu8;
    if ( idChan_cen < RBA_GTM_NUM_MCSIDS_E )
    {
        // get data from look-up table
        numMcs_qu8 = rba_Gtm_McsRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxMcs_u8;
        numCh_qu8  = rba_Gtm_McsRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxChan_u8;
        // check for valid module & channel index
        if ( (numMcs_qu8 < RBA_GTM_NUM_MCS_MODULES) && (numCh_qu8 < RBA_GTM_NUM_MCS_CHANS) )
        {
            // reset EN bit in CTRL register
            // GTM-IP-137: do this in a loop until bit is actually cleared
            do
            {
                GTM.MCS[numMcs_qu8].CH[numCh_qu8].CTRL = 0;      // writing zero according to GTM-IP-137
                // now set the two bits CAT & CWT according to manual
#if (MCU_RB_MACHINE_DEV == MCU_RB_ST_UC1_DEV3PLUS_ALL)
                GTM.MCS[numMcs_qu8].GC.CAT = 1u << (RBA_REG_GTM_MCSx_CAT_CAT0_POS + numCh_qu8);
                GTM.MCS[numMcs_qu8].GC.CWT = 1u << (RBA_REG_GTM_MCSx_CWT_CWT0_POS + numCh_qu8);
#else
                GTM.MCS[numMcs_qu8].GC.RST = (   (1uL << (RBA_REG_GTM_MCSx_RST_CAT0_POS + numCh_qu8))
                                               | (1uL << (RBA_REG_GTM_MCSx_RST_CWT0_POS + numCh_qu8))
                                             );
#endif
                Mcu_Rb_WaitNop(8);
            } while ( (GTM.MCS[numMcs_qu8].CH[numCh_qu8].CTRL & (0x1uL << RBA_REG_GTM_MCSx_CHy_CTRL_EN_POS)) != 0u );
            // return E_OK
            xRet = E_OK;
        }
    }
#else
    (void)idChan_cen;
#endif
    return xRet;
}


Std_ReturnType rba_Gtm_ResetMcsCh (rba_Gtm_McsId_ten const idChan_cen)
{
    Std_ReturnType xRet = E_NOT_OK;
#if ( RBA_GTM_NUM_MCSIDS > 0 )
    uint8_least numMcs_qu8;
    uint8_least numCh_qu8;
    if ( idChan_cen < RBA_GTM_NUM_MCSIDS_E )
    {
        // get data from look-up table
        numMcs_qu8 = rba_Gtm_McsRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxMcs_u8;
        numCh_qu8  = rba_Gtm_McsRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxChan_u8;
        // check for valid module & channel index
        if ( (numMcs_qu8 < RBA_GTM_NUM_MCS_MODULES) && (numCh_qu8 < RBA_GTM_NUM_MCS_CHANS) )
        {
            xRet = E_OK;
            // set reset bit
            // in order not to affect other channels no r-m-w is used here
            // writing a '0' has no effect in other bitfields of RST register
#if (MCU_RB_MACHINE_DEV == MCU_RB_ST_UC1_DEV3PLUS_ALL)
            GTM.MCS[numMcs_qu8].GC.RESET = 1u << numCh_qu8;
#else
            GTM.MCS[numMcs_qu8].GC.RST = 1u << numCh_qu8;
#endif
            // restore IRQ mode
#if ( MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1 )
            GTM.MCS[numMcs_qu8].CH[numCh_qu8].IRQ_MODE = 0x2;
#endif
            // restore original R5 and R7 init settings
            GTM.MCS[numMcs_qu8].CH[numCh_qu8].R5 = rba_Gtm_McsCfg_acst[rba_Gtm_idxPbVar][numMcs_qu8].xChan_ast[numCh_qu8].dataR5_u32;
            GTM.MCS[numMcs_qu8].CH[numCh_qu8].R7 = rba_Gtm_McsCfg_acst[rba_Gtm_idxPbVar][numMcs_qu8].xChan_ast[numCh_qu8].dataR7_u32;
        }
    }
#else
    (void)idChan_cen;
#endif
    return xRet;
}



Std_ReturnType rba_Gtm_GetPtrToMcsVars (rba_Gtm_McsId_ten const idChan_cen,
                                        void**            const ptrVar_cppv)
{
    Std_ReturnType xRet = E_NOT_OK;
#if ( RBA_GTM_NUM_MCSIDS > 0 )
    uint16           numOffs_u16;
    uint8_least      numMcs_qu8;
    uint32           adRet_u32 = (uint32)&GTM.REV;         // GTM base address, offset 0x0!
    if ( idChan_cen < RBA_GTM_NUM_MCSIDS_E )
    {
        // get data from look-up table
        numMcs_qu8  = rba_Gtm_McsRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxMcs_u8;
        numOffs_u16 = rba_Gtm_McsRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].offsVars_u16;
        // check for valid channel index
        if ( numMcs_qu8 < RBA_GTM_NUM_MCS_MODULES )
        {
            // add MCS module offset
            adRet_u32    += ( RBA_GTM_MCS0_MEMORY_OFFS + (numMcs_qu8 * RBA_GTM_MCSx_RAM_OFFS) );
            // add internal offset of storage structure
            adRet_u32    += 4u * numOffs_u16;
            /* MISRA RULE 11.3 VIOLATION: this is a pointer to different kind of structures */
            *ptrVar_cppv  = (void*)adRet_u32;        // write value
            xRet          = E_OK;                    // set status
        }
    }
#else
    (void)idChan_cen;
    (void)ptrVar_cppv;
#endif
    return xRet;
}


Std_ReturnType rba_Gtm_GetMcsChVarOffs (rba_Gtm_McsId_ten const idChan_cen,
                                        volatile uint32 * const ptrVal_cpvu32)
{
    Std_ReturnType xRet = E_NOT_OK;
#if ( RBA_GTM_NUM_MCSIDS > 0 )
    uint8_least    numMcs_qu8;
    uint8_least    numCh_qu8;
    if ( idChan_cen < RBA_GTM_NUM_MCSIDS_E )
    {
        // get data from look-up table
        numMcs_qu8  = rba_Gtm_McsRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxMcs_u8;
        numCh_qu8   = rba_Gtm_McsRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxChan_u8;
        // check for valid channel index
        if ( (numMcs_qu8 < RBA_GTM_NUM_MCS_MODULES) && (numCh_qu8 < RBA_GTM_NUM_MCS_CHANS) )
        {
            *ptrVal_cpvu32 = rba_Gtm_McsCfg_acst[rba_Gtm_idxPbVar][numMcs_qu8].xChan_ast[numCh_qu8].dataR5_u32;
            xRet           = E_OK;                    // set status
        }
    }
#else
    (void)idChan_cen;
    (void)ptrVal_cpvu32;
#endif
    return xRet;
}


Std_ReturnType rba_Gtm_GetPtrToMcsChArrs (rba_Gtm_McsId_ten const idChan_cen,
                                          uint32            const offsArr_u32,
                                          uint32**          const ptrArr_cppu32)
{
    Std_ReturnType xRet = E_NOT_OK;
#if ( RBA_GTM_NUM_MCSIDS > 0 )
    uint8_least    numMcs_qu8;
    // check parameters idChan_cen & offsArr_u32
    if ( (idChan_cen < RBA_GTM_NUM_MCSIDS_E) && (offsArr_u32 > 0u) )
    {
        numMcs_qu8   = rba_Gtm_McsRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxMcs_u8;
        // check for valid channel index
        if ( numMcs_qu8 < RBA_GTM_NUM_MCS_MODULES )
        {
            /* MISRA RULE 11.3 VIOLATION: this is necessary to calculate an address in MCS RAM  */
            //                         GTM.MCS0 RAM address + MCS module offset                    + array offset
            *ptrArr_cppu32 = (uint32*)((uint32)&GTM.MCS_MEM + (numMcs_qu8 * RBA_GTM_MCSx_RAM_OFFS) + offsArr_u32);
            xRet           = E_OK;
        }
    }
#else
    (void)idChan_cen;
    (void)offsArr_u32;
    (void)ptrArr_cppu32;
#endif
    return xRet;
}



#define RBA_GTM_STOP_SEC_CODE_NORMAL
#include "rba_Gtm_MemMap.h"


/** @} */

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
