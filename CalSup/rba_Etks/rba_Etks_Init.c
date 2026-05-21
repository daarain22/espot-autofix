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
#include "Mcu.h"
#include "rba_Reg.h"
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
#  include RBA_REG_CBS_H
#  include RBA_REG_EMEM_H
#  include RBA_REG_OVC_H
#  include RBA_REG_SCU_H
#elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
#  include RBA_REG_PFLASH_H /* contains cal remap = overlay registers */
#  include RBA_REG_JDC_H    /* contains JIN and JOUT (JTAG communication register) */
# if (RBA_ETKS_LFASTSUPPORT == STD_ON)
#  include "rba_Mpu_rba_Etks.h" /* Neccessary to disable SMPU for LFAST */
# endif
#endif
#include "rba_Eec.h"
#include "rba_BswSrv.h"
#include "rba_MemLay.h"
#include "rba_Etks_Prv_CalPrms.h"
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
#define RBA_ETKS_START_SEC_PROTRAM_8
#include "rba_Etks_MemMap.h"
uint8           rba_Etks_Prv_stActive_u8; /* 0== ETKS is not available, 1==ETKS is available */
#define RBA_ETKS_STOP_SEC_PROTRAM_8
#include "rba_Etks_MemMap.h"

#define RBA_ETKS_START_SEC_ETKS_INITRAM
#include "rba_Etks_MemMap.h"
uint32          rba_Etks_tiStart_u32;
uint32          rba_Etks_tiBetweenInit_u32;

/* Ready pattern is written here by ETK-S */
volatile uint32 rba_Etks_stToolStart_vu32;

/* Pattern is used internally to detect, if Code in Ecu was changed since last reset. e.g. by flashing via prof
  Only if this pattern is matching a start on WorkingPage is possible */
volatile rba_MemLay_uint64_t rba_Etks_CompRefDs0_vu64;

/* Pattern is written by Inca. Ecu has to check, if it is matching to Compref before switching to RP */
volatile rba_MemLay_uint64_t rba_Etks_CodeCheckPatternWp_vu64;

/* Pattern is written periodically by ECU. Inca destroys it periodically.
   Inca uses this pattern to detect, if Code in flash matches to WP/RP in INCA database */
volatile rba_MemLay_uint64_t rba_Etks_CodeCheckPatternRam_vu64;

/* global variable to save last Mailbox-state */
uint8 rba_Etks_MailboxParameter_u8;
#define RBA_ETKS_STOP_SEC_ETKS_INITRAM
#include "rba_Etks_MemMap.h"



#ifdef RBA_ETKS_DEBUG_SIZE
#  define RBA_ETKS_START_SEC_ETKS_INITRAM
#  include "rba_Etks_MemMap.h"
rba_Etks_Debug_tst  rba_Etks_Debug_ast[RBA_ETKS_DEBUG_SIZE];
uint32              rba_Etks_ctDebug_u32;
#  define RBA_ETKS_STOP_SEC_ETKS_INITRAM
#  include "rba_Etks_MemMap.h"
#endif

/*
 *********************************************************************
 * used functions
 *********************************************************************
 */

#define RBA_ETKS_START_SEC_CODE
#include "rba_Etks_MemMap.h"

