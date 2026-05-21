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
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
 </RBHead>*/

#include "Std_Types.h"
#include "cdshdg_gtmlib_prot.h"
#include "ignh.d"
#include "ignh.h"
#include "ignh_prot.h"
/* #include "ignh_cfg.h" */
#include "ignh_auxgtm.h"
#include "rba_Gtm.h"

#ifdef MDG1_SYNOPSYS
#include "tspi.h"
#include "cdrvtst.h"
#endif


#if (IGNH_ATOMIR_REMAP == 1)
/**********************************************************************************************************/
/* to be changed / extended according to configuration */
const uint8 IgnH_CylToChl_map_4Cyl_cau8[]= { 0x00, 0xFF, 0x01, 0xFF, 0x03, 0x02 };
const uint8 IgnH_CylToChl_map_6Cyl_cau8[]= { 0x00, 0x01, 0x02, 0x03, 0x04, 0x05 };
/**********************************************************************************************************/
const uint8* IgnH_CylToChl_map_pau8;
/* Initialize ATOM IR sources remapping table.
   Necessary in PVERs with calibratable number of cylinders, if different ATOM to chl number mapping
   in different number of cyl. configurations.
   [IR vector position cannot be changed by calibration!] */
void IgnH_InitIRMapTab(void)
{
/**********************************************************************************************************/
/* to be changed / extended according to configuration */
    if (Epm_numCyl == 4) {
        IgnH_CylToChl_map_pau8 = IgnH_CylToChl_map_4Cyl_cau8;
    } else if (Epm_numCyl == 6) {
        IgnH_CylToChl_map_pau8 = IgnH_CylToChl_map_6Cyl_cau8;
/**********************************************************************************************************/
    } else {
        RBA_BSWSRV_DEBUG_HALT();
    }
}
#endif

/* Prepared for shareable ISR calls from shared interrupt lines, as e.g. ATOMS:
   Test own event pending flag. If set, acknowledge and call respective ISR.
   If not set, break, do nothing.
   So we can call the different ISRs of a shared interrupt sequentially in the OS
   ISR wrapper process list! */
