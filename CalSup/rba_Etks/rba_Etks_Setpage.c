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
 * \rba_comp rba_Etks
 *  @{
 */

/*-------------------------------------------------------------------------------------------------------------------*
 * Includes
 *-------------------------------------------------------------------------------------------------------------------*/

#include "rba_Etks.h"
#include "rba_Eec.h"
#include "rba_BswSrv.h"
#include "Mcu.h"

#include "rba_Reg.h"
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
#include RBA_REG_SCU_H
#include RBA_REG_OVC_H
#include RBA_REG_EMEM_H
#elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
#include RBA_REG_PFLASH_H /* contains cal remap = overlay registers */
#endif

#include "rba_MemLay.h"

#if (RBA_ETKS_DEV_ERROR_DETECT == STD_ON)
#include "Det.h"
#endif

#include "rba_Etks_Prv.h"

#ifdef RBA_ETKS_ENABLE
/*
 *********************************************************************
 * Defines
 *********************************************************************
 */

/*
 *********************************************************************
 * Variables
 *********************************************************************
 */


#define RBA_ETKS_START_SEC_ETKS_INITRAM
#include "rba_Etks_MemMap.h"
/* ETK-Mailbox */
volatile rba_Etks_Mailbox_tst rba_Etks_Mailbox_st;

/* Page, that is selected at the moment */
uint8 rba_Etks_CurrentPage_u8;
#define RBA_ETKS_STOP_SEC_ETKS_INITRAM
#include "rba_Etks_MemMap.h"

#define RBA_ETKS_START_SEC_ETKS_INITOMDRAM
#include "rba_Etks_MemMap.h"
/* "Overlay modify description" Structure */
rba_Etks_Omd_tst rba_Etks_Omd_st;
#define RBA_ETKS_STOP_SEC_ETKS_INITOMDRAM
#include "rba_Etks_MemMap.h"

/*
 *********************************************************************
 * used functions
 *********************************************************************
 */

#define RBA_ETKS_START_SEC_CODE
#include "rba_Etks_MemMap.h"

/**
 ***************************************************************************************************
 * rba_Etks_SetReferencePage -  function to switch to reference page.
 *
 * function to set the active calibration page.
 * Must only be called, if rba_Etks_Prv_stActive_u8 is not 0.
 *
 * \param   void
 * \return  no return value
 * \retval  void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
void rba_Etks_SetReferencePage(void)
{
    rba_Etks_EnableOverlayRegions(0);
}

/**
 ***************************************************************************************************
 * rba_Etks_SetWorkingPage -  function to switch to working page.
 *
 * function to set the active calibration page.
 * Must only be called, if rba_Etks_Prv_stActive_u8 is not 0.
 *
 * \param   void
 * \return  Mailbox Result
 * \retval  RBA_ETKS_MAILBOX_WP_ACKNOWLEGE: OMD processed
 * \retval  RBA_ETKS_MAILBOX_WP_ERROR:      OMD invalid
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
uint32 rba_Etks_SetWorkingPage(void)
{
    uint32 stMailBox_u32        = RBA_ETKS_MAILBOX_WP_ERROR;

    /* Check, if Omd is valid */
    if (rba_Etks_OmdIsValid(&rba_Etks_Omd_st) == 1uL)
    {
        /* Omd is valid --> Process Omd */

        // Set selected OVC-registers
        uint32 regOsel_u32;
        regOsel_u32 = rba_Etks_Omd_st.OmdBody_st.ActivateEmuHandle_u32;
        rba_Etks_EnableOverlayRegions(regOsel_u32);

        /* Set state information */
        stMailBox_u32           = RBA_ETKS_MAILBOX_WP_ACKNOWLEGE;
        rba_Etks_CurrentPage_u8 = RBA_ETKS_WP_ACTIVE;
    }

    return stMailBox_u32;
}