/**
 ***************************************************************************************************
 * rba_Etks_FirstInit - First part of initialization of EtkS in _main.
 *
 * First part of initialization of EtkS in _main.
 *
 * \param   no parameters used (void)
 * \return  no return (void)
 * \retval  void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
void rba_Etks_FirstInit(void)
{
    #ifndef RBA_MEMLAY_EDRAM_START
    #error "RBA_ETKS requires EDRAM to be present!"
    #endif

    /* Important: Access to NOSERAP calibration data is only allowed before Dme_First_Init, */
    /* if there is no MemLay dataset link offset. This is ensured by the check above. */
    /* Execute EtkS detection only, if there is an Emulation device connected and EtkS detection */
    /* is not disabled by calibration value. */
    if((rba_Eec_EdRamAvailable() != 0uL) && (rba_Etks_stDisableDetection_C == 0u))
    {
        uint32 regHandshake_u32;   /* value of JTAG-Communication register (ifx: CBS.COMDATA, jdp: JDC.JIN_IPS) */
        uint32 ProtocolType_u32;

        #if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
        {
            regHandshake_u32 = CBS.COMDATA;                   /* Get COMDATA-Register, which is used for ETK-Handshake */
            CBS.IOSR |= (uint32)(1uL<<RBA_REG_CBS_IOSR_CW_ACK_POS);     /* Show ETK-S that ECU has read COMDATA */
        }
        #elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
        {
            regHandshake_u32 = rba_Etks_GetJInIps();                   /* Get JDC.JIN_IPS-Register, which is used for ETK-Handshake */
        }
        #else
        #    error "Machine family not supported"
        #endif

        ProtocolType_u32 = regHandshake_u32 & 0xFF000000uL; /* 0x01 = ETK-Handshake   */

        if (ProtocolType_u32 == (RBA_ETKS_HANDSHAKE << RBA_ETKS_HANDSHAKE_POS))
        {
            uint32 EtkIsPresent_u32 = regHandshake_u32 & (0x1uL << RBA_ETKS_ETKS_PRESENT_POS);
            if (EtkIsPresent_u32 != 0uL)
            {
                uint32 MailboxParameter_u32 = regHandshake_u32 & 0x0000FFFFuL;

                rba_Etks_Prv_stActive_u8 = RBA_ETKS_ST_ETKS; // Set Etks is available to global variable
                rba_Etks_CopyCodeCheckPattern(); // Copy CodeCheckPattern to ED-Ram

                // Check for PowerFail of Data
                if ( (MailboxParameter_u32 & (0x1uL<<RBA_ETKS_DATA_VALID_POS)) == 0uL)
                {
                    // -> PowerFail occurred

                    /* set EMEM tiles to calib mode for CPU->LMU->EMEM access. */
                    /* MR12 RULE 7.2 VIOLATION: Suffix u or uL cannot be used because the same macro in used in Linker.inv file.
                       These suffix are not allowed there */
                    if(rba_Eec_AllocateCalRam((uint32)RBA_MEMLAY_EDRAM_START) != (uint32)RBA_MEMLAY_EDRAM_START)
					{
						/* break on invalid configuration: ED-RAM is not completely available */
						/* e.g. used by trace */
						RBA_BSWSRV_DEBUG_HALT();
					}

                    /* init OMD and Display tables on power-fail */
                    /* MISRA RULE 11.3 VIOLATION: cast is required by function interface */
                    /* MR12 RULE 11.3, 11.5, 11.6 VIOLATION: cast is required by function interface.
                     * Linker Label is used. It is ensured that this linkerlabel has a 64Bit alignemnt */
                    rba_BswSrv_MemSet64((void*)__EDRAM_ETKS_START, (rba_BswSrv_uint64)0u, (uint32)__EDRAM_ETKS_SIZE );
                    /* initialise Edram after powerfail */
                    /* MISRA RULE 11.3 VIOLATION: cast is required by function interface */
                    /* MR12 RULE 11.3, 11.5, 11.6 VIOLATION: cast is required by function interface.
                     * Linker Label is used. It is ensured that this linkerlabel has a 64Bit alignemnt */
                    rba_BswSrv_MemSet64((void*)__EDRAM_DYN0_START, (rba_BswSrv_uint64)0u, (uint32)__EDRAM_DYN0_SIZE );
                }
                else
                {
                    // -> No PowerFail occurred
                    // Set OMD?

                    /* initialize handshake variables in RBA_ETKS_START_SEC_ETKS_INITRAM in any case */
                    rba_Etks_stToolStart_vu32  = 0uL;   // Reset wait Pattern
                    #if (RBA_ETKS_CALWUP_ENABLE == STD_ON)
                    rba_Etks_stCalWupTool_vu32 = 0uL;   // Reset KeepAlive pattern
                    #endif
                }
				
				#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
				/* open OCDS unit that trigger register are usable */
				rba_Etks_OpenOCDS();
				#endif

				#if ((RBA_ETKS_LFASTSUPPORT == STD_ON) && (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1))
				/* Enable LFAST module */
				rba_Etks_LfastEnable();
				/* Disable SMPU if requested */
				if ( (regHandshake_u32 & (0x1ul << RBA_ETKS_LFAST_REQUEST_POS)) != 0)
				{
					/* Call rba_Mpu_DisableSMPU to disable SMPU */
					rba_Mpu_DisableCrossbarMpu();
					/* Set LFAST state in global variable */
					rba_Etks_Prv_stActive_u8 |= RBA_ETKS_ST_LFAST;
				}
				#endif
                // Save MailboxParameter_u32 to detect pending configuration of MC/RP
                rba_Etks_MailboxParameter_u8 = (uint8) MailboxParameter_u32;
            }

            // Check, if Code was changed since last init (e.g. because of Prof)
            if(rba_Etks_CompRefDs0_vu64 != rba_MemLay_CompIdDs0Ref_u64)
            {
                // -> Code change detected, because rba_MemLay_CompIdDs0Ref_u64 is changed since last init

                /* Code to clear FixCalRam (adaptive calibration values) removed because this is done by rba_Eec_FirstInit after code change */

                rba_Etks_Mailbox_st.StartPage_u32 = 0;
                rba_Etks_Mailbox_st.Page_u32      = RBA_ETKS_MAILBOX_RP_ACKNOWLEGE; // Inform inca, that RP is set
                rba_Etks_CurrentPage_u8           = RBA_ETKS_RP_ACTIVE;
                rba_Etks_CompRefDs0_vu64          = rba_MemLay_CompIdDs0Ref_u64;    // Save new Compatibility ID
            }

            /* This call is also the sequence point before end of phase 2 */
            rba_Etks_SetReferencePage();

           
            /* end of phase 2: no further access to shared resources allowed */
            #if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
            {
                /* MISRA RULE 11.3 VIOLATION: cast is required by register interface. Address of rba_MemLay_CompRefDs0_u64 has to be written to register defined by protocol */
                /* MR12 RULE 11.4, 11.6 VIOLATION: cast is required by register interface. Address of rba_MemLay_CompRefDs0_u64 has to be written to register defined by protocol */
                CBS.COMDATA  = (uint32) &rba_MemLay_CompRefDs0_u64;  // Address must match to Codecheck-Address in A2L --> rba_MemLay_CompRefDs0_u64 instead of rba_MemLay_CompIdDs0Ref_u64 is used
            }
            #elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
            {
                /* MISRA RULE 11.3 VIOLATION: cast is required by register interface */
                /* MR12 RULE 11.4, 11.6 VIOLATION: cast is required by register interface. Address of rba_MemLay_CompRefDs0_u64 has to be written to register defined by protocol */
                JDC.JOUT_IPS = (uint32) &rba_MemLay_CompRefDs0_u64;  // Address must match to Codecheck-Address in A2L --> rba_MemLay_CompRefDs0_u64 instead of rba_MemLay_CompIdDs0Ref_u64 is used
            }
            #else
            #    error "Machine family not supported"
            #endif

            /* Save start time for CalWup detection */
            rba_Etks_tiStart_u32 = Mcu_Rb_GetSysTicks();
            rba_Etks_stHandshake_u8 = RBA_ETKS_ST_HANDSHAKE_FIRSTINIT;
        }
    }
    return;
}



