/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\rba_Etks$
 * $Class_____:C$
 * $Name______:rba_Etks_Lfast$
 * $Variant___:AR40.3.0.0$
 * $Revision__:4$
 **********************************************************************************************************************
</BASDKey>*/

/*!
 * \rba_comp rba_Etks
 *  @{
 */
/*-------------------------------------------------------------------------------------------------------------------*
 * Includes
 *-------------------------------------------------------------------------------------------------------------------*/

#include "rba_Etks.h"

#include "rba_MemLay.h"
#include "rba_Etks_Prv.h"

#ifdef RBA_ETKS_ENABLE

/* Supported devices are checked with rba_Etks_EcucProc.pm. In Dev1 Builds RBA_ETKS_ENABLE is not configured */
#if (RBA_ETKS_LFASTSUPPORT == STD_ON)

#include "rba_Reg.h"
#include "Mcu.h"
#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
#include RBA_REG_MC_CGM_H  /* Enable Clock register for LFAST module */
#include RBA_REG_LFAST_H   /* LFAST register header */
#endif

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

/*
 *********************************************************************
 * used functions
 *********************************************************************
 */
/* LFAST support only with JDP uC */
#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

#define RBA_ETKS_START_SEC_CODE
#include "rba_Etks_MemMap.h"

/**
 ***************************************************************************************************
 * rba_Etks_LfastEnable -  Enables LFAST module for ETK-S.
 *
 * Function initializes clock register for LFAST Module, PLL, the LFAST module 0 and 1.
 *
 * \param   void
 * \return  no return value
 * \retval  void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
void rba_Etks_LfastEnable(void)
{
    uint32 Slcr_u32;

    /* Setup clock for LFAST module */
    /* Select clock source external crystal
        (MC_CGM.AC1_SC)
    ---------------------------
    | 0 - 3 | 4 - 7  | 8 - 31 |
    |   0   | SELCTL |   0    |
    ---------------------------
    */
    MC_CGM.AC1_SC  = 0x1 << RBA_REG_MC_CGM_AC1_SC_SELCTL_POS; /* external crystal is now clock source for LFAST */
    /* set clock divider clock source external crystal
        (MC_CGM.AC1_DC0)
    ----------------------------------
    | 0  | 1 - 9 | 10 - 15 | 16 - 31 |
    | DE |   0   |   DIV   |    0    |
    ----------------------------------
    */
    MC_CGM.AC1_DC0 = 0x80010000; /* 20MHz/(1+1)=10MHz */
    /* reset LFAST module allows multiple usage of the function, because some registers allow only one access after reset */
    /*
        (LFAST_0.MCR)
    --------------------------------------------------------------------------------------------------------
    | 0 - 6 |   7    | 8 - 14 |  15   |   16  |  17  |  18  | 19 - 26 |   27   | 28 - 29 |   30   |   31   |
    |   0   | IPGDBG |   0    | LSSEL | DRFEN | RXEN | TXEN |    0    | TXARBD |    0    | DRFRST | DATAEN |
    --------------------------------------------------------------------------------------------------------
    */
    LFAST_0.MCR = 0x1 << RBA_REG_LFAST_0_MCR_DRFRST_POS;
    /* wait until reset is performed */
    while( (LFAST_0.MCR & (RBA_REG_LFAST_0_MCR_DRFRST_POS)) == (0x1 << RBA_REG_LFAST_0_MCR_DRFRST_POS))
    {}
    /* r15 cycles for data rate change of TX */
    /*
        (LFAST_0.RCDCR)
    ------------------------------
    | 0 - 11 | 12 - 15 | 16 - 31 |
    |   0    | DRCNT   |    0    |
    ------------------------------
    */
    LFAST_0.RCDCR = 0xf << RBA_REG_LFAST_0_RCDCR_DRCNT_POS;

    /* wait times for wake up and sleep */
    /*
        (LFAST_0.SLCR)
    ----------------------------------------------------------
    | 0 - 7 | 8 - 11 | 12 - 15 | 16 - 23 | 24 - 27 | 28 - 31 |
    | HSCNT |   0    |  LSCNT  | HWKCNT  |    0    |  LWKCNT |
    ----------------------------------------------------------
    */
    /* LVDS Parameter
     HSCNT_def    0x2C
     LSCNT_def    0xF
     HWKCNT_def   0x2C
     LWKCNT_def   0xF
    */
    Slcr_u32  = 0x2C << RBA_REG_LFAST_0_SLCR_HSCNT_POS;
    Slcr_u32 |= 0xF  << RBA_REG_LFAST_0_SLCR_LSCNT_POS;
    Slcr_u32 |= 0x2C << RBA_REG_LFAST_0_SLCR_HWKCNT_POS;
    Slcr_u32 |= 0xF  << RBA_REG_LFAST_0_SLCR_LWKCNT_POS;
    LFAST_0.SLCR = Slcr_u32;

    /* PLL config */
    /* Address of Register 0xFFFD803C
        (LFAST_0.PLLCR)
    ---------------------------------------------------------------------------------------------------------
    | 0 - 2  | 3 - 13 |    14   |  15   |   16   | 17 - 18 | 19 - 20 | 21 - 22 |   23   | 24 - 29 | 30 - 31 |
    | IPTMOD |   0    |  SWPOFF | SWPON | REFINV | LPCFG   |    0    | PLCKCW  | FDIVEN | PLCKCW  | PLCKCW  |
    ---------------------------------------------------------------------------------------------------------
    */
    /* shutdown PLL */
    LFAST_0.PLLCR = 0x20000;
    /* configure PLL */
    LFAST_0.PLLCR = 0x667C;
    /* start PLL */
    LFAST_0.PLLCR = 0x1667C;

    /* wait till PLL is ready. Loop wait for 19-20us */
    while((LFAST_0.PLLLSR & 0x00010000)==0)
    {} 

    /* reset LFAST_1 module */
    LFAST_1.MCR = 0x1 << RBA_REG_LFAST_1_MCR_DRFRST_POS;
    /* wait until reset is performed */
    while( (LFAST_1.MCR & (RBA_REG_LFAST_1_MCR_DRFRST_POS)) == (0x1 << RBA_REG_LFAST_1_MCR_DRFRST_POS))
    {}

    /* 15 cycles for data rate change of TX */
    /* DRCNT = 0xf */
    /*
        (LFAST_1.RCDCR)
    ------------------------------
    | 0 - 11 | 12 - 15 | 16 - 31 |
    |   0    | DRCNT   |    0    |
    ------------------------------
    */
    LFAST_1.RCDCR = 0xf << RBA_REG_LFAST_1_RCDCR_DRCNT_POS; // 0xF lsh 16

    /* wait times for wake up and sleep LFAST_1*/
    LFAST_1.SLCR = Slcr_u32;

    /* LFAST LVDS Control Register */

    /* LFAST Bus Selected LVTXOP = 0??? Why not 1  */
    /*
        (LFAST_1.LCR)
    -------------------------------------------------------------------------------------
    | 0 - 7 |    8   |    9    |   10   |    11   |    12   |   13   |   14    |   15   |
    |   0   | SWWKLD | SWSLPLD | SWWKLR | SWSLPLR | SWOFFLD | SWONLD | SWOFFLR | SWONLR |
    -------------------------------------------------------------------------------------
    ----------------------------------------------------------------------------------------------
    |    16   |   17   |    18   |   19   |   20   | 21 - 25 | 26 - 28 |   29   |   30   |   31  |
    | LVRXOFF | LVTXOE | SWSLPLD | TXCMUX | LVRFEN | LVLPEN  | LVRXOP  | LVTXOP | LVCKSS | LVCKP |
    ----------------------------------------------------------------------------------------------
    */
    LFAST_1.LCR = 0x5028;

    /* Switch of IPG debug mode  IPGDBG = 0 */
    /* TX Arbiter enable         TXARBD = 0 */
    /* enable data TX and RX     DATAEN = 1 */
    /* DRFEN still 1                        */
    /* RXEN = 1                             */    
    /* LFAST_1 is running in slave mode, TXEN not writeable */

    /* Configure Ping register */
    /*
        (LFAST_1.PICR)
    -------------------------------------------------
    | 0 - 14 |   15   |    16   | 17 - 23 | 24 - 31 |
    |   0    | PNGREQ | PNGAUTO |    0    | PNGAUTO
    -------------------------------------------------
    */
    LFAST_1.PICR = 0x8055;
    /* End sleep mode of LD/LR */
    LFAST_1.LCR = 0xA05028;
    /*
        (LFAST_1.MCR)
    --------------------------------------------------------------------------------------------------------
    | 0 - 6 |   7    | 8 - 14 |  15   |   16  |  17  |  18  | 19 - 26 |   27   | 28 - 29 |   30   |   31   |
    |   0   | IPGDBG |   0    | LSSEL | DRFEN | RXEN | TXEN |    0    | TXARBD |    0    | DRFRST | DATAEN |
    --------------------------------------------------------------------------------------------------------
    */
    /* Enable LFAST module */
    LFAST_1.MCR = 0xC001; 

    return;
}

#define RBA_ETKS_STOP_SEC_CODE
#include "rba_Etks_MemMap.h"

/* (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1) */
#endif

/* RBA_ETKS_LFASTSUPPORT */
#endif
/* RBA_ETKS_ENABLE */
#endif

/*! @} */

/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.3.0.0; 4     14.07.2014 AWL2SI
*   Add init of LFAST_1.SLCR
* 
* AR40.3.0.0; 3     09.07.2014 AWL2SI
*   Update after Review
* 
* AR40.3.0.0; 2     07.07.2014 AWL2SI
*   Remove tabs
* 
* AR40.3.0.0; 1     04.07.2014 AWL2SI
*   update from ETAS regarding init of LFAST
* 
* AR40.3.0.0; 0     27.06.2014 AWL2SI
*   
* 
* $
**********************************************************************************************************************
</BASDKey>*/