/**
 ***************************************************************************************************
 * rba_Etks_ModifyOverlayConfig -  function to modify overlay configuration
 *
 * Overlay configuration of RABR, OTAR, OSEL is changed according to definition provided by INCA
 * Must only be called, if rba_Etks_Prv_stActive_u8 is not 0.
 *
 * \param   void
 * \return  Mailbox Result
 * \retval  RBA_ETKS_MAILBOX_MOD_ACKNOWLEGE: OMD processed
 * \retval  RBA_ETKS_MAILBOX_MOD_ERROR:      OMD invalid
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
uint32 rba_Etks_ModifyOverlayConfig(void)
{
    uint32 stMailBox_u32 = RBA_ETKS_MAILBOX_MOD_ERROR;

    /* Check, if Omd is valid */
    if (rba_Etks_OmdIsValid(&rba_Etks_Omd_st) != 0uL)
    {
        uint32 EmuHandle_u32;

        stMailBox_u32 = RBA_ETKS_MAILBOX_MOD_ACKNOWLEGE;

        #if (RBA_ETKS_EMUHANDLEMETHOD == RBA_ETKS_EMUHANDLEMETHOD_OMDV1)
        EmuHandle_u32   = rba_Etks_Omd_st.OmdBody_st.ModifyEmuHandle_u32;
        #else
        EmuHandle_u32   = rba_Etks_Omd_st.OmdBody_st.ConfigureEmuHandle_u32;
        #endif

        if (EmuHandle_u32 != 0uL)
        {
            // Allocate Tile-Config
            {
                // ToDo: set Tileconfig depending on MOD
                /* MR12 RULE 7.2 VIOLATION: Suffix u or uL cannot be used because the same macro in used in Linker.inv file.
                   These suffix are not allowed there */
                if(rba_Eec_AllocateCalRam((uint32)RBA_MEMLAY_EDRAM_START) != (uint32)RBA_MEMLAY_EDRAM_START)
                {
                    /* break on invalid configuration: ED-RAM is not completely available */
                    /* e.g. used by trace */
                    RBA_BSWSRV_DEBUG_HALT();
                }
            }

            /*******************************************************/
            // Update Emu handle(s) activation, if WP is active
            if (rba_Etks_CurrentPage_u8 == RBA_ETKS_WP_ACTIVE)
            {
                uint32 regOsel_u32;
                regOsel_u32 = rba_Etks_Omd_st.OmdBody_st.ActivateEmuHandle_u32;
                rba_Etks_EnableOverlayRegions(regOsel_u32);
            }

            /********************************************/
            /* modify EMU-Handles that shall be changed */
            {
                uint32 ctHandle_u32 = 0;
                while (EmuHandle_u32 != 0uL)
                {
                    //Is the lowest Bit set?
                    #if (RBA_ETKS_EMUHANDLEMETHOD == RBA_ETKS_EMUHANDLEMETHOD_OMDV2)
                    if( (EmuHandle_u32 & 0x01u) == 0x01u)
                    {
                        /* set overlay region */
                        rba_Etks_SetOverlayRegions(&rba_Etks_Omd_st.OmdBody_st.OmdEmuHandle_ast[ctHandle_u32], ctHandle_u32);
                    }
                    #else
                    if( (EmuHandle_u32 & 0x01u) == 0x01u)
                    {
                        // Bit is set --> Handle shall be changed

                        #if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)

                        // Set OTAR for all CPU
                        uint32 regOtar_u32 = 0x0FFFFFE0u & rba_Etks_Omd_st.OmdBody_st.TargetAddress_au32[ctHandle_u32];
                        RBA_ETKS_SET_ALL_OVC(OVR[ctHandle_u32].OTAR, regOtar_u32);

                        #elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
                        /* write of any WORD* register deactivates the corresponding register set */
                        RBA_ETKS_SET_ALL_PFLASH(PFCRD[ctHandle_u32].WORD0, rba_Etks_Omd_st.OmdBody_st.TargetAddress_au32[ctHandle_u32]);

                        #else
                        #error "Machine family not supported"
                        #endif
                    }
                    #endif

                    // delete lowest bit
                    EmuHandle_u32 = EmuHandle_u32 >> 1u;

                    // increment index
                    ctHandle_u32 ++;
                }
            }
        }
    }
    return stMailBox_u32;
}

/**
 ***************************************************************************************************
 * rba_Etks_PageSwitch_Proc -  function to set the active calibration page.
 *
 * function to set the active calibration page according to information written by ETK-S.
 *
 * \param   void
 * \return  no return value
 * \retval  void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
void rba_Etks_PageSwitch_Proc(void)
{
    if(rba_Etks_IsActive() != 0uL)
    {
        uint32 Page_u32 = rba_Etks_Mailbox_st.Page_u32;

        if(Page_u32 == RBA_ETKS_MAILBOX_WP_REQUEST)
        {
            /* working page requested */
            rba_Etks_Mailbox_st.Page_u32 = rba_Etks_SetWorkingPage();
        }
        else if(Page_u32 == RBA_ETKS_MAILBOX_RP_REQUEST)
        {
            /* reference page requested */
            rba_Etks_SetReferencePage();
            rba_Etks_Mailbox_st.Page_u32 = RBA_ETKS_MAILBOX_RP_ACKNOWLEGE;
            rba_Etks_CurrentPage_u8      = RBA_ETKS_RP_ACTIVE;
        }
        else if(Page_u32 == RBA_ETKS_MAILBOX_MOD_REQUEST)
        {
            /* Modification of overlay configuration requested */
            rba_Etks_Mailbox_st.Page_u32 = rba_Etks_ModifyOverlayConfig();
        }
        else
        {
            /* No valid request: do nothing */
        }
    }
    return;
}

#define RBA_ETKS_STOP_SEC_CODE
#include "rba_Etks_MemMap.h"

/* RBA_ETKS_ENABLE */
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