void IgnH_ChlIsrChl0(void);
void IgnH_ChlIsrChl0(void)
{
    uint8 MCSNo;
    uint8 MCSCh;
    uint8 chl=0u;
    uint32 pending_flg;

#ifdef MDG1_SYNOPSYS
    CDrvTst_TogglePortMeas();
#endif

    MCSNo = IgnH_ChlRes[chl].MCSNo;
    MCSCh = IgnH_ChlRes[chl].MCSCh;
    pending_flg = GTM.MCS[MCSNo].CH[MCSCh].IRQ_EN;
    pending_flg = pending_flg & GTM.MCS[MCSNo].CH[MCSCh].IRQ_NOTIFY;
    /* do ISR, if event pending && IR enabled */
    if (pending_flg)
    {
        GTM.MCS[MCSNo].CH[MCSCh].IRQ_NOTIFY = RBA_CDD_MCS_CHL_IRQ_NOTIFY_MCS;
        IgnH_ChlIsr(chl);
#ifdef MDG1_SYNOPSYS
        CDrvTst_TogglePortMeas();
#endif
    }
}
#if (NUMCYLMAX_SY > 1)
void IgnH_ChlIsrChl1(void);
void IgnH_ChlIsrChl1(void)
{
    uint8 MCSNo;
    uint8 MCSCh;
    uint8 chl=1u;
    uint32 pending_flg;

#ifdef MDG1_SYNOPSYS
    CDrvTst_TogglePortMeas();
#endif

    MCSNo = IgnH_ChlRes[chl].MCSNo;
    MCSCh = IgnH_ChlRes[chl].MCSCh;
    pending_flg = GTM.MCS[MCSNo].CH[MCSCh].IRQ_EN;
    pending_flg = pending_flg & GTM.MCS[MCSNo].CH[MCSCh].IRQ_NOTIFY;
    /* do ISR, if event pending && IR enabled */
    pending_flg = GTM.MCS[MCSNo].CH[MCSCh].IRQ_NOTIFY;
    if (pending_flg)
    {
        GTM.MCS[MCSNo].CH[MCSCh].IRQ_NOTIFY = RBA_CDD_MCS_CHL_IRQ_NOTIFY_MCS;
        IgnH_ChlIsr(chl);
#ifdef MDG1_SYNOPSYS
        CDrvTst_TogglePortMeas();
#endif
    }
}
#endif
#if (NUMCYLMAX_SY > 2)
void IgnH_ChlIsrChl2(void);
void IgnH_ChlIsrChl2(void)
{
    uint8 MCSNo;
    uint8 MCSCh;
    uint8 chl=2u;
    uint32 pending_flg;

#ifdef MDG1_SYNOPSYS
    CDrvTst_TogglePortMeas();
#endif

    MCSNo = IgnH_ChlRes[chl].MCSNo;
    MCSCh = IgnH_ChlRes[chl].MCSCh;
    pending_flg = GTM.MCS[MCSNo].CH[MCSCh].IRQ_EN;
    pending_flg = pending_flg & GTM.MCS[MCSNo].CH[MCSCh].IRQ_NOTIFY;
    /* do ISR, if event pending && IR enabled */
    if (pending_flg)
    {
        GTM.MCS[MCSNo].CH[MCSCh].IRQ_NOTIFY = RBA_CDD_MCS_CHL_IRQ_NOTIFY_MCS;
        IgnH_ChlIsr(chl);
#ifdef MDG1_SYNOPSYS
        CDrvTst_TogglePortMeas();
#endif
    }
}
#endif
#if (NUMCYLMAX_SY > 3)
void IgnH_ChlIsrChl3(void);
void IgnH_ChlIsrChl3(void)
{
    uint8 MCSNo;
    uint8 MCSCh;
    uint8 chl=3u;
    uint32 pending_flg;

#ifdef MDG1_SYNOPSYS
    CDrvTst_TogglePortMeas();
#endif

    MCSNo = IgnH_ChlRes[chl].MCSNo;
    MCSCh = IgnH_ChlRes[chl].MCSCh;
    pending_flg = GTM.MCS[MCSNo].CH[MCSCh].IRQ_EN;
    pending_flg = pending_flg & GTM.MCS[MCSNo].CH[MCSCh].IRQ_NOTIFY;
    /* do ISR, if event pending && IR enabled */
    if (pending_flg)
    {
        GTM.MCS[MCSNo].CH[MCSCh].IRQ_NOTIFY = RBA_CDD_MCS_CHL_IRQ_NOTIFY_MCS;
        IgnH_ChlIsr(chl);
#ifdef MDG1_SYNOPSYS
        CDrvTst_TogglePortMeas();
#endif
    }
}
#endif
#if (NUMCYLMAX_SY > 4)
void IgnH_ChlIsrChl4(void);
void IgnH_ChlIsrChl4(void)
{
    uint8 MCSNo;
    uint8 MCSCh;
    uint8 chl=4u;
    uint32 pending_flg;

#ifdef MDG1_SYNOPSYS
    CDrvTst_TogglePortMeas();
#endif

    MCSNo = IgnH_ChlRes[chl].MCSNo;
    MCSCh = IgnH_ChlRes[chl].MCSCh;
    pending_flg = GTM.MCS[MCSNo].CH[MCSCh].IRQ_EN;
    pending_flg = pending_flg & GTM.MCS[MCSNo].CH[MCSCh].IRQ_NOTIFY;
    /* do ISR, if event pending && IR enabled */
    if (pending_flg)
    {
        GTM.MCS[MCSNo].CH[MCSCh].IRQ_NOTIFY = RBA_CDD_MCS_CHL_IRQ_NOTIFY_MCS;
        IgnH_ChlIsr(chl);
#ifdef MDG1_SYNOPSYS
        CDrvTst_TogglePortMeas();
#endif
    }
}
#endif
#if (NUMCYLMAX_SY > 5)
void IgnH_ChlIsrChl5(void);
void IgnH_ChlIsrChl5(void)
{
    uint8 MCSNo;
    uint8 MCSCh;
    uint8 chl=5u;
    uint32 pending_flg;

#ifdef MDG1_SYNOPSYS
    CDrvTst_TogglePortMeas();
#endif

    MCSNo = IgnH_ChlRes[chl].MCSNo;
    MCSCh = IgnH_ChlRes[chl].MCSCh;
    pending_flg = GTM.MCS[MCSNo].CH[MCSCh].IRQ_EN;
    pending_flg = pending_flg & GTM.MCS[MCSNo].CH[MCSCh].IRQ_NOTIFY;
    /* do ISR, if event pending && IR enabled */
    if (pending_flg)
    {
        GTM.MCS[MCSNo].CH[MCSCh].IRQ_NOTIFY = RBA_CDD_MCS_CHL_IRQ_NOTIFY_MCS;
        IgnH_ChlIsr(chl);
#ifdef MDG1_SYNOPSYS
        CDrvTst_TogglePortMeas();
#endif
    }
}
#endif
#if (NUMCYLMAX_SY > 6)
void IgnH_ChlIsrChl6(void);
void IgnH_ChlIsrChl6(void)
{
    uint8 MCSNo;
    uint8 MCSCh;
    uint8 chl=6u;
    uint32 pending_flg;

#ifdef MDG1_SYNOPSYS
    CDrvTst_TogglePortMeas();
#endif

    MCSNo = IgnH_ChlRes[chl].MCSNo;
    MCSCh = IgnH_ChlRes[chl].MCSCh;
    pending_flg = GTM.MCS[MCSNo].CH[MCSCh].IRQ_EN;
    pending_flg = pending_flg & GTM.MCS[MCSNo].CH[MCSCh].IRQ_NOTIFY;
    /* do ISR, if event pending && IR enabled */
    if (pending_flg)
    {
        GTM.MCS[MCSNo].CH[MCSCh].IRQ_NOTIFY = RBA_CDD_MCS_CHL_IRQ_NOTIFY_MCS;
        IgnH_ChlIsr(chl);
#ifdef MDG1_SYNOPSYS
        CDrvTst_TogglePortMeas();
#endif
    }
}
#endif
#if (NUMCYLMAX_SY > 7)
void IgnH_ChlIsrChl7(void);
void IgnH_ChlIsrChl7(void)
{
    uint8 MCSNo;
    uint8 MCSCh;
    uint8 chl=7u;
    uint32 pending_flg;

#ifdef MDG1_SYNOPSYS
    CDrvTst_TogglePortMeas();
#endif

    MCSNo = IgnH_ChlRes[chl].MCSNo;
    MCSCh = IgnH_ChlRes[chl].MCSCh;
    pending_flg = GTM.MCS[MCSNo].CH[MCSCh].IRQ_EN;
    pending_flg = pending_flg & GTM.MCS[MCSNo].CH[MCSCh].IRQ_NOTIFY;
    /* do ISR, if event pending && IR enabled */
    if (pending_flg)
    {
        GTM.MCS[MCSNo].CH[MCSCh].IRQ_NOTIFY = RBA_CDD_MCS_CHL_IRQ_NOTIFY_MCS;
        IgnH_ChlIsr(chl);
#ifdef MDG1_SYNOPSYS
        CDrvTst_TogglePortMeas();
#endif
    }
}
#endif

