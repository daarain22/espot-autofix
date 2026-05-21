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
#include "rba_Reg.h" /* required by rba_Etks_Prv.h */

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


#include "rba_Etks_Prv.h"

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
#define RBA_ETKS_START_SEC_VAR_CLEARED_8
#include "rba_Etks_MemMap.h"
uint8 rba_Etks_stHandshake_u8;
#define RBA_ETKS_STOP_SEC_VAR_CLEARED_8
#include "rba_Etks_MemMap.h"
/*
 *********************************************************************
 * used functions
 *********************************************************************
 */

#ifdef RBA_ETKS_ENABLE

#define RBA_ETKS_START_SEC_CODE
#include "rba_Etks_MemMap.h"
/*!
 ***************************************************************************************************
 * \brief rba_Etks_GetNewMailboxParams - Call Mailbox periodically and check for new state of MC_READY, RP_Ready and ES.. connection.
 *
 * \param[in,out]   no parameters used (void)
 * \return          lowest 8 bits of ETK-Mailbox, if ETK has written COMDATA. otherwise it is 0
 ***************************************************************************************************
 */
uint32 rba_Etks_GetNewMailboxParams(void)
{

    uint32 regHandshake_u32;   /* value of JTAG-Communication register (ifx: CBS.COMDATA, jdp: JDC.JIN_IPS) */
    uint32 ProtocolType_u32;
    uint32 MailboxParameter_u32 = 0;


	#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
	{
		regHandshake_u32 = CBS.COMDATA;                   /* Get COMDATA-Register, which is used for ETK-Handshake */
		CBS.IOSR |= (uint32)(1uL << (uint32)RBA_REG_CBS_IOSR_CW_ACK_POS);  /* Show ETK-S that ECU has read COMDATA */
	}
	#elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
	{
		regHandshake_u32 = rba_Etks_GetJInIps();                   /* Get JDC.JIN_IPS-Register, which is used for ETK-Handshake */
	}
	#else
	#    error "Machine family not supported"
	#endif
    /* 2nd Handshake stage 1 */
    if ((rba_Etks_stHandshake_u8 & RBA_ETKS_ST_HANDSHAKE_2NDFINISHING) != RBA_ETKS_ST_HANDSHAKE_2NDFINISHING)
    {
        ProtocolType_u32 = regHandshake_u32 & 0xFF000000u; /* 0x01 = ETK-Handshake   */

        // ETK-Protocol used in COMDATA?
        if (ProtocolType_u32 == (uint32)(RBA_ETKS_HANDSHAKE << RBA_ETKS_HANDSHAKE_POS))
        {
            uint32 EtkIsPresent_u32;

            // ETKS_is_present set in Comdata ?
            EtkIsPresent_u32 = regHandshake_u32 & (uint32) (0x1uL << (uint32)RBA_ETKS_ETKS_PRESENT_POS);
            if (EtkIsPresent_u32 != 0u)
            {
                // Get Parameter from ETK-Mailbox
                MailboxParameter_u32   = regHandshake_u32 & 0x0000000FFu;
            }

            /* write Handshake pattern */
            #if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
            {
                /* MISRA RULE 11.3 VIOLATION: cast is required by register interface. Address of rba_MemLay_CompRefDs0_u64 has to be written to register defined by protocol */
                /* MR12 11.4 VIOLATION: cast is required by register interface. Address of rba_MemLay_CompRefDs0_u64 has to be written to register defined by protocol */
                CBS.COMDATA  = (uint32) &rba_MemLay_CompRefDs0_u64;  // Address must match to Codecheck-Adress in A2L --> rba_MemLay_CompRefDs0_u64 instead of rba_MemLay_CompIdDs0Ref_u64 is used
            }
            #elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
            {
                #if (RBA_ETKS_LFASTSUPPORT == STD_ON)

                /* Disable SMPU if requested */
                if ( (regHandshake_u32 & (0x1ul << RBA_ETKS_LFAST_REQUEST_POS)) != 0)
                {
                    /* Call rba_Mpu_DisableSMPU to disable SMPU */
                    rba_Mpu_DisableCrossbarMpu();
                    /* Set LFAST state in global variable */
                    rba_Etks_Prv_stActive_u8 |= RBA_ETKS_ST_LFAST;
                }

                #endif
                /* MISRA RULE 11.3 VIOLATION: cast is required by register interface */
                /* MR12 11.4 VIOLATION: cast is required by register interface. Address of rba_MemLay_CompRefDs0_u64 has to be written to register defined by protocol */
                JDC.JOUT_IPS = (uint32) &rba_MemLay_CompRefDs0_u64;  // Address must match to Codecheck-Adress in A2L --> rba_MemLay_CompRefDs0_u64 instead of rba_MemLay_CompIdDs0Ref_u64 is used
            }
            #else
            # error "Machine family not supported"
            #endif
            /* Handshake started, Set state to 2. Stage to finish handshake */
            rba_Etks_stHandshake_u8 |= (uint8)RBA_ETKS_ST_HANDSHAKE_2NDFINISHING;
            /* Clear Bit for 2. Try, could be that a 2nd Handshake was already done. But the Bit is an interesting info to store it for analysis */
            rba_Etks_stHandshake_u8 &= (uint8)(~(RBA_ETKS_ST_HANDSHAKE_2NDRETRY));
        }
    }
    /* 2nd Handshake stage 2 */
    else
    {
        /* Timeout about 2.5ms is not necessary at this point because it will be wait for a 100ms timecycle to check comdata or JIN again */
        if (regHandshake_u32 == 0u)
        {
			#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
		    /* Re-read all variables */
            RBA_BSWSRV_SET_SEQUENCE_POINT();
            JDC.JOUT_IPS = 0;                    // Finish ETK Handshake
            /* Re-read all variables */
            RBA_BSWSRV_SET_SEQUENCE_POINT();
			#endif
            /* signal that 2. Handshake done */
            rba_Etks_stHandshake_u8 |= (uint8) RBA_ETKS_ST_HANDSHAKE_2NDDONE;
            /* Switch back to stage 1 */
            rba_Etks_stHandshake_u8 &= (uint8) (~(RBA_ETKS_ST_HANDSHAKE_2NDFINISHING));
        }
        else
        {
            /* Clear JOUT or COMDATA at least after 200ms */
            if ((rba_Etks_stHandshake_u8 & RBA_ETKS_ST_HANDSHAKE_2NDRETRY) == RBA_ETKS_ST_HANDSHAKE_2NDRETRY)
            {
                #if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
                CBS.IOSR |= (uint32) (1uL << (uint32)RBA_REG_CBS_IOSR_CW_ACK_POS);
                /* Re-read all variables */
                RBA_BSWSRV_SET_SEQUENCE_POINT();
                CBS.COMDATA  = 0; // Finish ETK Handshake
                RBA_BSWSRV_SET_SEQUENCE_POINT();

                #elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

                /* Re-read all variables */
                RBA_BSWSRV_SET_SEQUENCE_POINT();
                JDC.JOUT_IPS = 0; // Finish ETK Handshake
                /* Re-read all variables */
                RBA_BSWSRV_SET_SEQUENCE_POINT();
                #else
                #    error "Machine family not supported"
                #endif
                /* signal that 2. Handshake done */
                rba_Etks_stHandshake_u8 |= (uint8)RBA_ETKS_ST_HANDSHAKE_2NDDONE;
                /* Switch back to stage 1 */
                rba_Etks_stHandshake_u8 &= (uint8)(~(RBA_ETKS_ST_HANDSHAKE_2NDFINISHING));

            }
            /* Handshake not finished yet. Set state to clear JOUT or COMDATA at least after 200ms */
            rba_Etks_stHandshake_u8 |= (uint8) RBA_ETKS_ST_HANDSHAKE_2NDRETRY;
        }
    }
    return MailboxParameter_u32;
}
/* only for JDP and only if header RBA_REG_JDC_H was included previously */
#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1) && defined(RBA_REG_JDC_JIN_IPS_JIN_IPSDATA_POS)
/**
 \api
 ***************************************************************************************************
 * rba_Etks_GetJInIps - Get current value of JIN_IPS
 *
 * This function is only needed for JDP controller
 * JIN_IPS must be read twice to ensure, that the correct value is got.
 * Between these two read-acceses there must be at least 2 ? instruction cycles of CPU-clock.
 *
 *
 * \param   no parameters used (void)
 * \return  JIN_IPS
 *
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

uint32 rba_Etks_GetJInIps(void)
{
    uint32 JinRead_u32;
    uint32 JinReadVerify_u32;

    do
    {
        JinRead_u32 = JDC.JIN_IPS;
        // at least two clock-cycles between two reads must be available.
        // If there are multible CPU-clocks, the number of clock-cycles is unknown, therefore 10 nops are added
        RBA_BSWSRV_NOP();
        RBA_BSWSRV_NOP();
        RBA_BSWSRV_NOP();
        RBA_BSWSRV_NOP();
        RBA_BSWSRV_NOP();
        RBA_BSWSRV_NOP();
        RBA_BSWSRV_NOP();
        RBA_BSWSRV_NOP();
        RBA_BSWSRV_NOP();
        RBA_BSWSRV_NOP();
        JinReadVerify_u32 = JDC.JIN_IPS;
    }
    while (JinReadVerify_u32 != JinRead_u32);


    return JinRead_u32;
}
/* (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1) */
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