/**
 ***************************************************************************************************
 * rba_Etks_Init - Initialize etks driver.
 *
 * Initialize etks driver.
 *
 * \param   no parameters used (void)
 * \return  no return (void)
 * \retval  void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
void rba_Etks_Init(void)
{
    uint32 Page_u32;

    if(rba_Etks_IsActive() != 0uL)
    {

        /**************************************************/
        /* Last Step of ETK-Handshake                     */

        /* wait until CBS.COMDATA is erased by ETK-S */
        uint32 tiStart_u32 = Mcu_Rb_GetSysTicks();
        /* Calculate time between rba_Etks_FirstInit and rba_Etks_Init */
        rba_Etks_tiBetweenInit_u32 = MCU_RB_TICKS_TO_US((uint32)(tiStart_u32 - rba_Etks_tiStart_u32));

        #if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
        while(    (CBS.COMDATA  != 0uL)
               && ((Mcu_Rb_GetSysTicks() - tiStart_u32) <= MCU_RB_US_TO_TICKS(RBA_ETKS_HANDSHAKE_WAIT4COMDATA))
             )
        {
            /* Show ETK-S that ECU has read COMDATA */
            CBS.IOSR |= (1uL << RBA_REG_CBS_IOSR_CW_ACK_POS);
        }

        /********************/
        /* activate Overlay */
        Mcu_Rb_ResetEndInitSfty();
        SCU.OVCENABLE = (1uL << (uint32)MCU_RB_NR_OF_AVL_CORES) - 1uL;
        Mcu_Rb_SetEndInitSfty();

        /**************************************************/
        /* initialize OMASK, RABR and OTAR-Register for all CPUs */
        #if (RBA_ETKS_EMUHANDLEMETHOD == RBA_ETKS_EMUHANDLEMETHOD_OMDV2)
        if (rba_Etks_OmdIsValid(&rba_Etks_Omd_st) != FALSE)
        {
            uint32 ctOvc_u32;
            uint32 numEmuHandle_u32 = rba_Etks_Omd_st.OmdBody_st.NumEmuHandles_u32;

            for (ctOvc_u32 = 0; ctOvc_u32 < numEmuHandle_u32; ctOvc_u32++)
            {
                /* set overlay region */
                rba_Etks_SetOverlayRegions(&rba_Etks_Omd_st.OmdBody_st.OmdEmuHandle_ast[ctOvc_u32], ctOvc_u32);
            }
        }
        #else
        {
            uint32 regOmask_u32;
            uint32 regRabr_u32;
            uint32 ctOvc_u32;
            uint32 stOmdValid_u32 = 0;

            // calculate register values for OMASK and OTAR
            regOmask_u32  = (uint32)( ~((uint32)RBA_MEMLAY_ETKS_OVERLAY_SIZE-1uL)) & 0x0FFFFFFFuL; // calculate Size of Overlay region

            // Set EMEM as Overlay
            regRabr_u32   = (7uL<<RBA_REG_OVC_RABRx_OMEM_POS) | (RBA_MEMLAY_ETKS_OVERLAY_START  & 0x003FFFE0uL); // calculate Address in ED-RAM of Overlay region
			if (rba_Etks_OmdIsValid(&rba_Etks_Omd_st) != 0uL)
			{
				stOmdValid_u32 = 1;
			}
            for (ctOvc_u32 = RBA_MEMLAY_NUM_OVERLAY_ETKS_START; ctOvc_u32 < RBA_MEMLAY_NUM_OVERLAY_ETKS; ctOvc_u32++)
            {
                // Set Base Address (=Flash Address of Dataset)
                uint32 regOtar_u32;
                if (stOmdValid_u32 != 0uL)
                {
                    regOtar_u32 = rba_Etks_Omd_st.OmdBody_st.TargetAddress_au32[ctOvc_u32] & 0x0FFFFFE0uL;
                    RBA_ETKS_SET_ALL_OVC(OVR[ctOvc_u32].OTAR,  regOtar_u32);
                }
                RBA_ETKS_SET_ALL_OVC(OVR[ctOvc_u32].OMASK, regOmask_u32);
                RBA_ETKS_SET_ALL_OVC(OVR[ctOvc_u32].RABR,  regRabr_u32);

                regRabr_u32 += RBA_MEMLAY_ETKS_OVERLAY_SIZE;
            }
        }
        #endif

        #elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
        while(    (rba_Etks_GetJInIps() != 0uL)
               && ((Mcu_Rb_GetSysTicks() - tiStart_u32) <= MCU_RB_US_TO_TICKS(RBA_ETKS_HANDSHAKE_WAIT4COMDATA))
             )
        {

        }

        /********************/
        /* activate Overlay for all cores */
        RBA_ETKS_SET_ALL_PFLASH(PFCRDE, 0); /* Disable Overlay for all 32 overlay regions */
        {
            uint32 regPFCRCR_u32 = (1uL << RBA_REG_PFLASH_PFCRCR_GRMEN_POS) | /* Enable Overlay in general */
                                   (0uL << RBA_REG_PFLASH_PFCRCR_IRMEN_POS) | /* Enable Overlay only for data not for code */
                                   (0uL << RBA_REG_PFLASH_PFCRCR_SAFE_CAL_POS); /* manual is wrong here: bit is not inverted */ /* Calibration is not safety critical, all 32 overlay regions can be used */
            RBA_ETKS_SET_ALL_PFLASH(PFCRCR, regPFCRCR_u32);
        }

        /**************************************************/
        /* initialize OMASK, RABR and OTAR-Register for all CPUs */

        #if (RBA_ETKS_EMUHANDLEMETHOD == RBA_ETKS_EMUHANDLEMETHOD_OMDV2)
        if (rba_Etks_OmdIsValid(&rba_Etks_Omd_st) != 0uL)
        {
            uint32 ctOvc_u32;
            uint32 numEmuHandle_u32 = rba_Etks_Omd_st.OmdBody_st.NumEmuHandles_u32;

            for (ctOvc_u32 = 0; ctOvc_u32 < numEmuHandle_u32; ctOvc_u32++)
            {
                /* set overlay region */
                rba_Etks_SetOverlayRegions(&rba_Etks_Omd_st.OmdBody_st.OmdEmuHandle_ast[ctOvc_u32], ctOvc_u32);
            }
        }
        #else
        {
            uint32 regWORD2_u32;
            uint32 adRam_u32;
            uint32 ctOvc_u32;
            uint32 stOmdValid_u32 = 0;
            // calculate register value for bus master enable and overlay size
            regWORD2_u32 = 0xFFFF0000uL | (32u - rba_BswSrv_CountLeadingZero32(RBA_MEMLAY_ETKS_OVERLAY_SIZE - 1uL));

            // Set EMEM as Overlay
            adRam_u32 = RBA_MEMLAY_ETKS_OVERLAY_START; // calculate Adress in ED-RAM of Overlay region
			if (rba_Etks_OmdIsValid(&rba_Etks_Omd_st) != 0uL)
			{
				stOmdValid_u32 = 1;
			}
            for (ctOvc_u32 = RBA_MEMLAY_NUM_OVERLAY_ETKS_START; ctOvc_u32 < RBA_MEMLAY_NUM_OVERLAY_ETKS; ctOvc_u32++)
            {
                /* JDP: set the ovl registers */
                /* write of any WORD* register deactivates the corresponding register set */
                /* flash start address */
                if (stOmdValid_u32 != 0uL)
                {
                    RBA_ETKS_SET_ALL_PFLASH(PFCRD[ctOvc_u32].WORD0, rba_Etks_Omd_st.OmdBody_st.TargetAddress_au32[ctOvc_u32]);
                }
                /* calibration overlay RAM address */
                RBA_ETKS_SET_ALL_PFLASH(PFCRD[ctOvc_u32].WORD1, adRam_u32);
                /* bus master enable and overlay size */
                RBA_ETKS_SET_ALL_PFLASH(PFCRD[ctOvc_u32].WORD2, regWORD2_u32);

                adRam_u32 += RBA_MEMLAY_ETKS_OVERLAY_SIZE;
            }
        }
        #endif
        #else
        #    error "Machine family not supported"
        #endif

        /* Re-read all variables */
        RBA_BSWSRV_SET_SEQUENCE_POINT();

        /**************************************************/
        /* wait for ETK-S to finish initialisation        */
        {
            uint32 MailboxParameter_u32 = rba_Etks_MailboxParameter_u8;
            if (   ( ( (uint32)MailboxParameter_u32 & (1uL << RBA_ETKS_WAIT_FOR_MC_POS)) != 0uL)
                && ( ( (uint32)MailboxParameter_u32 & (1uL << RBA_ETKS_WAIT_FOR_RP_POS)) != 0uL)
               )
            {
                while( (rba_Etks_stToolStart_vu32 != RBA_ETKS_TOOL_START_READY) &&
                       ((Mcu_Rb_GetSysTicks() - rba_Etks_tiStart_u32) <= MCU_RB_MS_TO_TICKS(10uL))
                     )
                {
                }
            }
        }


        /* Re-read all variables */
        RBA_BSWSRV_SET_SEQUENCE_POINT();

        // Finish ETK Handshake
        #if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
        {
            CBS.IOSR   |= (1uL << RBA_REG_CBS_IOSR_CW_ACK_POS); // Show ETK-S that ECU has read COMDATA
            CBS.COMDATA = 0;                                // Finish ETK Handshake
        }
        #elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
        {
            JDC.JOUT_IPS = 0;  // Finish ETK Handshake
        }
        #else
        #    error "Machine family not supported"
        #endif

        /**************************/
        /* switch to default page */
        if (    (rba_Etks_CurrentPage_u8 == RBA_ETKS_WP_ACTIVE)
             && (rba_Etks_Mailbox_st.StartPage_u32 != RBA_ETKS_MAILBOX_RP_REQUEST)
           )
        {
            Page_u32 = rba_Etks_SetWorkingPage();  // Set Working page
        }
        else
        {
            /* rba_Etks_SetReferencePage() must be called for CalWup->Drive transition without reset */
            rba_Etks_SetReferencePage();
            Page_u32 = RBA_ETKS_MAILBOX_RP_ACKNOWLEGE;
            rba_Etks_CurrentPage_u8 = RBA_ETKS_RP_ACTIVE;
        }

        rba_Etks_Mailbox_st.Page_u32 = Page_u32;

		/* Init statemachine for 2. Handshake */
		rba_Etks_stHandshake_u8 = RBA_ETKS_ST_HANDSHAKE_1STDONE;
    }
    /* Init statemachine for Datafreeze */
    rba_EtkS_DataFreeze_Init();
    return;
}


/**
 ***************************************************************************************************
 * rba_Etks_OpenOCDS - Open OCDS unit for triggering.
 *
 * The function will open the OCDS unit of IFX uC that the trigger register can be used for triggering.
 *
 * \param   no parameters used (void)
 * \return  no return (void)
 * \retval  void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)

void rba_Etks_OpenOCDS(void)
{
    /* Check if OCDS is already enabled by debugger to avoid change of debugger settings */
	if (!rba_Reg_GetBit(CBS, OSTATE, OSTATE_OEN))
    {
        /* Not active, activate it
         * Write pattern to enable debugging (to OCS.OEC.PAT) */
        CBS.OEC = 0xA1;
        CBS.OEC = 0x5E;
        CBS.OEC = 0xA1;
        CBS.OEC = 0x5E;
        RBA_BSWSRV_IFX_DSYNC();
		/* set WDTSUS to 1, so that WDG does not get deactivated when activating OCDS */
        Mcu_Rb_ResetEndInit();
        CBS.OCNTRL |= 0x3000uL;
        Mcu_Rb_SetEndInit();
    }
}

#endif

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