/* Chainable ISRs for shared interrupts:
   Check and acknowledge function specific event flag and call ISR only, if flag is set.
   Break otherwise.
   This way, we can chain the ISRs of different functions called on one shared interrupt. */
void IgnH_Chl0ATOMIR(void);
void IgnH_Chl0ATOMIR(void)
{
    uint32 pending_flg;
    uint8 ATOMNo;
    uint8 ATOMCh;
#if (IGNH_ATOMIR_REMAP == 1)
    uint8 chl = IgnH_CylToChl_map_pau8[0u];
    if (chl < Epm_numCyl)
    {
#else
    uint8 chl = 0u;
#endif

    ATOMNo = IgnH_ChlRes[chl].ATOMNo;
    ATOMCh = IgnH_ChlRes[chl].ATOMCh;
    pending_flg = GTM.ATOM[ATOMNo].CH[ATOMCh].IRQ_EN;
    pending_flg = pending_flg & GTM.ATOM[ATOMNo].CH[ATOMCh].IRQ_NOTIFY;
    /* do ISR, if event pending && IR enabled */
    if (pending_flg)
    {
        GTM.ATOM[ATOMNo].CH[ATOMCh].IRQ_NOTIFY = RBA_CDD_ATOM_CHL_IRQ_NOTIFY_CCU0_1TC;
        IgnH_ChlStrtDwlIsr(chl, (uint8)pending_flg);
#ifdef MDG1_SYNOPSYS
        CDrvTst_TogglePortMeas();
#endif
    }
#if (IGNH_ATOMIR_REMAP == 1)
    }
#endif
}
#if (NUMCYLMAX_SY > 1)
void IgnH_Chl1ATOMIR(void);
void IgnH_Chl1ATOMIR(void)
{
    uint32 pending_flg;
    uint8 ATOMNo;
    uint8 ATOMCh;
#if (IGNH_ATOMIR_REMAP == 1)
    uint8 chl = IgnH_CylToChl_map_pau8[1u];
    if (chl < Epm_numCyl)
    {
#else
    uint8 chl = 1u;
#endif

    ATOMNo = IgnH_ChlRes[chl].ATOMNo;
    ATOMCh = IgnH_ChlRes[chl].ATOMCh;
    pending_flg = GTM.ATOM[ATOMNo].CH[ATOMCh].IRQ_EN;
    pending_flg = pending_flg & GTM.ATOM[ATOMNo].CH[ATOMCh].IRQ_NOTIFY;
    /* do ISR, if event pending && IR enabled */
    if (pending_flg)
    {
        GTM.ATOM[ATOMNo].CH[ATOMCh].IRQ_NOTIFY = RBA_CDD_ATOM_CHL_IRQ_NOTIFY_CCU0_1TC;
        IgnH_ChlStrtDwlIsr(chl, (uint8)pending_flg);
#ifdef MDG1_SYNOPSYS
        CDrvTst_TogglePortMeas();
#endif
    }
#if (IGNH_ATOMIR_REMAP == 1)
    }
#endif
}
#endif
#if (NUMCYLMAX_SY > 2)
void IgnH_Chl2ATOMIR(void);
void IgnH_Chl2ATOMIR(void)
{
    uint32 pending_flg;
    uint8 ATOMNo;
    uint8 ATOMCh;
#if (IGNH_ATOMIR_REMAP == 1)
    uint8 chl = IgnH_CylToChl_map_pau8[2u];
    if (chl < Epm_numCyl)
    {
#else
    uint8 chl = 2u;
#endif

    ATOMNo = IgnH_ChlRes[chl].ATOMNo;
    ATOMCh = IgnH_ChlRes[chl].ATOMCh;
    pending_flg = GTM.ATOM[ATOMNo].CH[ATOMCh].IRQ_EN;
    pending_flg = pending_flg & GTM.ATOM[ATOMNo].CH[ATOMCh].IRQ_NOTIFY;
    /* do ISR, if event pending && IR enabled */
    if (pending_flg)
    {
        GTM.ATOM[ATOMNo].CH[ATOMCh].IRQ_NOTIFY = RBA_CDD_ATOM_CHL_IRQ_NOTIFY_CCU0_1TC;
        IgnH_ChlStrtDwlIsr(chl, (uint8)pending_flg);
#ifdef MDG1_SYNOPSYS
        CDrvTst_TogglePortMeas();
#endif
    }
#if (IGNH_ATOMIR_REMAP == 1)
    }
#endif
}
#endif
#if (NUMCYLMAX_SY > 3)
void IgnH_Chl3ATOMIR(void);
void IgnH_Chl3ATOMIR(void)
{
    uint32 pending_flg;
    uint8 ATOMNo;
    uint8 ATOMCh;
#if (IGNH_ATOMIR_REMAP == 1)
    uint8 chl = IgnH_CylToChl_map_pau8[3u];
    if (chl < Epm_numCyl)
    {
#else
    uint8 chl = 3u;
#endif

    ATOMNo = IgnH_ChlRes[chl].ATOMNo;
    ATOMCh = IgnH_ChlRes[chl].ATOMCh;
    pending_flg = GTM.ATOM[ATOMNo].CH[ATOMCh].IRQ_EN;
    pending_flg = pending_flg & GTM.ATOM[ATOMNo].CH[ATOMCh].IRQ_NOTIFY;
    /* do ISR, if event pending && IR enabled */
    if (pending_flg)
    {
        GTM.ATOM[ATOMNo].CH[ATOMCh].IRQ_NOTIFY = RBA_CDD_ATOM_CHL_IRQ_NOTIFY_CCU0_1TC;
        IgnH_ChlStrtDwlIsr(chl, (uint8)pending_flg);
#ifdef MDG1_SYNOPSYS
        CDrvTst_TogglePortMeas();
#endif
    }
#if (IGNH_ATOMIR_REMAP == 1)
    }
#endif
}
#endif
#if (NUMCYLMAX_SY > 4)
void IgnH_Chl4ATOMIR(void);
void IgnH_Chl4ATOMIR(void)
{
    uint32 pending_flg;
    uint8 ATOMNo;
    uint8 ATOMCh;
#if (IGNH_ATOMIR_REMAP == 1)
    uint8 chl = IgnH_CylToChl_map_pau8[4u];
    if (chl < Epm_numCyl)
    {
#else
    uint8 chl = 4u;
#endif

    ATOMNo = IgnH_ChlRes[chl].ATOMNo;
    ATOMCh = IgnH_ChlRes[chl].ATOMCh;
    pending_flg = GTM.ATOM[ATOMNo].CH[ATOMCh].IRQ_EN;
    pending_flg = pending_flg & GTM.ATOM[ATOMNo].CH[ATOMCh].IRQ_NOTIFY;
    /* do ISR, if event pending && IR enabled */
    if (pending_flg)
    {
        GTM.ATOM[ATOMNo].CH[ATOMCh].IRQ_NOTIFY = RBA_CDD_ATOM_CHL_IRQ_NOTIFY_CCU0_1TC;
        IgnH_ChlStrtDwlIsr(chl, (uint8)pending_flg);
#ifdef MDG1_SYNOPSYS
        CDrvTst_TogglePortMeas();
#endif
    }
#if (IGNH_ATOMIR_REMAP == 1)
    }
#endif
}
#endif
#if (NUMCYLMAX_SY > 5)
void IgnH_Chl5ATOMIR(void);
void IgnH_Chl5ATOMIR(void)
{
    uint32 pending_flg;
    uint8 ATOMNo;
    uint8 ATOMCh;
#if (IGNH_ATOMIR_REMAP == 1)
    uint8 chl = IgnH_CylToChl_map_pau8[5u];
    if (chl < Epm_numCyl)
    {
#else
    uint8 chl = 5u;
#endif

    ATOMNo = IgnH_ChlRes[chl].ATOMNo;
    ATOMCh = IgnH_ChlRes[chl].ATOMCh;
    pending_flg = GTM.ATOM[ATOMNo].CH[ATOMCh].IRQ_EN;
    pending_flg = pending_flg & GTM.ATOM[ATOMNo].CH[ATOMCh].IRQ_NOTIFY;
    /* do ISR, if event pending && IR enabled */
    if (pending_flg)
    {
        GTM.ATOM[ATOMNo].CH[ATOMCh].IRQ_NOTIFY = RBA_CDD_ATOM_CHL_IRQ_NOTIFY_CCU0_1TC;
        IgnH_ChlStrtDwlIsr(chl, (uint8)pending_flg);
#ifdef MDG1_SYNOPSYS
        CDrvTst_TogglePortMeas();
#endif
    }
#if (IGNH_ATOMIR_REMAP == 1)
    }
#endif
}
#endif
#if (NUMCYLMAX_SY > 6)
void IgnH_Chl6ATOMIR(void);
void IgnH_Chl6ATOMIR(void)
{
    uint32 pending_flg;
    uint8 ATOMNo;
    uint8 ATOMCh;
#if (IGNH_ATOMIR_REMAP == 1)
    uint8 chl = IgnH_CylToChl_map_pau8[6u];
    if (chl < Epm_numCyl)
    {
#else
    uint8 chl = 6u;
#endif

    ATOMNo = IgnH_ChlRes[chl].ATOMNo;
    ATOMCh = IgnH_ChlRes[chl].ATOMCh;
    pending_flg = GTM.ATOM[ATOMNo].CH[ATOMCh].IRQ_EN;
    pending_flg = pending_flg & GTM.ATOM[ATOMNo].CH[ATOMCh].IRQ_NOTIFY;
    /* do ISR, if event pending && IR enabled */
    if (pending_flg)
    {
        GTM.ATOM[ATOMNo].CH[ATOMCh].IRQ_NOTIFY = RBA_CDD_ATOM_CHL_IRQ_NOTIFY_CCU0_1TC;
        IgnH_ChlStrtDwlIsr(chl, (uint8)pending_flg);
#ifdef MDG1_SYNOPSYS
        CDrvTst_TogglePortMeas();
#endif
    }
#if (IGNH_ATOMIR_REMAP == 1)
    }
#endif
}
#endif
#if (NUMCYLMAX_SY > 7)
void IgnH_Chl7ATOMIR(void);
void IgnH_Chl7ATOMIR(void)
{
    uint32 pending_flg;
    uint8 ATOMNo;
    uint8 ATOMCh;
#if (IGNH_ATOMIR_REMAP == 1)
    uint8 chl = IgnH_CylToChl_map_pau8[7u];
    if (chl < Epm_numCyl)
    {
#else
    uint8 chl = 7u;
#endif

    ATOMNo = IgnH_ChlRes[chl].ATOMNo;
    ATOMCh = IgnH_ChlRes[chl].ATOMCh;
    pending_flg = GTM.ATOM[ATOMNo].CH[ATOMCh].IRQ_EN;
    pending_flg = pending_flg & GTM.ATOM[ATOMNo].CH[ATOMCh].IRQ_NOTIFY;
    /* do ISR, if event pending && IR enabled */
    if (pending_flg)
    {
        GTM.ATOM[ATOMNo].CH[ATOMCh].IRQ_NOTIFY = RBA_CDD_ATOM_CHL_IRQ_NOTIFY_CCU0_1TC;
        IgnH_ChlStrtDwlIsr(chl, (uint8)pending_flg);
#ifdef MDG1_SYNOPSYS
        CDrvTst_TogglePortMeas();
#endif
    }
#if (IGNH_ATOMIR_REMAP == 1)
    }
#endif
}
#endif
