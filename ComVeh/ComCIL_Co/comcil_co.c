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
/*
 **************************************************************************************************
 * Includes
 **************************************************************************************************
 */

#include "common.h"
#include "comcil_co_inf.h"
#include "comcil_co_priv.h"

/*
 **************************************************************************************************
 * Cross-Table to convert Bit positions to Frm handle
 **************************************************************************************************
 */

/* --- cross table for transmit messages ------------------------------------------------------- */

__PRAGMA_USE__comcil__10ms__constant__arr8__START

/* CAUTION: ORDER OF FRM HANDLES MUST BE ACCORDING TO THE ENUM VALUE! */
const uint8 ComCIL_TxCrossTab_cs[COM_TXFRM_LAST_BP + 1] =
{
    /* --- CAN version V4.x -------------------------------------------------------------------- */

    /* FRM handle,             bit position */
    COM_FRMHDL_ENG1,        /* COM_TXFRM_ENG1_BP */
    COM_FRMHDL_ENG2,        /* COM_TXFRM_ENG2_BP */
    COM_FRMHDL_ENG3,        /* COM_TXFRM_ENG3_BP */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_ENG5,        /* COM_TXFRM_ENG5_BP */
    COM_FRMHDL_ENG6,        /* COM_TXFRM_ENG6_BP */
    COM_FRMHDL_ENG7,        /* COM_TXFRM_ENG7_BP */
    COM_FRMHDL_ENG8,        /* COM_TXFRM_ENG8_BP */

    COM_FRMHDL_ENGFLX,      /* COM_TXFRM_ENGFLX_BP */
    COM_FRMHDL_ENGBRK,      /* COM_TXFRM_ENGBRK_BP */
    COM_FRMHDL_ACC1_TX,     /* COM_TXFRM_ACC1_TX_BP */
    COM_FRMHDL_ENG10V4,     /* COM_TXFRM_ENG10V4_BP */
    COM_FRMHDL_TSC2_TX,     /* COM_TXFRM_TSC2_TX_BP */
    COM_FRMHDL_ENGDSPL,     /* COM_TXFRM_ENGDSPL_BP */
    COM_FRMHDL_ENG13,       /* COM_TXFRM_ENG13_BP */
    COM_FRMHDL_ENGACTR1,    /* COM_TXFRM_ENGACTR1_BP */

    COM_FRMHDL_ENGHYB1,     /* COM_TXFRM_ENGHYB1_BP */
    COM_FRMHDL_ENGHYB3,     /* COM_TXFRM_ENGHYB3_BP */
    COM_FRMHDL_ENGCNG1,     /* COM_TXFRM_ENGCNG1_BP */
    COM_FRMHDL_ENGSLV,      /* COM_TXFRM_ENGSLV_BP */
    COM_FRMHDL_ENG12,       /* COM_TXFRM_ENG12_BP */
    COM_FRMHDL_ENGNOX1,     /* COM_TXFRM_ENGNOX1_BP */
    COM_FRMHDL_ENGNOX2,     /* COM_TXFRM_ENGNOX2_BP */
    COM_FRMHDL_MT1,         /* COM_TXFRM_MT1_BP */

    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */


    /* --- CAN version V6.x -------------------------------------------------------------------- */

    COM_FRMHDL_ENG01,       /* COM_TXFRM_ENG01_BP */
    COM_FRMHDL_ENG02,       /* COM_TXFRM_ENG02_BP */
    COM_FRMHDL_ENG03,       /* COM_TXFRM_ENG03_BP */
    COM_FRMHDL_ENG04,       /* COM_TXFRM_ENG04_BP */
    COM_FRMHDL_ENG05,       /* COM_TXFRM_ENG05_BP */
    COM_FRMHDL_ENG06,       /* COM_TXFRM_ENG06_BP */
    COM_FRMHDL_ENG07,       /* COM_TXFRM_ENG07_BP */
    COM_FRMHDL_ENG08,       /* COM_TXFRM_ENG08_BP */

    COM_FRMHDL_ENGCOD01,    /* COM_TXFRM_ENGCOD01_BP */
    COM_FRMHDL_WIV01,       /* COM_TXFRM_WIV01_BP */
    COM_FRMHDL_OBD01,       /* COM_TXFRM_OBD01_BP */
    COM_FRMHDL_TSK01,       /* COM_TXFRM_TSK01_BP */
    COM_FRMHDL_TSK02,       /* COM_TXFRM_TSK02_BP */
    COM_FRMHDL_TSK03,       /* COM_TXFRM_TSK03_BP */
    COM_FRMHDL_TSK04,       /* COM_TXFRM_TSK04_BP */
    COM_FRMHDL_WBA01,       /* COM_TXFRM_WBA01_BP */

    COM_FRMHDL_ENG09,       /* COM_TXFRM_ENG09_BP */
    COM_FRMHDL_ENG10V6,     /* COM_TXFRM_ENG10V6_BP */
    COM_FRMHDL_TSK05,       /* COM_TXFRM_TSK05_BP */
    COM_FRMHDL_WBA02,       /* COM_TXFRM_WBA02_BP */
    COM_FRMHDL_ENGHYB01,    /* COM_TXFRM_ENGHYB01_BP */
    COM_FRMHDL_ENGHYB02,    /* COM_TXFRM_ENGHYB02_BP */
    COM_FRMHDL_ENG15PAG,    /* COM_TXFRM_ENG15PAG_BP */
    COM_FRMHDL_ENGSLV01,    /* COM_TXFRM_ENGSLV01_BP */

    COM_FRMHDL_ENG11,       /* COM_TXFRM_ENG11_BP */
    COM_FRMHDL_ENG12V6,     /* COM_TXFRM_ENG12V6_BP */
    COM_FRMHDL_ENG12V7,     /* COM_TXFRM_ENG12V7_BP */
    COM_FRMHDL_ENG14,       /* COM_TXFRM_ENG14_BP */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_ENG18,       /* COM_TXFRM_ENG18_BP */
    COM_FRMHDL_ENG20,       /* COM_TXFRM_ENG20_BP */
    COM_FRMHDL_KNMO01,      /* COM_TXFRM_KNMO01_BP */

    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */

    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */


#if (HEVTYP_SY != 0)
    /* --- Hybrid CAN frames ------------------------------------------------------------------- */

    COM_FRMHDL_MSG1,        /* COM_TXFRM_MSG1_BP */
    COM_FRMHDL_MSG2,        /* COM_TXFRM_MSG2_BP */
    COM_FRMHDL_MSGHYB03,    /* COM_TXFRM_MSGHYB03_BP */
    COM_FRMHDL_MSG4,        /* COM_TXFRM_MSG4_BP */
    COM_FRMHDL_MSG5,        /* COM_TXFRM_MSG5_BP */
    COM_FRMHDL_MSG6,        /* COM_TXFRM_MSG6_BP */
    COM_FRMHDL_MSG7,        /* COM_TXFRM_MSG7_BP */
    COM_FRMHDL_MSG8,        /* COM_TXFRM_MSG8_BP */

    COM_FRMHDL_MSGHYB09,    /* COM_TXFRM_MSGHYB09_BP */
    COM_FRMHDL_MSG10,       /* COM_TXFRM_MSG10_BP */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_MSG15,       /* COM_TXFRM_MSG15_BP */
    COM_FRMHDL_MSG18,       /* COM_TXFRM_MSG18_BP */

    COM_FRMHDL_MOT20,       /* COM_TXFRM_MOT20_BP */
    COM_FRMHDL_MOT21,       /* COM_TXFRM_MOT21_BP */
    COM_FRMHDL_MOT22,       /* COM_TXFRM_MOT22_BP */
    COM_FRMHDL_MOT23,       /* COM_TXFRM_MOT23_BP */
    COM_FRMHDL_MOT24,       /* COM_TXFRM_MOT24_BP */
    COM_FRMHDL_MOT25,       /* COM_TXFRM_MOT25_BP */
    COM_FRMHDL_MSG16,       /* COM_TXFRM_MOT16_BP */
    COM_FRMHDL_MSG17        /* COM_TXFRM_MOT17_BP */

#endif
};


/* --- cross table for receive messages -------------------------------------------------------- */

/* CAUTION: ORDER OF FRM HANDLES MUST BE ACCORDING TO THE ENUM VALUE! */
const uint8 ComCIL_RxCrossTab_cs[COM_RXFRM_LAST_BP + 1] =
{
    /* --- CAN version V4.x -------------------------------------------------------------------- */

    /* FRM handle,             bit position */
    COM_FRMHDL_BRK1,        /* COM_RXFRM_BRK1_BP */
    COM_FRMHDL_BRK2,        /* COM_RXFRM_BRK2_BP */
    COM_FRMHDL_BRK3,        /* COM_RXFRM_BRK3_BP */
    COM_FRMHDL_BRK4,        /* COM_RXFRM_BRK4_BP */
    COM_FRMHDL_BRK5,        /* COM_RXFRM_BRK5_BP */
    COM_FRMHDL_BST1,        /* COM_RXFRM_BST1_BP */
    COM_FRMHDL_EPB1,        /* COM_RXFRM_EPB1_BP */
    COM_FRMHDL_BRK8,        /* COM_RXFRM_BRK8_BP */

    COM_FRMHDL_TSC1,        /* COM_RXFRM_TSC1_BP */
    COM_FRMHDL_TSC2,        /* COM_RXFRM_TSC2_BP */
    COM_FRMHDL_TSC3,        /* COM_RXFRM_TSC3_BP */
    COM_FRMHDL_GME,         /* COM_RXFRM_GME_BP */
    COM_FRMHDL_AC5,         /* COM_RXFRM_AC5_BP */
    COM_FRMHDL_TSC6,        /* COM_RXFRM_TSC6_BP */
    COM_FRMHDL_PRKH1,       /* COM_RXFRM_PRKH1_BP */
    COM_FRMHDL_TSCH1,       /* COM_RXFRM_TSCH1_BP */

    COM_FRMHDL_DSP1,        /* COM_RXFRM_DSP1_BP */
    COM_FRMHDL_DSP2,        /* COM_RXFRM_DSP2_BP */
    COM_FRMHDL_DSP3,        /* COM_RXFRM_DSP3_BP */
    COM_FRMHDL_VL1,         /* COM_RXFRM_VL1_BP */
    COM_FRMHDL_TOS,         /* COM_RXFRM_TOS_BP */
    COM_FRMHDL_DIA1,        /* COM_RXFRM_DIA1_BP */
    COM_FRMHDL_GW1,         /* COM_RXFRM_GW1_BP */
    COM_FRMHDL_GW2,         /* COM_RXFRM_GW2_BP */

    COM_FRMHDL_ESCU,        /* COM_RXFRM_ESCU_BP */
    COM_FRMHDL_BEM1,        /* COM_RXFRM_BEM1_BP */
    COM_FRMHDL_STIGN1,      /* COM_RXFRM_STIGN1_BP */
    COM_FRMHDL_SYS1,        /* COM_RXFRM_SYS1_BP */
    COM_FRMHDL_PRKH01,      /* COM_RXFRM_PRKH01_BP */
    COM_FRMHDL_BRK10,       /* COM_RXFRM_BRK10_BP */
    COM_FRMHDL_EPB2,        /* COM_RXFRM_EPB2_BP */
    COM_FRMHDL_BRK11,       /* COM_RXFRM_BRK11_BP */

    COM_FRMHDL_AIRBG1,      /* COM_RXFRM_AIRBG1_BP */
    COM_FRMHDL_AC1,         /* COM_RXFRM_AC1_BP */
    COM_FRMHDL_GW3,         /* COM_RXFRM_GW3_BP */
    COM_FRMHDL_EAC1,        /* COM_RXFRM_EAC1_BP */
    COM_FRMHDL_AWD1,        /* COM_RXFRM_AWD1_BP */
    COM_FRMHDL_LVL1,        /* COM_RXFRM_LVL1_BP */
    COM_FRMHDL_LH3,         /* COM_RXFRM_LH3_BP */
    COM_FRMHDL_LWS1,        /* COM_RXFRM_LWS1_BP */

    COM_FRMHDL_CCTL,        /* COM_RXFRM_CCTL_BP */
    COM_FRMHDL_ACCA,        /* COM_RXFRM_ACCA_BP */
    COM_FRMHDL_ACC1_RX,     /* COM_RXFRM_ACC1_RX_BP */
    COM_FRMHDL_RCS1,        /* COM_RXFRM_RCS1_BP  */
    COM_FRMHDL_TRBCH1,      /* COM_RXFRM_TRBCH1_BP */
    COM_FRMHDL_TRBCH2,      /* COM_RXFRM_TRBCH2_BP */
    COM_FRMHDL_NOX1V4,      /* COM_RXFRM_NOX1V4_BP It is necessary to have 2 bit positions for one frame because of the CAN signal block */
    COM_FRMHDL_NOX2V4,      /* COM_RXFRM_NOX2V4_BP It is necessary to have 2 bit positions for one frame because of the CAN signal block */

    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */


    /* --- CAN version V6.x -------------------------------------------------------------------- */

    COM_FRMHDL_ESP01,       /* COM_RXFRM_ESP01_BP */
    COM_FRMHDL_ESP02,       /* COM_RXFRM_ESP02_BP */
    COM_FRMHDL_ESP03,       /* COM_RXFRM_ESP03_BP */
    COM_FRMHDL_ESP16,       /* COM_RXFRM_ESP16_BP */
    COM_FRMHDL_ESP05,       /* COM_RXFRM_ESP05_BP */
    COM_FRMHDL_ESP07FR,     /* COM_RXFRM_ESP07FR_BP */
    COM_FRMHDL_ESPK10,      /* COM_RXFRM_ESPK10_BP */
    COM_FRMHDL_EPB01,       /* COM_RXFRM_EPB01_BP */

    COM_FRMHDL_GBX01,       /* COM_RXFRM_GBX01_BP */
    COM_FRMHDL_GBX02,       /* COM_RXFRM_GBX02_BP */
    COM_FRMHDL_GBX03,       /* COM_RXFRM_GBX03_BP */
    COM_FRMHDL_GBX04,       /* COM_RXFRM_GBX04_BP */
    COM_FRMHDL_GBXHYB01,    /* COM_RXFRM_GBXHYB01_BP */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */

    COM_FRMHDL_DSP01,       /* COM_RXFRM_DSP01_BP */
    COM_FRMHDL_DSP02,       /* COM_RXFRM_DSP02_BP */
    COM_FRMHDL_DSP03,       /* COM_RXFRM_DSP03_BP */
    COM_FRMHDL_FLS01,       /* COM_RXFRM_FLS01_BP */
    COM_FRMHDL_LH01,        /* COM_RXFRM_LH01_BP */
    COM_FRMHDL_DIA01,       /* COM_RXFRM_DIA01_BP */
    COM_FRMHDL_GW05,        /* COM_RXFRM_GW05_BP */
    COM_FRMHDL_GW11,        /* COM_RXFRM_GW11_BP */

    COM_FRMHDL_BEM01,       /* COM_RXFRM_BEM01_BP */
    COM_FRMHDL_STS01,       /* COM_RXFRM_STS01_BP */
    COM_FRMHDL_STIGN01,     /* COM_RXFRM_STIGN01_BP */
    COM_FRMHDL_KSY02,       /* COM_RXFRM_KSY02_BP*/
    COM_FRMHDL_LS01,        /* COM_RXFRM_LS01_BP */
    COM_FRMHDL_ACC01,       /* COM_RXFRM_ACC01_BP */
    COM_FRMHDL_ACC05,       /* COM_RXFRM_ACC05_BP */
    COM_FRMHDL_TRLR01,      /* COM_RXFRM_TRLR01_BP */

    COM_FRMHDL_AC01,        /* COM_RXFRM_AC01_BP */
    COM_FRMHDL_STH01,       /* COM_RXFRM_STH01_BP */
    COM_FRMHDL_SYS01,       /* COM_RXFRM_SYS01_BP */
    COM_FRMHDL_AIRBG01,     /* COM_RXFRM_AIRBG01_BP */
    COM_FRMHDL_AIRBG02,     /* COM_RXFRM_AIRBG02_BP */
    COM_FRMHDL_LWI01,       /* COM_RXFRM_LWI01_BP */
    COM_FRMHDL_SCU01,       /* COM_RXFRM_SCU01_BP */
    COM_FRMHDL_CHRSM01,     /* COM_RXFRM_CHRSM01_BP */

    COM_FRMHDL_EAC01 ,      /* COM_RXFRM_EAC01_BP */
    COM_FRMHDL_AWD02,       /* COM_RXFRM_AWD02_BP */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_LVL02,       /* COM_RXFRM_LVL02_BP */
    COM_FRMHDL_EINH01,      /* COM_RXFRM_EINH01_BP */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_NOX1V6,      /* COM_RXFRM_NOX1V6_BP It is necessary to have 2 bit positions for one frame because of the CAN signal block*/
    COM_FRMHDL_NOX2V6,      /* COM_RXFRM_NOX2V6_BP It is necessary to have 2 bit positions for one frame because of the CAN signal block*/

    COM_FRMHDL_ESP21,       /* COM_RXFRM_ESP21_BP */
    COM_FRMHDL_BEM05,       /* COM_RXFRM_BEM05_BP */
    COM_FRMHDL_GW72,        /* COM_RXFRM_GW72_BP */
    COM_FRMHDL_GWFWK01,     /* COM_RXFRM_GWFWK01_BP */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */

    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */

    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */


#if (HEVTYP_SY != 0)
    /* --- Hybrid CAN frames ------------------------------------------------------------------- */

    COM_FRMHDL_BMS2,        /* COM_RXFRM_BMS2_BP */
    COM_FRMHDL_BMS3,        /* COM_RXFRM_BMS3_BP */
    COM_FRMHDL_BMS4,        /* COM_RXFRM_BMS4_BP */
    COM_FRMHDL_BMS6,        /* COM_RXFRM_BMS6_BP */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_EM2,         /* COM_RXFRM_EM2_BP */
    COM_FRMHDL_EM3,         /* COM_RXFRM_EM3_BP */
    COM_FRMHDL_EM4,         /* COM_RXFRM_EM4_BP */

    COM_FRMHDL_EM5,         /* COM_RXFRM_EM5_BP */
    COM_FRMHDL_EM6,         /* COM_RXFRM_EM6_BP */
    COM_FRMHDL_GBXHC01,     /* COM_RXFRM_GBXHC01_BP */
    COM_FRMHDL_GBXHC02,     /* COM_RXFRM_GBXHC02_BP */
    COM_FRMHDL_EM7,         /* COM_RXFRM_EM7_BP */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */

    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_DC1,         /* COM_RXFRM_DC1_BP */
    COM_FRMHDL_DC2,         /* COM_RXFRM_DC2_BP */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_CCU1,        /* COM_RXFRM_CCU1_BP */
    COM_FRMHDL_CCU2,        /* COM_RXFRM_CCU2_BP */
    COM_FRMHDL_UNUSED,      /* not used, reserved for further use */
    COM_FRMHDL_FIS1         /* COM_RXFRM_FIS1_BP */
#endif
};

__PRAGMA_USE__comcil__10ms__constant__arr8__END


__PRAGMA_USE__comcil__20ms__constant__s32__START
/* scheduler cycle times for RXMODE1/2/3 */
static const ComCIL_SchedInfo_t ComCIL_RxSchedInfo[] =
{
    /* start index,    end index,       cycle time */
    { FRM_RXMODE1_START, FRM_RXMODE1_END, 10000  },    /* RXMODE1 info */
    { FRM_RXMODE2_START, FRM_RXMODE2_END, 20000  },    /* RXMODE2 info */
    { FRM_RXMODE3_START, FRM_RXMODE3_END, 100000 },    /* RXMODE3 info */
};

__PRAGMA_USE__comcil__20ms__constant__s32__END

__PRAGMA_USE__comcil__20ms__RAM__arr16__START

/* timeout counter in ComCil_Co scheduling count */
static uint16 ctFrmRxTOutSched[COM_STFRMRXTO_ARRAYSIZE];

__PRAGMA_USE__comcil__20ms__RAM__arr16__END

__PRAGMA_USE__comcil__20ms__RAM__arr8__START

/* static variable required for the tester text information for diagnostics */
static uint8 stFrmRxTOutTxt[COM_STFRMRXTO_ARRAYSIZE];
/* static variable required for the norm value information for diagnostics */
static uint8 stFrmRxTOutNormVal[COM_STFRMRXTO_ARRAYSIZE];
/* Static variable required for copying the contents of Com_stNoComMsk2_CA */
static uint8 Com_stNoComMsk[COM_STFRMRXENA_ARRAYSIZE];

__PRAGMA_USE__comcil__20ms__RAM__arr8__END

/* enabled RX CAN frames on CAN A/B/C/D */
__PRAGMA_USE__comcil__20ms__InitRAM__s32__START

uint8 *ComCIL_stFrmRxEnaCAN_acu8[] =
{
    &Com_stFrmRxEnaCANA_mp[0],
    &Com_stFrmRxEnaCANB_mp[0],
    &Com_stFrmRxEnaCANC_mp[0],
    &Com_stFrmRxEnaCAND_mp[0]
};
__PRAGMA_USE__comcil__20ms__InitRAM__s32__END

/* enabled TX CAN frames on CAN A/B/C/D */
__PRAGMA_USE__comcil__20ms__InitRAM__s32__START

uint8 *ComCIL_stFrmTxEnaCAN_acu8[] =
{
    &Com_stFrmTxEnaCANA_mp[0],
    &Com_stFrmTxEnaCANB_mp[0],
    &Com_stFrmTxEnaCANC_mp[0],
    &Com_stFrmTxEnaCAND_mp[0]
};
__PRAGMA_USE__comcil__20ms__InitRAM__s32__END

/* pointer array of NoCom DFCs */
__PRAGMA_USE__comcil__20ms__InitRAM__s32__START

static const DSM_DFCType *ComCIL_DFCNoCom_acs[] =
{
    &DFC_ComNoComCANA,
    &DFC_ComNoComCANB,
    &DFC_ComNoComCANC,
    &DFC_ComNoComCAND
};
__PRAGMA_USE__comcil__20ms__InitRAM__s32__END

/* pointer array of temporary CAN error FIds */
__PRAGMA_USE__comcil__20ms__InitRAM__s32__START

static const DSM_FIdType *ComCIL_FIdComNoComFadeout_acs[] =
{
    &FId_ComNoComFadeoutCANA,
    &FId_ComNoComFadeoutCANB,
    &FId_ComNoComFadeoutCANC,
    &FId_ComNoComFadeoutCAND
};
__PRAGMA_USE__comcil__20ms__InitRAM__s32__END

/* pointer array of termporary CAN error FIds */
__PRAGMA_USE__comcil__20ms__InitRAM__s32__START

static const DSM_FIdType *ComCIL_FIdComTOutFadeoutCANTmp_acs[] =
{
    &FId_ComTOutFadeoutCANATmp,
    &FId_ComTOutFadeoutCANBTmp,
    &FId_ComTOutFadeoutCANCTmp,
    &FId_ComTOutFadeoutCANDTmp
};
__PRAGMA_USE__comcil__20ms__InitRAM__s32__END

 /* pointer array of final CAN error FIds */
__PRAGMA_USE__comcil__20ms__InitRAM__s32__START

static const DSM_FIdType *ComCIL_FIdComTOutFadeoutCAN_acs[] =
{
    &FId_ComTOutFadeoutCANA,
    &FId_ComTOutFadeoutCANB,
    &FId_ComTOutFadeoutCANC,
    &FId_ComTOutFadeoutCAND
};
__PRAGMA_USE__comcil__20ms__InitRAM__s32__END

/* Pointer array for Timeout DFCs for each ECU */
__PRAGMA_USE__comcil__20ms__InitRAM__s32__START

static const DSM_DFCType *ComCIL_DFCComTOut_acs[] =
{
    &DFC_ComTOutACC,
    &DFC_ComTOutBRK,
    &DFC_ComTOutGBX,
    &DFC_ComTOutDSP,
    &DFC_ComTOutAIRBG,
    &DFC_ComTOutAC,
    &DFC_ComTOutESCU,
    &DFC_ComTOutIGN,
    &DFC_ComTOutAWD,
    &DFC_ComTOutCCTL,
    &DFC_ComTOutLVL,
    &DFC_ComTOutBEM,
    &DFC_ComTOutGW,
    &DFC_ComTOutTRBCH1,
    &DFC_ComTOutTRBCH2,
    &DFC_ComTOutSCU,
    &DFC_ComTOutEPB,
    &DFC_ComTOutNOX1,
    &DFC_ComTOutNOX2,
    &DFC_ComTOutRES19,
    &DFC_ComTOutBMS,
    &DFC_ComTOutPWR,
    &DFC_ComTOutCCU,
    &DFC_ComTOutRES23
};
__PRAGMA_USE__comcil__20ms__InitRAM__s32__END

__PRAGMA_USE__comcil__50ms_1s__RAM__s32__START
static SrvB_SWTmrS16 tmrStrtTime;    /* Start  timer */
__PRAGMA_USE__comcil__50ms_1s__RAM__s32__END

__PRAGMA_USE__comcil__50ms_1s__RAM__x8__START
static bool stTstFlgDly;
static bool stTmrFlg;
__PRAGMA_USE__comcil__50ms_1s__RAM__x8__END

/*
 *************************************************************************************************
 * Function Name        : ComCIL_Co_CANVer_Proc_ini
 * Function description : ComCIL init process to set the CAN version.
 *
 * Input messages       : Name                 Description
 *                        none                 -
 *
 * Output messages      : Name                 Description
 *                        Com_stCANVer         mask for selected CAN version
 *
 * Return value         : Name                 Description
 *                        void                 -
 **************************************************************************************************
 */

__PRAGMA_USE__CODE__comcil__LowSpeed__START

void ComCIL_Co_CANVer_Proc_ini(void)
{
    /* get actual selected CAN version and transform to variant mask for Frm */
    Com_stCANVer = ( 1 << SrvB_Min(COM_STCANVER_MAX, Com_stCANVer_C) );

    /* allowed values for Master/Slave */
#if (HESRV_HETYP_SY == HESRV_MASTERSLAVE)
    if (HESrv_stMSid == HESRV_MASTER)
    {
        SrvB_SetBit(Com_stCANVer,COM_MTOS_BP);
    }
    else if (HESrv_stMSid == HESRV_SLAVE)
    {
        SrvB_SetBit(Com_stCANVer,COM_STOM_BP);
    }
    else
    {
        /* do nothing */
    }
#endif

    /* update external CAN matrix version */
    Com_dCANVer = Com_dCANVer_C;
}
__PRAGMA_USE__CODE__comcil__LowSpeed__END

/*
 **************************************************************************************************
 * Function Name        : ComCIL_Co_Proc_ini
 * Function description : ComCIL init process.
 *
 * Input messages       : Name                 Description
 *                        none                 -
 *
 * Output messages      : Name                 Description
 *                        Com_stFrmTxEna       mask with enabled transmit CAN frames
 *                        Com_stFrmRxEna       mask with enabled receive CAN frames
 *
 * Return value         : Name                 Description
 *                        void                 -
 **************************************************************************************************
 */

__PRAGMA_USE__CODE__comcil__LowSpeed__START

void ComCIL_Co_Proc_ini(void)
{
    /* Copying the contents of Com_stNoComMsk2_CA to local array for runtime optimisation */
    (void)SrvB_MemCopy(Com_stNoComMsk , Com_stNoComMsk2_CA, (sint32)COM_STFRMRXENA_ARRAYSIZE);

    /* start Timer*/
    SrvB_StartSWTmrS16(&tmrStrtTime);
    /* get enabled transmit frames */
    ComCIL_Co_stFrmTxEna_inl();

    /* Get the coding info */
    ComCIL_Co_CodFrmDisbl_inl();

    /* get enabled receive frames */
    ComCIL_Co_stFrmRxEna_inl();

    /* create timeout information for signal blocks */
    ComCIL_Co_stSigBlk_ini_inl();

    /* initializes timeout DFCs to 100% defect, 0% debounced */
    FrmSch_InitTimeoutDsm(DSM_FAULT_PERCENT_100, DSM_TST_NOT_READY, DSM_DEBOUNCE_PERCENT_00, 0);

    /* For some projects it is not allowed to send CAN frames during wakeup (PreDrive). */
    /* The selection if CAN transmit frames shall be disabled during PreDrive can be done via */
    /* Com_swtNoFrmTxAllw_C. */
    Com_swtNoFrmTxAllw = Com_swtNoFrmTxAllw_C;
    if (Com_swtNoFrmTxAllw != FALSE)
    {
        ComCIL_EnaDisTxFrm(CAN_A, FALSE);
    }

    /* calculate CAN buffer usage */
    ComCIL_Co_CalcNumCANBufUsd();

    initValueRAM(FALSE,&stTstFlgDly);
    initValueRAM(FALSE,&stTmrFlg);
}

__PRAGMA_USE__CODE__comcil__LowSpeed__END


/*
 **************************************************************************************************
 * Function Name        : ComCIL_Co_Proc
 * Function description : ComCIL Co process.
 *
 * Input messages       : Name                 Description
 *                        none                 -
 *
 * Output messages      : Name                 Description
 *                        none                 -
 *
 * Return value         : Name                 Description
 *                        void                 -
 **************************************************************************************************
 */

__PRAGMA_USE__CODE__comcil__NormalSpeed__START

void ComCIL_Co_Proc(void)
{
    uint node;

    /* get preliminary/final timeout status */
    ComCIL_Co_stFrmRxTOut_inl();

    /* loop over all available nodes */
    for (node = 0; node < CAN_NUM_MAXNODES; node++)
    {
        /* fadeout timeout errors in case of BusOff */
        ComCIL_Co_TOutFadeout_inl(node);

        /* check for NoCom error */
        ComCIL_Co_NoCom_inl(node);
    }

    /* create timeout information for signal blocks */
    ComCIL_Co_stSigBlk_inl();

    /* Some frame can be enabled/disabled during runtime */
    ComCIL_Co_RxFrmEnaRuntime();

    /* enable TX frames only of TX is allowed */
    if (Com_swtNoFrmTxAllw == FALSE)
    {
        ComCIL_Co_TxFrmEnaRuntime();
    }

    /* if CAN transmit frames where disabled in PreDrive due to wakeup, enable them now */
    if ( (SyC_stSub != SYC_PREDRIVE) && (Com_swtNoFrmTxAllw != FALSE) )
    {
        Com_swtNoFrmTxAllw = FALSE;
        ComCIL_EnaDisTxFrm(CAN_A, TRUE);
    }

    /* Even in case the AIRBG1 or AIRBG01 CAN frame is disabled, we have to receive the */
    /* message Com_stCrshIntsty. Therefore we have to receive the frame and suppress error */
    /* reporting. */
    #if ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V4) > 0)
    ComCIL_RxDisbldFrm_inl(COM_RXFRM_AIRBG1_BP);
    #endif /* ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V4) > 0) */

    #if ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V6) > 0)
    ComCIL_RxDisbldFrm_inl(COM_RXFRM_AIRBG01_BP);
    #endif /* ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V6) > 0) */
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END

/*
 **************************************************************************************************
 * Function Name        : ComCIL_SigBlk_Clear
 * Function description : ComCIL clear fault entry process.
 *
 * Input messages       : Name                 Description
 *                        none                 -
 *
 * Output messages      : Name                 Description
 *                        Com_ctFrmRxTOut      Timeout counter accorsing to ECU
 *
 * Return value         : Name                 Description
 *                        void                 -
 **************************************************************************************************
 */

__PRAGMA_USE__CODE__comcil__LowSpeed__START

void ComCIL_SigBlk_Clear(void)
{
    uint ecu_idx;

    for (ecu_idx = 0; ecu_idx < COM_STFRMRXTO_ARRAYSIZE; ecu_idx++)
    {
        /* clear all counter value of timeout */
        Com_ctFrmRxTOut[ecu_idx] = 0;
        ctFrmRxTOutSched[ecu_idx] = 0;
    }
}

__PRAGMA_USE__CODE__comcil__LowSpeed__END

/*
 **************************************************************************************************
 * Function Name        : ComCIL_SetTstFlags_Proc
 * Function description :
 *
 * Input messages       : Name                   Description
 *                        none                   -
 *
 * Output messages      : Name                   Description
 *                        none                   -
 *
 * Return value         : Name                   Description
 **************************************************************************************************
 */

__PRAGMA_USE__CODE__comcil__LowSpeed__START

void ComCIL_SetTstFlags_Proc(void)
{

    const Frm_Ipdu_t *ipdu_ps;
    const FrmSch_SchedMsgTab_t *FrmSch_SchedLocal_ps;
    uint ctLoopi_ui;                    /* Loop counter */
    bool stFrmEna;

    /* Temporary WORKAROUND: */
    /* The check for stTstFlgDly == TRUE is only necessary because PT_stTraType is not */
    /* available during init (i.e. currently is not calculated during init). */
    /* This workaround is necessary since gearbox frames (TSC?, GBX?) are also enabled/disabled during runtime */
    /* And for the gearbox frames we should not wait for 5.5 seconds */
    /* => TO BE REMOVED AFTER PT_stTraType IS CORRECTED! */
    if (stTstFlgDly != FALSE)
    {
        for(ctLoopi_ui = 0; ctLoopi_ui < (uint)FRM_SCHED_MAX_MESSAGES_E; ctLoopi_ui++)
        {
            ipdu_ps = &Frm_Ipdu_acs[ctLoopi_ui];
            /* Setting the required message table*/
            FrmSch_SchedLocal_ps = (FrmSch_SchedMsgTab_t *)(uint32)&FrmSch_SchedTab_cs[ctLoopi_ui];

            /* Check if CAN version V4x is selected */
            #if ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V4) > 0)
            /* Check if ACC1_RX or TOS  frame enabled */
            stFrmEna = (ipdu_ps->frmhdl_u8 != ACC1_RX) && (ipdu_ps->frmhdl_u8 != TOS);
            #if (STSP_SY != 0)
            /* Check if PRKH01 frame enabled */
            stFrmEna = stFrmEna && (ipdu_ps->frmhdl_u8 != PRKH01);
            #endif
            /* Check if CAN version V6x is selected */
            #elif ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V6) > 0)
            /* Check if SCU01 frame enabled */
            stFrmEna = (ipdu_ps->frmhdl_u8 != SCU01);
            #endif
            /* Skip SCU01, ACC1 and TOS and PRKH01 frame! */
            if(stFrmEna)
            {
                if (FrmSch_GetEnableFrameStatus(ipdu_ps->frmhdl_u8) == FALSE)
                {
                    /* Set the tested flag of the DFC of the time-out error*/
                    ComCIL_SetTstFlag(FrmSch_SchedLocal_ps->dfctype_s);

                    if(ipdu_ps->dlcdsmaddr_ps != NULL)
                    {
                        /* Set the tested flag of the DFC of the dlc error*/
                        ComCIL_SetTstFlag(ipdu_ps->dlcdsmaddr_ps->dfctype_s);
                    }
                    if(ipdu_ps->chkdsmaddr_ps != NULL)
                    {
                        /* Set the tested flag of the DFC of the checksum error*/
                        ComCIL_SetTstFlag(ipdu_ps->chkdsmaddr_ps->dfctype_s);
                    }
                    if(ipdu_ps->ctrdsmaddr_ps != NULL)
                    {
                        /* Set the tested flag of the DFC of the message counter error*/
                        ComCIL_SetTstFlag(ipdu_ps->ctrdsmaddr_ps->dfctype_s);
                    }
                    else
                    {
                        /* Do Nothing */
                    }
                }
                else
                {
                    /* Do Nothing */
                }

            }
            else
            {
                /* Do Nothing */
            }
        }
    }
    else
    {
        stTstFlgDly = TRUE;
    }
    /* If the timer is running */
    if (SrvB_TestSWTmrS16(&tmrStrtTime) == FALSE)
    {
        /* check if the delay time for frame enable has expired */
        if (SrvB_DiffSWTmrS16(&tmrStrtTime ) >= COM_RUNTIMEDLY_5500MS)
        {
            /* Set the exit condition for the loop */
            stTmrFlg = TRUE;
            /* Stop Timer */
            SrvB_StopSWTmrS16(&tmrStrtTime);
        }
    }
    /* If the timer has elapsed 5.5sec */
    if (stTmrFlg != FALSE)
    {
        #if ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V4) > 0)
        if (FrmSch_GetEnableFrameStatus(ACC1_RX) == FALSE)
        {
            /* Set tested flag for DFC's of ACC1_RX frame */
            ComCIL_SetTstFlag(&DFC_ComACC1TO);
            ComCIL_SetTstFlag(&DFC_ComACC1DLC);
            ComCIL_SetTstFlag(&DFC_ComACC1CS);
            ComCIL_SetTstFlag(&DFC_ComACC1CNT);
        }
        else
        {
            /* Do Nothing */
        }
        if (FrmSch_GetEnableFrameStatus(TOS) == FALSE)
        {
            /* Set tested flag for DFC's of TOS frame */
            ComCIL_SetTstFlag(&DFC_ComTOSTO);
            ComCIL_SetTstFlag(&DFC_ComTOSDLC);
        }
        else
        {
            /* Do Nothing */
        }
        #if (STSP_SY != 0)
        if (FrmSch_GetEnableFrameStatus(PRKH01) == FALSE)
        {
            /* Set tested flag for DFC's of PRKH01 frame */
            ComCIL_SetTstFlag(&DFC_ComPRKH01TO);
            ComCIL_SetTstFlag(&DFC_ComPRKH01DLC);
        }
        else
        {
            /* Do Nothing */
        }
        #endif
        #elif ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V6) > 0)
        if (FrmSch_GetEnableFrameStatus(SCU01) == FALSE)
        {
            /* Set tested flag for DFC's of SCU01 frames */
            ComCIL_SetTstFlag(&DFC_ComSCU01TO);
            ComCIL_SetTstFlag(&DFC_ComSCU01DLC);
            ComCIL_SetTstFlag(&DFC_ComSCU01CS);
            ComCIL_SetTstFlag(&DFC_ComSCU01CNT);
        }
        else
        {

        }
        #endif

    }
    else
    {
        /* Do Nothing */
    }
}
__PRAGMA_USE__CODE__comcil__LowSpeed__END

/*
 ***************************************************************************************************
 * ComCIL_Co_stFrmRxEna_inl
 * Get enabled receive/transmit frames and enable/disable receive/transmit frames
 *
 * \param    void
 * \return   void
 * \seealso  None
 ***************************************************************************************************
 */

static inline void ComCIL_Co_stFrmRxEna_inl(void)
{
    uint  bitpos;
    uint8 swtFuncCodeESP;
    bool  bResult;


    /* --- enable/disable frames according to calibration -------------------------------------- */

    for (bitpos = COM_RXFRM_FIRST_BP; bitpos <= COM_RXFRM_LAST_BP; bitpos++)
    {
        /* set/clr depending on application parameter in Com_stFrmRxEna2_CA */
        (void)ComCIL_EnableDisableRxFrame( Com_stFrmRxEna,
                                           (uint8)bitpos,
                                           ComCIL_GetFrmEna(&Com_stFrmRxEna2_CA[0], (uint8)bitpos)
                                         );
    }


    /* --- enable/disable frames according to special conditions ------------------------------- */

    /**********************************************************************************************
     * Function coding for enabling/disabling the BRK1 frame: This is considered if the           *
     * function coding is activated for ESP (BasSvrAppl_stFCodPresent.2 = 1) or for the           *
     * vehicle velocity (BasSvrAppl_stFCodPresent.3 = 1). And also, the function code for         *
     * ESP (BasSvrAppl_swtFCodESP) should be 3 or the fuction code for vehicle                    *
     * velocity (BasSvrAppl_swtFCodVehV) should be 1. Otherwise, the BRK1 frame                   *
     * will be disabled (Com_stFrmRxEna[0].0 = 0). If the function coding is not activated        *
     * then the calibrated value is updated to activate the frame.                                *
     **********************************************************************************************/

    if (SrvB_GetBit(BasSvrAppl_stFCodPresent, BASSVRAPPL_STPOS_ESP_BP) ||
        SrvB_GetBit(BasSvrAppl_stFCodPresent, BASSVRAPPL_STPOS_VEHV_BP))
    {
        swtFuncCodeESP = (uint8)((1u << VMSI_DCS_BP) | (1u << VMSI_TCS_BP));

        /* MISRA RULE 33 VIOLATION: No side effects since function only gets frame enable status */
        bResult = ((BasSvrAppl_swtFCodESP == swtFuncCodeESP) || (BasSvrAppl_swtFCodVehV != FALSE)) &&
                  ComCIL_GetFrmEna(&Com_stFrmRxEna[0], COM_RXFRM_BRK1_BP);

        (void)ComCIL_EnableDisableRxFrame(Com_stFrmRxEna, (uint8)COM_RXFRM_BRK1_BP, bResult);
    }

    /**********************************************************************************************
     * Disable both AC1 and AC01 frames if the AC is disabled in the vehicle using coding
     **********************************************************************************************/

    if (SrvB_GetBit(Com_stCodFrmDisbl, COM_STCODFRMDISBL_AC_BP) != FALSE)
    {
        (void)ComCIL_EnableDisableRxFrame(Com_stFrmRxEna, (uint8)COM_RXFRM_AC1_BP, FALSE);
        (void)ComCIL_EnableDisableRxFrame(Com_stFrmRxEna, (uint8)COM_RXFRM_AC01_BP, FALSE);
    }
    /* enable AC1 and AC_01 frame based on Com_stFrmRxEna2_CA[0] */
    else
    {
        /* nothing to do here (frames are already activated according to Com_stFrmRxEna2_CA[0] */
    }

     /**********************************************************************************************
     * Disable  AIRBG1,AIRBG01 and AIRBG02 frames if the AIRBAG is disabled in the vehicle using coding
     **********************************************************************************************/

     if (SrvB_GetBit(Com_stCodFrmDisbl, COM_STCODFRMDISBL_AIRBG_BP) != FALSE)
     {
        ComCIL_EnableDisableRxFrame(Com_stFrmRxEna, (uint8)COM_RXFRM_AIRBG1_BP, FALSE);
        ComCIL_EnableDisableRxFrame(Com_stFrmRxEna, (uint8)COM_RXFRM_AIRBG01_BP, FALSE);
        ComCIL_EnableDisableRxFrame(Com_stFrmRxEna, (uint8)COM_RXFRM_AIRBG02_BP, FALSE);
     }
     /* enable AIRBG1,AIRBG01 and AIRBG02 frames based on Com_stFrmRxEna2_CA[0] */
     else
     {
        /* nothing to do here (frames are already activated according to Com_stFrmRxEna2_CA[0] */
     }


    /**********************************************************************************************
     *  Disable both AWD1 and AWD02 frames if the AWD is disabled in the vehicle using coding     *
     **********************************************************************************************/
    if (SrvB_GetBit(Com_stCodFrmDisbl, COM_STCODFRMDISBL_AWD_BP) != FALSE)
    {
        (void)ComCIL_EnableDisableRxFrame(Com_stFrmRxEna, (uint8)COM_RXFRM_AWD1_BP, FALSE);
        (void)ComCIL_EnableDisableRxFrame(Com_stFrmRxEna, (uint8)COM_RXFRM_AWD02_BP, FALSE);
    }
    /* enable AWD1 and AWD02 frame based on Com_stFrmRxEna2_CA[0] */
    else
    {
        /* nothing to do here (frames are already activated according to Com_stFrmRxEna2_CA[0] */
    }


    /**********************************************************************************************
     *  Disable STS01 frame if the STS is disabled in the vehicle using coding     *
     **********************************************************************************************/
    if (SrvB_GetBit(Com_stCodFrmDisbl, COM_STCODFRMDISBL_STS_BP) != FALSE)
    {
        (void)ComCIL_EnableDisableRxFrame(Com_stFrmRxEna, (uint8)COM_RXFRM_STS01_BP, FALSE);    }
    /* enable STS01 frame based on Com_stFrmRxEna2_CA[0] */
    else
    {
        /* nothing to do here (frames are already activated according to Com_stFrmRxEna2_CA[0] */
    }


    /**********************************************************************************************
     * COM_RXFRM_PRKH01_BP is switched off in init
     * It will be started by ComCIL_Co_RxFrmEnaRuntime in runtime
     **********************************************************************************************/
    (void)ComCIL_EnableDisableRxFrame(Com_stFrmRxEna, (uint8)COM_RXFRM_PRKH01_BP, FALSE);


    /**********************************************************************************************
     * To enable GRA or ACC in service stations with the tester, there is a need to consider the
     * Cruise Control Selection switch (CoVMD_swtCCSel) to enable or disable the CAN frames CCTL and
     * ACCA.
     * The CAN frames ACCA and CCTL are activated as per the conditions below:
     * CoVMD_swtCCSel = 0 => ACCA, CCTL and Booster 1 frames are disabled.
     * CoVMD_swtCCSel = 1 => CCTL frame is activated as per Com_stFrmRxEna2_CA and ACCA and
     *                       Booster 1 frame are deactivated.
     * CoVMD_swtCCSel = 2 => ACCA, CCTL and Booster 1 frames are enabled as per Com_stFrmRxEna2_CA.
     **********************************************************************************************/

    /* Check the switch for Cruise Control Selection */
    switch (CoVMD_swtCCSel)
    {
        /* Check if Cruise Control is selected */
        case COVMD_CRCTL:
        {
            /* ACCA frame is disabled */
            (void)ComCIL_EnableDisableRxFrame(Com_stFrmRxEna, (uint8)COM_RXFRM_ACCA_BP, FALSE);

            /* Booster 1 frame is disabled */
            (void)ComCIL_EnableDisableRxFrame(Com_stFrmRxEna, (uint8)COM_RXFRM_BST1_BP, FALSE);

            /* CCTL frame will get activated as per Com_stFrmRxEna2_CA */
            break;
        }

        /* Check if Adaptive Cruise Control is selected */
        case COVMD_ACCI:
        {
            /* Both CCTL and ACCA frame will get activated as per Com_stFrmRxEna2_CA */
            break;
        }

        /* If both CCTL and ACCA are not selected (CoVMD_swtCCSel = 0) */
        default:
        {
            /* CCTL frame is disabled */
            (void)ComCIL_EnableDisableRxFrame(Com_stFrmRxEna, (uint8)COM_RXFRM_CCTL_BP, FALSE);

            /* ACCA frame is disabled */
            (void)ComCIL_EnableDisableRxFrame(Com_stFrmRxEna, (uint8)COM_RXFRM_ACCA_BP, FALSE);

            /* Booster 1 frame is disabled */
            (void)ComCIL_EnableDisableRxFrame(Com_stFrmRxEna, (uint8)COM_RXFRM_BST1_BP, FALSE);

            break;
        }
    }

    /*********************************************************************************************
     * Although CCTL (GRA_neu) CAN frame is disabled, we have to receive the message             *
     * Com_stCrCtlPan.15 from CCTL for plausibility check of ACC/CrCtl coding.                   *
     * Com_stCrCtlPan needs to be evaluated in order to calculate Com_stCrCtlPanCod.             *
     * To avoid timeout DFC to be reported, timeout diagnosis for the CCTL has to be deactived.  *
     * In order to receive the CCTL frame, the receive scheduler has to be started.              *
     *********************************************************************************************/
    if ((ComCIL_GetFrmEna(&Com_stFrmRxEna[0], COM_RXFRM_CCTL_BP) == FALSE) &&
        (COM_GET_RXFRMHDL(COM_RXFRM_CCTL_BP)  != COM_FRMHDL_UNUSED))          /* Check for valid frame handle */
    {
        /* timeout DFC reporting for CCTL frame is disabled */
        (void)FrmSch_DisTimeoutDsmRep(COM_GET_RXFRMHDL(COM_RXFRM_CCTL_BP), FRM_PREMERROR);
        /* enable scheduler for CCTL frame */
        (void)FrmSch_EnableFrame( COM_GET_RXFRMHDL(COM_RXFRM_CCTL_BP) );
    }

    /**********************************************************************************************
     * Long coding for enabling/disabling the STH01 frame: Receiving of STH01 and diagnose should
     * be inhibited if Long Coding (block 5) switches off the functionality
     **********************************************************************************************/

    if (BASSVRAPPL_HEATER_DIS == BasSvrAppl_swtLCodHeater)
    {
        (void)ComCIL_EnableDisableRxFrame(Com_stFrmRxEna, (uint8)COM_RXFRM_STH01_BP, FALSE);
    }

    /**********************************************************************************************
     * Long coding for enabling/disabling the ACC01 and ACC05 frame: Receiving of ACC01 and ACC05 *
     * and diagnose should be inhibited if Long Coding (block 6) switches off the functionality   *
     * ACC_01 and ACC05 shall be deactivated under the following conditions:                      *
     * if CrCtl and ACC deactivated (BasSvrAppl_swtCodCrCtlACC == BASSVRAPPL_CRCTLACC_DIS(0)) or  *
     * if cruise control is activated (BasSvrAppl_swtCodCrCtlACC ==  BASSVRAPPL_CRCTL(1))         *
     *                                                                                            *
     * ACC_01 and ACC05 shall be activated if BasSvrAppl_swtCodCrCtlACC == BASSVRAPPL_ACC (2) or  *
     * BasSvrAppl_swtCodCrCtlACC == COMCIL_CODCRCTLACC_ACCF2S (BASSVRAPPL_ACCF2S (3))             *
     * BasSvrAppl_swtCodCrCtlACC can have only 4 values 0,1,2,3                                   *
     *                                                                                            *
     * The use of COMCIL_CODCRCTLACC_ACCF2S instead of BASSVRAPPL_ACCF2S is for GS compatibility  *
     * reasons.                                                                                   *
     **********************************************************************************************/

    if ((BASSVRAPPL_ACC != BasSvrAppl_swtCodCrCtlACC) &&
        (COMCIL_CODCRCTLACC_ACCF2S != BasSvrAppl_swtCodCrCtlACC))
    {
        (void)ComCIL_EnableDisableRxFrame(Com_stFrmRxEna, (uint8)COM_RXFRM_ACC01_BP, FALSE);
        (void)ComCIL_EnableDisableRxFrame(Com_stFrmRxEna, (uint8)COM_RXFRM_ACC05_BP, FALSE);
    }

    /**********************************************************************************************
     * Long coding for enabling/disabling the TRLR01 frame: Receiving of TRLR01 and diagnose
     * should be inhibited if Long Coding (block 6) switches off the functionality
     **********************************************************************************************/

    if (BASSVRAPPL_TRLCTL_DIS == BasSvrAppl_swtCodTrlCtl)
    {
        (void)ComCIL_EnableDisableRxFrame(Com_stFrmRxEna, (uint8)COM_RXFRM_TRLR01_BP, FALSE);
    }

    /**********************************************************************************************
     * Long coding for enabling/disabling the LVL1/LVL02 frame: Receiving of LVL1 and diagnose
     * should be inhibited if Long Coding (block 6) switches off the functionality
     **********************************************************************************************/

    if (BASSVRAPPL_NIVEAU_DIS == BasSvrAppl_swtLCodNiveau)
    {
        (void)ComCIL_EnableDisableRxFrame(Com_stFrmRxEna, (uint8)COM_RXFRM_LVL1_BP, FALSE);
        (void)ComCIL_EnableDisableRxFrame(Com_stFrmRxEna, (uint8)COM_RXFRM_LVL02_BP, FALSE);
    }

    /**********************************************************************************************
     * Gearbox CAN frames shall be enabled only for non-manual transmission
     * (PT_stTraType != TRATYPE_MT_SY). But PT_stTraType is not available during init (is only
     * calculated during runtime!). So we disable frames here and enable them on demand during
     * runtime.
     **********************************************************************************************/

    (void)ComCIL_EnableDisableRxFrame(Com_stFrmRxEna, (uint8)COM_RXFRM_TSC1_BP, FALSE);
    (void)ComCIL_EnableDisableRxFrame(Com_stFrmRxEna, (uint8)COM_RXFRM_TSC2_BP, FALSE);
    (void)ComCIL_EnableDisableRxFrame(Com_stFrmRxEna, (uint8)COM_RXFRM_TSC3_BP, FALSE);
    (void)ComCIL_EnableDisableRxFrame(Com_stFrmRxEna, (uint8)COM_RXFRM_GME_BP, FALSE);
    (void)ComCIL_EnableDisableRxFrame(Com_stFrmRxEna, (uint8)COM_RXFRM_TSC6_BP, FALSE);
    (void)ComCIL_EnableDisableRxFrame(Com_stFrmRxEna, (uint8)COM_RXFRM_GBX01_BP, FALSE);
    (void)ComCIL_EnableDisableRxFrame(Com_stFrmRxEna, (uint8)COM_RXFRM_GBX02_BP, FALSE);
    (void)ComCIL_EnableDisableRxFrame(Com_stFrmRxEna, (uint8)COM_RXFRM_GBX03_BP, FALSE);
    (void)ComCIL_EnableDisableRxFrame(Com_stFrmRxEna, (uint8)COM_RXFRM_GBX04_BP, FALSE);

    /**********************************************************************************************
     * Long coding for enabling/disabling the BRK frames: Receiving of BRK and diagnose
     * should be inhibited if Long Coding (block 4) switches off the functionality
     **********************************************************************************************/

    if (BASSVRAPPL_ASRESP_DIS == BasSvrAppl_swtLCodAsrEsp)
    {
        (void)ComCIL_EnableDisableRxFrame(Com_stFrmRxEna, (uint8)COM_RXFRM_BRK1_BP, FALSE);
        (void)ComCIL_EnableDisableRxFrame(Com_stFrmRxEna, (uint8)COM_RXFRM_BRK2_BP, FALSE);
        (void)ComCIL_EnableDisableRxFrame(Com_stFrmRxEna, (uint8)COM_RXFRM_BRK3_BP, FALSE);
        (void)ComCIL_EnableDisableRxFrame(Com_stFrmRxEna, (uint8)COM_RXFRM_BRK4_BP, FALSE);
        (void)ComCIL_EnableDisableRxFrame(Com_stFrmRxEna, (uint8)COM_RXFRM_BRK5_BP, FALSE);
        (void)ComCIL_EnableDisableRxFrame(Com_stFrmRxEna, (uint8)COM_RXFRM_BRK11_BP, FALSE);
    }

    /**********************************************************************************************
     * BRK8-activation conditions can only be calculated at runtime, so it has to be deactivated
     * till the needed informations for the activation are available.
     **********************************************************************************************/

    (void)ComCIL_EnableDisableRxFrame(Com_stFrmRxEna, (uint8)COM_RXFRM_BRK8_BP, FALSE);

    /**********************************************************************************************
     * COM_RXFRM_SCU01_BP is switched off in init
     * It will be started by ComCIL_Co_RxFrmEnaRuntime in runtime
     **********************************************************************************************/

    (void)ComCIL_EnableDisableRxFrame(Com_stFrmRxEna, (uint8)COM_RXFRM_SCU01_BP, FALSE);

    /**********************************************************************************************
     * COM_RXFRM_ACC1_RX_BP is switched off in init
     * It will be started by ComCIL_Co_RxFrmEnaRuntime in runtime
     **********************************************************************************************/

    (void)ComCIL_EnableDisableRxFrame(Com_stFrmRxEna, (uint8)COM_RXFRM_ACC1_RX_BP, FALSE);

    /**********************************************************************************************
     * COM_RXFRM_TOS_BP is switched off in init
     * It will be started by ComCIL_Co_RxFrmEnaRuntime in runtime
     **********************************************************************************************/

    (void)ComCIL_EnableDisableRxFrame(Com_stFrmRxEna, (uint8)COM_RXFRM_TOS_BP, FALSE);
}


/*
 ***************************************************************************************************
 * ComCIL_Co_stFrmTxEna_inl
 * Get enabled receive/transmit frames and enable/disable receive/transmit frames
 *
 * \param    void
 * \return   void
 * \seealso  None
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

static inline void ComCIL_Co_stFrmTxEna_inl(void)
{
    uint bitpos;
    bool bCondition;

    /* --- enable/disable frames --------------------------------------------------------------- */
    for (bitpos = COM_TXFRM_FIRST_BP; bitpos <= COM_TXFRM_LAST_BP; bitpos ++)
    {
        /* set/clr depending on application parameter in Com_stFrmTxEna2_CA */
        (void)ComCIL_EnableDisableTxFrame( Com_stFrmTxEna,
                                           (uint8)bitpos,
                                           ComCIL_GetFrmEna(&Com_stFrmTxEna2_CA[0], (uint8)bitpos)
                                         );
    }

    /* --- enable/disable frames according to special conditions ------------------------------- */

    /**********************************************************************************************
     * COM_TXFRM_ENGDSPL_BP is switched off in init
     * It will be started by ComCIL_Co_TxFrmEnaRuntime in runtime
     **********************************************************************************************/

    (void)ComCIL_EnableDisableTxFrame(Com_stFrmTxEna, (uint8)COM_TXFRM_ENGDSPL_BP, FALSE);

    /**********************************************************************************************
     * COM_TXFRM_ACC1_TX_BP is switched off in init
     * It will be started by ComCIL_Co_TxFrmEnaRuntime in runtime
     **********************************************************************************************/

    (void)ComCIL_EnableDisableTxFrame(Com_stFrmTxEna, (uint8)COM_TXFRM_ACC1_TX_BP, FALSE);

    /**********************************************************************************************
     * The activation of ENGACTR1 depends on the activation of TRBCH1 or TRBCH2
     * It will be started depending on the condition
     **********************************************************************************************/
    /* check if TRBCH1 or TRBCH2 Reception is enabled and ENGACTR1 is enabled */
    /* MISRA RULE 33 VIOLATION: No side effects since function only gets frame enable status */
    bCondition = ( (ComCIL_GetFrmEna(&Com_stFrmRxEna2_CA[0], COM_RXFRM_TRBCH1_BP)) ||
                   (ComCIL_GetFrmEna(&Com_stFrmRxEna2_CA[0], COM_RXFRM_TRBCH2_BP))
                 ) &&
                 ComCIL_GetFrmEna(&Com_stFrmTxEna2_CA[0], COM_TXFRM_ENGACTR1_BP);

    (void)ComCIL_EnableDisableTxFrame(Com_stFrmTxEna, (uint8)COM_TXFRM_ENGACTR1_BP, bCondition);

    /**********************************************************************************************
     * WBA_01,WBA_02 and Handschalter_1 (MT1) CAN frame shall only be sent for manual transmission
     * (PT_stTraType != TRATYPE_MT_SY). But PT_stTraType is not available during init (is only
     * calculated during runtime!). So we disable frames here and enable them on demand during
     * runtime.
     **********************************************************************************************/

    (void)ComCIL_EnableDisableTxFrame(Com_stFrmTxEna, (uint8)COM_TXFRM_WBA01_BP, FALSE);
    (void)ComCIL_EnableDisableTxFrame(Com_stFrmTxEna, (uint8)COM_TXFRM_MT1_BP, FALSE);
    (void)ComCIL_EnableDisableTxFrame(Com_stFrmTxEna, (uint8)COM_TXFRM_WBA02_BP, FALSE);

    /* enable or disable of ENGSLV and ENGSLV01 CAN frame */
#if ( HESRV_HETYP_SY == HESRV_MASTERSLAVE)
    if (HESrv_stMSid == HESRV_MASTER)
    {
        /* disable slave ECU CAN frames on master */
        (void)ComCIL_EnableDisableTxFrame(Com_stFrmTxEna, COM_TXFRM_ENGSLV_BP, FALSE);
        (void)ComCIL_EnableDisableTxFrame(Com_stFrmTxEna, COM_TXFRM_ENGSLV01_BP, FALSE);
    }
    else
    {
        /* slave ECU CAN frames are already enabled/disabled according to calibration of Com_stFrmTxEna2_CA */
    }
#endif
}
__PRAGMA_USE__CODE__comcil__NormalSpeed__END


/**
 ***************************************************************************************************
 * ComCIL_Co_CalcNumCANBufUsd
 *
 * Calculates number of used CAN buffers/objects.
 *
 * \param   void
 * \arg     -
 * \return  void
 * \retval  -
 * \seealso Can_ReadMsgBuffer
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__comcil__NormalSpeed__START

static inline void ComCIL_Co_CalcNumCANBufUsd(void)
{
    uint i;

    for (i=0; i < COMCIL_NUMCANHANDLES_MAX; i++)
    {
        /* check if CAN Buffer is valid */
        if (Can_ReadMsgBuffer(i) != COMCIL_CANMSGBUF_INVALID)
        {
            Com_numCANBufUsd_mp ++;
        }
    }
}
__PRAGMA_USE__CODE__comcil__NormalSpeed__END

/**
 ***************************************************************************************************
 * ComCIL_Co_RxFrmEnaRuntime
 *
 * Enables RX frames during runtime.
 *
 * \param   void
 * \arg     -
 * \return  void
 * \retval  -
 * \seealso ComCIL_SetFrmEna
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__comcil__NormalSpeed__START

static inline void ComCIL_Co_RxFrmEnaRuntime(void)
{
    bool bCondition;

    /**********************************************************************************************
     * COM_RXFRM_SCU01_BP is switched off in init                                                 *
     * It will be started depending on the condition                                              *
     **********************************************************************************************/
    bCondition = ( (ComCIL_GetFrmEna(&Com_stFrmRxEna2_CA[0], COM_RXFRM_SCU01_BP)) &&   /* frame enabled */
                   (Com_stADS == (uint8)COM_STADS_ADS) );                              /* ADS coded */

    (void)ComCIL_EnableDisableRxFrame(Com_stFrmRxEna, (uint8)COM_RXFRM_SCU01_BP, bCondition);

    /**********************************************************************************************
     * COM_RXFRM_ACC1_RX_BP is switched off in init                                               *
     * It will be started depending on the condition                                              *
     **********************************************************************************************/
    /* check if ACC1 Reception is enabled */
    bCondition = ( (ComCIL_GetFrmEna(&Com_stFrmRxEna2_CA[0], COM_RXFRM_ACC1_RX_BP)) && /* frame ena */
                   (CoVMD_swtCCSel == (uint8)COVMD_ACCI) &&                            /* ACC is selected */
                   (SrvB_GetBit(Com_stCrCtlPan, COM_STCRCTL_CCSEL_BP)) &&              /* ACC present */
                   (DSM_GetDscPermission(FId_ComACCWrngCod))                           /* no ACC coding error */
                 );
    (void)ComCIL_EnableDisableRxFrame(Com_stFrmRxEna, (uint8)COM_RXFRM_ACC1_RX_BP, bCondition);

    /**********************************************************************************************
     * Depending on the activation by application of the CAN Rx Frame TOS,                        *
     * enable the reception of the TOS frame,if the TOS Sensor is present (Com_stTOSNoPrs == 0) *
     **********************************************************************************************/
    bCondition = (ComCIL_GetFrmEna(&Com_stFrmRxEna2_CA[0], (uint8)COM_RXFRM_TOS_BP) &&
                 (Com_stTOSNoPrs == 0));

    (void)ComCIL_EnableDisableRxFrame(Com_stFrmRxEna, (uint8)COM_RXFRM_TOS_BP, bCondition);

    #if (VARCOD_SY == 3)
    /**********************************************************************************************
     *  Disable Park Assistent frames if they are disabled in the vehicle using coding
     **********************************************************************************************/
    if (SrvB_GetBit(Com_stCodFrmDisbl, COM_STCODFRMDISBL_PRKH_BP) != FALSE)
    {
        (void)ComCIL_EnableDisableRxFrame(Com_stFrmRxEna, (uint8)COM_RXFRM_PRKH1_BP, FALSE);
        (void)ComCIL_EnableDisableRxFrame(Com_stFrmRxEna, (uint8)COM_RXFRM_PRKH01_BP, FALSE);
    }
    /* enable Park Assistent frames based on Com_stFrmRxEna2_CA[0] */
    else
    {
        bCondition = ComCIL_GetFrmEna(&Com_stFrmRxEna2_CA[0], (uint8)COM_RXFRM_PRKH1_BP);
        (void)ComCIL_EnableDisableRxFrame(Com_stFrmRxEna, (uint8)COM_RXFRM_PRKH1_BP, bCondition);

        bCondition = ComCIL_GetFrmEna(&Com_stFrmRxEna2_CA[0], (uint8)COM_RXFRM_PRKH01_BP);
        (void)ComCIL_EnableDisableRxFrame(Com_stFrmRxEna, (uint8)COM_RXFRM_PRKH01_BP, bCondition);
    }
    #else
    /**********************************************************************************************
     * Depending on the activation by application of the CAN Rx Frame PRKH01,
     * enable the reception of the PRKH01 frame,if the Sensor is present (Com_stPLAPrs == 1)
     **********************************************************************************************/
    bCondition = ( (ComCIL_GetFrmEna(&Com_stFrmRxEna2_CA[0], (uint8)COM_RXFRM_PRKH01_BP)) &&
                   (Com_stPLAPrs != FALSE) );

    (void)ComCIL_EnableDisableRxFrame(Com_stFrmRxEna, (uint8)COM_RXFRM_PRKH01_BP, bCondition);
    #endif

    /**********************************************************************************************
     * Gearbox CAN frames shall be enabled only for non-manual transmission
     * (PT_stTraType != TRATYPE_MT_SY). PT_stTraType is not available during init (is only
     * calculated during runtime!). So we enable them on demand during runtime.
     **********************************************************************************************/
    if (PT_stTraType != TRATYPE_MT_SY)
    {
        (void)ComCIL_EnableDisableRxFrame(Com_stFrmRxEna, (uint8)COM_RXFRM_TSC1_BP,
                                          ComCIL_GetFrmEna(&Com_stFrmRxEna2_CA[0], (uint8)COM_RXFRM_TSC1_BP));
        (void)ComCIL_EnableDisableRxFrame(Com_stFrmRxEna, (uint8)COM_RXFRM_TSC2_BP,
                                          ComCIL_GetFrmEna(&Com_stFrmRxEna2_CA[0], (uint8)COM_RXFRM_TSC2_BP));
        (void)ComCIL_EnableDisableRxFrame(Com_stFrmRxEna, (uint8)COM_RXFRM_TSC3_BP,
                                          ComCIL_GetFrmEna(&Com_stFrmRxEna2_CA[0], (uint8)COM_RXFRM_TSC3_BP));
        (void)ComCIL_EnableDisableRxFrame(Com_stFrmRxEna, (uint8)COM_RXFRM_GME_BP,
                                          ComCIL_GetFrmEna(&Com_stFrmRxEna2_CA[0], (uint8)COM_RXFRM_GME_BP));
        (void)ComCIL_EnableDisableRxFrame(Com_stFrmRxEna, (uint8)COM_RXFRM_TSC6_BP,
                                          ComCIL_GetFrmEna(&Com_stFrmRxEna2_CA[0], (uint8)COM_RXFRM_TSC6_BP));
        (void)ComCIL_EnableDisableRxFrame(Com_stFrmRxEna, (uint8)COM_RXFRM_GBX01_BP,
                                          ComCIL_GetFrmEna(&Com_stFrmRxEna2_CA[0], (uint8)COM_RXFRM_GBX01_BP));
        (void)ComCIL_EnableDisableRxFrame(Com_stFrmRxEna, (uint8)COM_RXFRM_GBX02_BP,
                                          ComCIL_GetFrmEna(&Com_stFrmRxEna2_CA[0], (uint8)COM_RXFRM_GBX02_BP));
        (void)ComCIL_EnableDisableRxFrame(Com_stFrmRxEna, (uint8)COM_RXFRM_GBX03_BP,
                                          ComCIL_GetFrmEna(&Com_stFrmRxEna2_CA[0], (uint8)COM_RXFRM_GBX03_BP));
        (void)ComCIL_EnableDisableRxFrame(Com_stFrmRxEna, (uint8)COM_RXFRM_GBX04_BP,
                                          ComCIL_GetFrmEna(&Com_stFrmRxEna2_CA[0], (uint8)COM_RXFRM_GBX04_BP));
    }

    /**********************************************************************************************
     * When using Long Coding, BRK8-activation is based on Com_stFrmRxEna2_CA[0].7 and ESP coding.
     * Without Long Coding, the activation of BRK8 depends on the application-switch
     * Com_swtBRK8EnaSel_C. Based on this switch, the BRK8-activation depends on GRA+, ACC coding
     * or only on Com_stFrmRxEna2_CA[0].7
     **********************************************************************************************/
    if (Com_swtBRK8EnaSel_C != 0)
    {
        /* check if BRK8 Reception is enabled and if GRA+ or ACC is coded */
        bCondition = (bool)( (ComCIL_GetFrmEna(&Com_stFrmRxEna2_CA[0], COM_RXFRM_BRK8_BP)) &&
                             (((CoVMD_swtCCSel == COVMD_CRCTL) &&
                               (SrvB_GetBit(CrCtl_stCrCtlConf, ACCI_CRCTLPLUS_ACTIVE))) ||
                              (CoVMD_swtCCSel == COVMD_ACCI))
                           );
    }
    else
    {
        /* check if BRK8 Reception is enabled */
        bCondition = ComCIL_GetFrmEna(&Com_stFrmRxEna2_CA[0], COM_RXFRM_BRK8_BP);
    }
    (void)ComCIL_EnableDisableRxFrame(Com_stFrmRxEna, (uint8)COM_RXFRM_BRK8_BP, bCondition);
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END


/**
 ***************************************************************************************************
 * ComCIL_Co_TxFrmEnaRuntime
 *
 * Enables TX frames during runtime.
 *
 * \param   void
 * \arg     -
 * \return  void
 * \retval  -
 * \seealso ComCIL_SetFrmEna
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__comcil__NormalSpeed__START

static inline void ComCIL_Co_TxFrmEnaRuntime(void)
{
    static uint8 Com_dTraTypeDly = 0;
    bool bCondition;

    /* Temporary WORKAROUND: */
    /* The check for Com_dTraTypeDly >= 1 is only necessary because PT_stTraType is not */
    /* available during init (i.e. currently is not calculated during init). */
    /* This workaround is necessary to avoid transmission of MT1, WBA01 and TSC2 until */
    /* PT_stTraType is not calculated. */
    /* => TO BE REMOVED AFTER PT_stTraType IS CORRECTED! */
    if (Com_dTraTypeDly >= 1)
    {
        /* -------------------------------------------------------------------------------------- */
        /* WBA_01 CAN frame shall only be sent for manual transmission */
        /* (PT_stTraType == TRATYPE_MT_SY). */
        /* MISRA RULE 33 VIOLATION: No side effects since function only gets frame enable status */
        bCondition = (PT_stTraType == TRATYPE_MT_SY) &&
                     (ComCIL_GetFrmEna(&Com_stFrmTxEna2_CA[0], COM_TXFRM_WBA01_BP) != FALSE);

        (void)ComCIL_EnableDisableTxFrame(Com_stFrmTxEna, (uint8)COM_TXFRM_WBA01_BP, bCondition);


        /* -------------------------------------------------------------------------------------- */
        /* Handschalter_1 (MT1) CAN frame shall only be sent for manual transmission */
        /* (PT_stTraType == TRATYPE_MT_SY). */
        /* MISRA RULE 33 VIOLATION: No side effects since function only gets frame enable status */
        bCondition = (PT_stTraType == TRATYPE_MT_SY) &&
                     (ComCIL_GetFrmEna(&Com_stFrmTxEna2_CA[0], COM_TXFRM_MT1_BP) != FALSE);

        (void)ComCIL_EnableDisableTxFrame(Com_stFrmTxEna, (uint8)COM_TXFRM_MT1_BP, bCondition);


        /* -------------------------------------------------------------------------------------- */
        /* TSC2 is switched off in init and enabled here during runtime */
        bCondition = ( (ComCIL_GetFrmEna(&Com_stFrmTxEna2_CA[0], (uint8)COM_TXFRM_TSC2_TX_BP)) && /* frame ena*/
                       (!ComCIL_GetFrmEna(Com_stFrmRxEna, (uint8)COM_RXFRM_TSC2_BP)) &&           /* receive frame not ena */
                       (PT_stTraType == TRATYPE_MT_SY)                                            /* no autom. gearbox */
                     );
        (void)ComCIL_EnableDisableTxFrame(Com_stFrmTxEna, (uint8)COM_TXFRM_TSC2_TX_BP, bCondition);

        /* -------------------------------------------------------------------------------------- */
        /* WBA_02 is switched off in init and enabled here during runtime */
        /* WBA_02 CAN frame shall only be sent for manual transmission */
        /* (PT_stTraType == TRATYPE_MT_SY). */
        /* MISRA RULE 33 VIOLATION: No side effects since function only gets frame enable status */
        bCondition = (PT_stTraType == TRATYPE_MT_SY) &&
                     (ComCIL_GetFrmEna(&Com_stFrmTxEna2_CA[0], COM_TXFRM_WBA02_BP) != FALSE);

        (void)ComCIL_EnableDisableTxFrame(Com_stFrmTxEna, (uint8)COM_TXFRM_WBA02_BP, bCondition);
    }
    else
    {
        Com_dTraTypeDly ++;
    }

    /**********************************************************************************************
     * COM_TXFRM_ENGDSPL_BP is switched off in init                                               *
     * It will be started depending on the condition                                              *
     **********************************************************************************************/
    /* check if ENGDSPL transmission is enabled */
    bCondition = ( (ComCIL_GetFrmEna(&Com_stFrmTxEna2_CA[0], COM_TXFRM_ENGDSPL_BP)) && /* ENGDSPL CAN frame enabled */
                   (CoVMD_swtCCSel == (uint8)COVMD_CRCTL) &&                           /* CrCtl coded */
                   (CrCtl_stDsplHighLine == 1) &&                                      /* high line display */
                   (SrvB_GetBit(Com_stCrCtlPan, COM_STCRCTL_CCSEL_BP) == FALSE) &&     /* cruise control present */
                   (SrvB_GetBit(CrCtl_stCrCtlConf, 3) != FALSE)                        /* cruise control high present */
                 );
    /* start ENGDSPL transmission depending on condition */
    (void)ComCIL_EnableDisableTxFrame(Com_stFrmTxEna, (uint8)COM_TXFRM_ENGDSPL_BP, bCondition);

    /**********************************************************************************************
     * COM_TXFRM_ACC1_TX_BP is switched off in init                                               *
     * It will be started depending on the condition                                              *
     **********************************************************************************************/
    /* check if ACC1 transmission is enabled */
    bCondition = ( (ComCIL_GetFrmEna(&Com_stFrmTxEna2_CA[0], COM_TXFRM_ACC1_TX_BP)) && /* frame ena*/
                   ((CoVMD_swtCCSel == (uint8)COVMD_CRCTL)||(CoVMD_swtCCSel == 0))&&   /* ACC/GRA is selected */
                   (!SrvB_GetBit(Com_stCrCtlPan, COM_STCRCTL_CCSEL_BP)) &&             /* GRA present */
                   (DSM_GetDscPermission(FId_ComACCWrngCod))                           /* no ACC coding error */
                 );
    (void)ComCIL_EnableDisableTxFrame(Com_stFrmTxEna, (uint8)COM_TXFRM_ACC1_TX_BP, bCondition);
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END


/*
 **************************************************************************************************
 * Function Name        : ComCIL_Co_stSigBlk_ini_inl
 * Function description : Initialisation process for CAN signal blocks
 *
 * Input messages       : Name                 Description
 *                        none                 -
 *
 * Output messages      : Name                 Description
 *                        Com_ctFrmRxTOut      Timeout counter accorsing to ECU
 *
 * Return value         : Name                 Description
 *                        void                 -
 **************************************************************************************************
 */

static inline void ComCIL_Co_stSigBlk_ini_inl(void)
{
    uint ecu_idx;

    /* set timeout status of frames according to ecu's to FALSE */
    for (ecu_idx = 0; ecu_idx < COM_STFRMRXTO_ARRAYSIZE; ecu_idx++)
    {
        /* set tester text (no Timeout) */
        Com_stFrmRxTOutTxt_mp[ecu_idx] = 0;
        Com_ctFrmRxTOut[ecu_idx]       = 0;
        ctFrmRxTOutSched[ecu_idx]      = 0;
        stFrmRxTOutTxt[ecu_idx]        = COM_STFRMRXTOUTTXT_NOTEXT;
        stFrmRxTOutNormVal[ecu_idx]    = COM_STFRMRXTOUTNORMVAL_NOTEXT;
    }
}


/*
 **************************************************************************************************
 * Function Name        : ComCIL_Co_TOutFadeout_inl
 * Function description : Fadeout timeout DFCs of CAN receive frames in case of BusOff, CAN
 *                        hardware error or NoCom error.
 *
 * Input messages       : Name                 Description
 *                        none                 -
 *
 * Output messages      : Name                 Description
 *                        none                 -
 *
 * Return value         : Name                 Description
 *                        void                 -
 **************************************************************************************************
 */

static inline void ComCIL_Co_TOutFadeout_inl(uint node)
{
    uint bitpos;
    uint8 errstat_u8 = 0;
    bool frmena_b;

    /* check for temporary CAN/NoCom error on this node */
    if ( DSM_GetDscPermission(*ComCIL_FIdComTOutFadeoutCANTmp_acs[node]) == FALSE )
    {
        /* check for final CAN/NoCom error on this node */
        if ( DSM_GetDscPermission(*ComCIL_FIdComTOutFadeoutCAN_acs[node]) == FALSE)
        {
            /* final CAN/NoCom error */
            /* set messages to configured replacement value upon final error and */
            /* allow healing of timeout DFCs during fadeout */
            errstat_u8 = FRM_FINALDEFECT | FRM_ALLOW_DSM_HEALING;
        }
        else
        {
            /* preliminary CAN/NoCom error */
            /* set messages to configured replacement value upon preliminary error and */
            /* allow healing of timeout DFCs during fadeout */
            errstat_u8 = FRM_PREMERROR | FRM_ALLOW_DSM_HEALING;
        }

        /* loop over all RX frames */
        for (bitpos = COM_RXFRM_FIRST_BP; bitpos <= COM_RXFRM_LAST_BP; bitpos++)
        {
            /* check if frame is enabled on the specified CAN node */
            frmena_b = (bool)ComCIL_GetFrmEna(ComCIL_stFrmRxEnaCAN_acu8[node], bitpos);

            /* if frame is enabled, disable timeout DSM reporting */
            if (frmena_b)
            {
                (void)FrmSch_DisTimeoutDsmRep(COM_GET_RXFRMHDL(bitpos), errstat_u8);
            }
        }
    }
    else /* CAN node ok */
    {
        /* loop over all RX frames */
        for (bitpos = COM_RXFRM_FIRST_BP; bitpos <= COM_RXFRM_LAST_BP; bitpos ++)
        {
            /* check if frame is enabled on the specified CAN node */
            frmena_b = (bool)ComCIL_GetFrmEna(ComCIL_stFrmRxEnaCAN_acu8[node], bitpos);

            /* if frame is enabled, enable timeout Dsm reporting */
            if (frmena_b)
            {
                (void)FrmSch_EnTimeoutDsmRep(COM_GET_RXFRMHDL(bitpos));
            }
        }
    }
}


/*
 **************************************************************************************************
 * Function Name        : ComCIL_Co_stFrmRxTOut
 * Function description : Get preliminary/final timeout status of RX CAN frames.
 *
 * Input messages       : Name                 Description
 *                        Com_stFrmRxEna       enable status of RX CAN frames
 *
 * Output messages      : Name                 Description
 *                        Com_stFrmRxTOutTmp   preliminary/final timeout status of RX CAN frames
 *                        Com_stFrmRxTOut      Permanent timeout status of Rx CAN frames
 *
 * Return value         : Name                 Description
 *                        void                 -
 **************************************************************************************************
 */

static inline void ComCIL_Co_stFrmRxTOut_inl(void)
{
    const FrmSch_SchedMsgTab_t *schedTab_ps;
    uint bitpos;
    uint8 stdeb_u8;
    uint8 ctTOutTmp;
    bool stTOutTmp;
    bool stTOutPerm;
    bool stTOutTst;
    static uint8 ctTOutDebRst;
    static bool bNoMonOld;

    /* if CAN diagnosis not active (TDiagStart or fadeout condition active) */
    /* NOTE: Only reset schedule counter in case fadeout condition gets inactive (i.e. */
    /*       falling edge). This is necessary, because otherwise during fadeout condition */
    /*       no preliminaray timeout error could be detected via timeout DFC and hence no */
    /*       replacement actions can be done. */
    if (SrvB_EdgeFalling(BusDiag_bNoMon, &bNoMonOld) != FALSE)
    {
        /* reset timeout reset debounce counter */
        ctTOutDebRst = 0;
    }
    else
    {
        /* increment timeout reset debounce counter */
        ctTOutDebRst = SrvB_Counter8(&ctTOutDebRst);
    }


    /* loop over all RX frames */
    for (bitpos = COM_RXFRM_FIRST_BP; bitpos <= COM_RXFRM_LAST_BP; bitpos++)
    {
        /* if frame is enabled, get preliminary timeout status */
        if ( ComCIL_GetFrmEna(Com_stFrmRxEna, bitpos) )
        {
            /* get pointer to scheduler table */
            schedTab_ps = &FrmSch_SchedTab_cs[COM_GET_RXFRMHDL(bitpos)];

            /* get debounce status of timeout DFC */
            if (schedTab_ps->dfctype_s == NULL)
            {
                stdeb_u8 = 0;
                stTOutTst = 0;
            }
            else
            {
				/* For the Running of the Code ( Reset Problem */
                /*stdeb_u8 = DSM_GetDebStatus(*schedTab_ps->dfctype_s);
                stTOutTst = DSM_GetSFCTst(DSM_GetCheckStatus(*schedTab_ps->dfctype_s));*/
            }

            /* get preliminary/final timeout status */
            stTOutTmp = SrvB_TstBitInMask(stdeb_u8, DSM_ST_DEB_PRELIM_DEF_MSK | DSM_ST_DEB_DEFECT_MSK);

            /* get final timeout status */
            stTOutPerm = SrvB_TstBitInMask(stdeb_u8,DSM_ST_DEB_DEFECT_MSK | DSM_ST_DEB_PRELIM_HEAL_MSK);

            /* set preliminary/final timeout status */
            ComCIL_SetFrmEna(Com_stFrmRxTOutTmp, bitpos, stTOutTmp);

            /* set permanent timeout status */
            ComCIL_SetFrmEna(Com_stFrmRxTOut, bitpos, stTOutPerm);

            /* set cycle flag status of timeout DFCs */
            ComCIL_SetFrmEna(Com_stFrmRxTOutTst, bitpos, stTOutTst);


            /* reset timeout debouncing after fadeout got inactive for temporary timeout time */
            if ((ctTOutDebRst < COM_CTTOUTDEBRST_MAX) && (schedTab_ps->schedTimeout_u8 != NULL))
            {
                /* convert temporary timeout time to "20ms counter steps" */
                /* ctTOutTmp = ((timeout count) * (schedule cycle time)) / DT */
               // ctTOutTmp = (uint8)SrvB_MulDiv16( ((*schedTab_ps->schedTimeout_u8) + 1),
               //                                   ComCIL_GetRxModeCycleTime_inl(COM_GET_RXFRMHDL(bitpos)),
               //                                   DT
               //                                 );

                /* if timeout debounce reset counter is less than temporary timeout counter, i.e. */
                /* reset debouncing of timeout DFC for temporary timeout time after fadeout got inactive */
               // if ((ctTOutDebRst < ctTOutTmp) && (schedTab_ps->dfctype_s != NULL))
               // {
                    /* reset debouncing of timeout DFC */
                //    DSM_ResetDebounce(*schedTab_ps->dfctype_s);
               // }
                //else
                //{
                    /* do nothing */
               // }
            }
            else
            {
                /* do nothing */
            }
        }
        else
        {
            /* clear timeout status for disabled frames */
            ComCIL_SetFrmEna(Com_stFrmRxTOutTmp, bitpos, FALSE);

            /* Clear permanent timeout status for disabled frames */
            ComCIL_SetFrmEna(Com_stFrmRxTOut, bitpos, FALSE);

        }
    }
}


/*
 **************************************************************************************************
 * Function Name        : ComCIL_Co_NoCom_inl
 * Function description : Checks a CAN node for No Communication error.
 *
 * Input messages       : Name                 Description
 *                        Com_stFrmRxTOutTmp   preliminary/final timeout status of RX frames
 *
 * Output messages      : Name                 Description
 *                        none                 -
 *
 * Return value         : Name                 Description
 *                        void                 -
 **************************************************************************************************
 */

static inline void ComCIL_Co_NoCom_inl(uint node)
{
    uint i;
    uint8 *stFrmRxEnaCAN_pu8;
    uint8 ctNoChk;
    bool stNoComChk;
    bool stNoComErr;

    /* get frame enable mask for the desired CAN node */
    stFrmRxEnaCAN_pu8 = ComCIL_stFrmRxEnaCAN_acu8[node];

    /* init variables */
    ctNoChk = 0;
    stNoComErr = FALSE;


    /* --- check if NoCom check is allowed (no CAN error on this node) ------------------------- */
    if ( DSM_GetDscPermission(*ComCIL_FIdComNoComFadeout_acs[node]) != FALSE )
    {
        /* check if NoCom error checking should be done      */
        /* NoCom check needs NOT to be done if               */
        /* - no preliminary/final timeout is active or       */
        /* - NoCom mask is calibrated to 0 or                */
        /* - no CAN frame is enabled on the desired CAN node */
        stNoComChk = !(ComCIL_IsFrmEnaMskZero(Com_stFrmRxTOutTmp, COM_STFRMRXENA_ARRAYSIZE) ||
                       ComCIL_IsFrmEnaMskZero(Com_stNoComMsk , COM_STFRMRXENA_ARRAYSIZE) ||
                       ComCIL_IsFrmEnaMskZero(stFrmRxEnaCAN_pu8, COM_STFRMRXENA_ARRAYSIZE)
                      );
    }
    else
    {
        /* CAN error => no NoCom check allowed */
        stNoComChk = FALSE;
    }


    /* --- NoCom Check ------------------------------------------------------------------------- */
    if (stNoComChk != FALSE)
    {
        /* iterate over array elements */
        for (i = 0; (i < COM_STFRMRXENA_ARRAYSIZE) && (stNoComChk != FALSE); i++)
        {
            /* do NoCom check only if frames are enabled and should be monitored */
            if ( (stFrmRxEnaCAN_pu8[i] & Com_stNoComMsk[i] ) != 0 )
            {
                /* No Communication error is detected if all frames on a CAN node            */
                /* (ComCIL_stFrmRxEnaCAN_acu8[node]) which should be monitored               */
                /* (Com_stNoComMsk ) are in preliminary/final timeout (Com_stFrmRxTOutTmp) */
                stNoComErr = ( ( stFrmRxEnaCAN_pu8[i] &
                                 Com_stNoComMsk[i] &
                                 ~Com_stFrmRxTOutTmp[i]
                               ) == 0
                             );
                /* if at least in one byte of the array no NoCom error is detected, there is no  */
                /* error, so stop iteration here */
                if (stNoComErr== FALSE)
                {
                    stNoComChk = FALSE;
                }
            }
            else
            {
                /* no check has been done for this byte, increment "no check" counter */
                ctNoChk ++;
            }
        }

        /* if "no check" counter equals the array size, no check has been performed, so */
        /* no error could have been detected */
        if (ctNoChk == COM_STFRMRXENA_ARRAYSIZE)
        {
            stNoComErr = FALSE;
        }
    }


    /* --- report NoCom error to DSM ----------------------------------------------------------- */

    /* check if there is no CAN error active (BusOff or HW error) */
    if ( DSM_GetDscPermission(*ComCIL_FIdComNoComFadeout_acs[node]) != FALSE )
    {
        /* MISRA RULE 86 VIOLATION: "Return value not used" is violated intentionally */
        /* report NoCom error to DSM */
        DSM_DebRepCheck( *ComCIL_DFCNoCom_acs[node],
                        (stNoComErr != FALSE) ? DSM_CHECK_RESULT_DEF : DSM_CHECK_RESULT_OK,
                        0,
                        (uint32)DT
                        );
    }
    else
    {
        /* reset debounce */
        DSM_ResetDebounce(*ComCIL_DFCNoCom_acs[node]);
    }
}


/*
 **************************************************************************************************
 * Function Name        : ComCIL_Co_stSigBlk_inl
 * Function description : Calculation for CAN signal blocks (timeout status ECU
 *                        and timeout counter of ECU
 *
 * Input messages       : Name                 Description
 *                        Com_ctFrmRxTOut      Timeout counter according to ECU
 *
 * Output messages      : Name                 Description
 *                        Com_ctFrmRxTOut      Timeout counter according to ECU
 *
 * Return value         : Name                 Description
 *                        void                 -
 **************************************************************************************************
 */

static inline void ComCIL_Co_stSigBlk_inl(void)
{
    FrmSch_SchedMsgTab_t * FrmSch_SchedLocal_ps;
    uint32 tiTOSchedTmp;
    uint16 ctFrmRxTOutTmp;
    uint ecu_idx, idx;
    uint8 map_val, frmhdl, mask;
    uint8 idxofs_u8, stTOut;
    bool stTOTmp, stTOTmpNoCheck, stTOutDFCRep, stTstdFlg;


    /* --- get index offset for Com_stFrmRxEna according to the selected CAN version ----------- */

    /* check which CAN version is selected */
    if ( SrvB_TstBitInMask(Com_stCANVer, COM_STCANVERMSK_V6) != FALSE )
    {
        /* CAN version V6.x selected (new CAN layout), frames for this layout start at this idx */
        idxofs_u8 = COM_STFRMRXENA_V6_STARTIDX;
    }
    else
    {
        /* CAN version V4.x selected (old CAN layout), frames for this layout start at this idx */
        idxofs_u8 = COM_STFRMRXENA_V4_STARTIDX;
    }


    /* --- calculate CAN signal blocks --------------------------------------------------------- */

    for (ecu_idx = 0; ecu_idx < COM_STFRMRXTO_ARRAYSIZE; ecu_idx++)
    {
        /*** check for timeout status of messages according to ecu's ***/
        for (idx = 0, stTOTmp = TRUE, stTOTmpNoCheck = TRUE, stTOutDFCRep = FALSE, stTstdFlg = TRUE;
             idx < COM_STFRMECUASGNMSK_ARRAYSIZE;
             idx++)
        {
            /* get ECU assignment */
            map_val = Com_stFrmECUAsgnMsk2_MAP[COM_GETFRMECUASGNMSKIDX(ecu_idx, idx)];

            /* check if at least one frame is enabled and the frame is also activated */
            mask = (map_val & Com_stFrmRxEna[idx + idxofs_u8]);
            if (mask)
            {
                stTOTmpNoCheck = FALSE;
                stTOTmp &= ((Com_stFrmRxTOutTmp[idx + idxofs_u8] & mask) == mask)||
                            !DSM_GetDscPermission(FId_ComSigBlkNoCom);
            }

            /*====================================================================================*/
            /*         Timeout Handling for each ECU in the CAN signal block                      */
            /*------------------------------------------------------------------------------------*/
            /* Check if any CAN frame of ECU (ecu_idx) has permanent timeout */
            stTOut = (map_val & Com_stFrmRxTOut[idx + idxofs_u8]);

            if (stTOut != 0)
            {
                /* Set the bit to report the signal block timeout DFC */
                stTOutDFCRep = TRUE;
            }
            else
            {
                /* Retain the previous state of stTOutDFCRep */
            }
            /*====================================================================================*/

            /* at least one timeout DFC associated to the timeout-sum-DFC is in final defect */
            stTstdFlg = stTstdFlg && ((Com_stFrmRxTOutTst[idx + idxofs_u8] & mask) == mask);

        }

        /*========================================================================================*/
        /*         Timeout Handling for each ECU in the CAN signal block                          */
        /*----------------------------------------------------------------------------------------*/
        /* A separate DFC is set for each ECU in case if one of its CAN frames (as calibrated in
         * Com_stFrmECUAsgnMsk2_MAP) has final timeout error. If none of the CAN frames are in
         * timeout, then the DFC is healed. These DFCs will have no debouncing since the debouncing
         * will be done by the Frame mangager for each DFC. */


        if (stTOutDFCRep != FALSE)
        {
            (void)DSM_RepCheck( *ComCIL_DFCComTOut_acs[ecu_idx],
                                 DSM_FAULT_PERCENT_100,
                                 DSM_TST_READY,
                                 DSM_DEBOUNCE_PERCENT_100,
                                 0 );
        }
        else
        {
            (void)DSM_RepCheck( *ComCIL_DFCComTOut_acs[ecu_idx],
                                 DSM_FAULT_PERCENT_00,
                                 (stTstdFlg != FALSE) ? DSM_TST_READY : DSM_TST_NOT_READY,
                                 DSM_DEBOUNCE_PERCENT_00,
                                 0 );
        }
        /*========================================================================================*/

        /* set tester text to 0 */
        if (stTOTmpNoCheck)
        {
            Com_stFrmRxTOutTxt_mp[ecu_idx]     = COM_STFRMRXTOUTTXT_NOTEXT;
            Com_stFrmRxTOutNormVal_mp[ecu_idx] = COM_STFRMRXTOUTNORMVAL_NOTEXT;
            /*Update the norm value and the tester text static variables,for diagnostics handling */
            stFrmRxTOutTxt[ecu_idx]            = COM_STFRMRXTOUTTXT_NOTEXT;
            stFrmRxTOutNormVal[ecu_idx]        = COM_STFRMRXTOUTNORMVAL_NOTEXT;
        }
        else
        {
            /* set norm value to calibration value */
            Com_stFrmRxTOutNormVal_mp[ecu_idx] = Com_stFrmRxTOutNormVal_CA[ecu_idx];
            stFrmRxTOutNormVal[ecu_idx]        = Com_stFrmRxTOutNormVal_CA[ecu_idx];
            /* set tester text to calibration value (Timeout) */
            if (stTOTmp)
            {
                /* for EPB tester text is different: */
                /* tester text value for frame available = 23, frame not available 24 */
                if ((Com_stFrmRxTOutNormVal_CA[ecu_idx] == 3) &&
                    (Com_stFrmRxTOutTxt_CA[ecu_idx] == 23))
                {
                   /* exceptionally for EPB the text needs to be calculated differently */
                    Com_stFrmRxTOutTxt_mp[ecu_idx] = Com_stFrmRxTOutTxt_CA[ecu_idx]+1;
                    stFrmRxTOutTxt[ecu_idx]        = Com_stFrmRxTOutTxt_CA[ecu_idx]+1;
                }
                else
                {
                    Com_stFrmRxTOutTxt_mp[ecu_idx] = Com_stFrmRxTOutTxt_CA[ecu_idx]-1;
                    stFrmRxTOutTxt[ecu_idx]        = Com_stFrmRxTOutTxt_CA[ecu_idx]-1;
                }
            }
            /* set tester text to calibration value (No Timeout) */
            else
            {
                Com_stFrmRxTOutTxt_mp[ecu_idx] = Com_stFrmRxTOutTxt_CA[ecu_idx];
                stFrmRxTOutTxt[ecu_idx]        = Com_stFrmRxTOutTxt_CA[ecu_idx];
            }
        }

        /*** update timeout counter for CAN signal blocks ***/
        /* get frame handle */
        if (Com_stFrmECUAsgn_CA[ecu_idx] < 0xFF)
        {
            frmhdl = COM_GET_RXFRMHDL(Com_stFrmECUAsgn_CA[ecu_idx]);
            FrmSch_SchedLocal_ps = (FrmSch_SchedMsgTab_t *)(uint32)&FrmSch_SchedTab_cs[frmhdl];
        }
        else
        {
            frmhdl = 0;
            FrmSch_SchedLocal_ps = NULL;
        }

        if (FrmSch_SchedLocal_ps != NULL)
        {
            /* check for timeout */
            if (ComCIL_GetFrmEna(Com_stFrmRxTOutTmp,Com_stFrmECUAsgn_CA[ecu_idx]))
            {
                /* increment counter using current task cycle */
                ctFrmRxTOutSched[ecu_idx]++;

                /* calculate time to detect a preliminary timeout */
                tiTOSchedTmp = SrvB_Mul32( ((*FrmSch_SchedLocal_ps->schedTimeout_u8) + 1),
                                           ComCIL_GetRxModeCycleTime_inl(frmhdl)
                                         );

                /* On 1st occurence of the timeout, the preliminary timeout time is already elapsed /
                 * So the Sched Timtout counter has to be set to the correspondig value */
                if (ctFrmRxTOutSched[ecu_idx] == 1)
                {
                    ctFrmRxTOutSched[ecu_idx] = SrvB_Div16( tiTOSchedTmp, DT );
                }

                /* counter_value = task_counter * task_schedule / (frame_schedule * tiToTmp) */
                ctFrmRxTOutTmp = SrvB_MulDiv16( ctFrmRxTOutSched[ecu_idx],
                                                DT,
                                                tiTOSchedTmp
                                               );
                /* Limit to 0x01 due to roundation faults */
                Com_ctFrmRxTOutTmp_mp[ecu_idx] = (uint8) SrvB_Limit(ctFrmRxTOutTmp, 0x01, 0xFF);
            }
            else
            {
                ctFrmRxTOutSched[ecu_idx] = 0;
                Com_ctFrmRxTOutTmp_mp[ecu_idx] = 0;
            }

            /* max hold function */
            if (Com_ctFrmRxTOutTmp_mp[ecu_idx] >= Com_ctFrmRxTOut[ecu_idx])
            {
                Com_ctFrmRxTOut[ecu_idx] = Com_ctFrmRxTOutTmp_mp[ecu_idx];
            }
        }
    }

    /*When Hybrid Vehicle is Selected  */
    #if(HEVTYP_SY>0)

        /* CAN version HYB selected , frames for this layout start at this idx */
        idxofs_u8 = COM_STFRMRXENA_HYB_STARTIDX;

        for (ecu_idx = 0; ecu_idx < COM_STFRMRXTO_HYB_ARRAYSIZE; ecu_idx++)
        {
            /*** check for timeout status of messages according to ecu's ***/
            for (idx = 0, stTOTmp = TRUE,  stTOutDFCRep = FALSE, stTstdFlg = TRUE;
                 idx < COM_STFRMRXENA_HYB_ARRAYSIZE; idx++)
            {
                /* get ECU assignment */
                map_val = Com_stFrmECUAsgnMskHyb_MAP[COM_GETFRMECUASGNMSKHYBIDX(ecu_idx , idx)];

                /* check if at least one frame is enabled and the frame is also activated */
                mask = (map_val & Com_stFrmRxEna[idx + idxofs_u8]);
                if (mask)
                {
                    stTOTmp &= ((Com_stFrmRxTOutTmp[idx + idxofs_u8] & mask) == mask)||
                                 !DSM_GetDscPermission(FId_ComSigBlkNoCom);
                }

                /*================================================================================*/
                /*         Timeout Handling for each ECU in the CAN signal block                  */
                /*--------------------------------------------------------------------------------*/
                /* Check if any CAN frame of ECU (ecu_idx) has permanent timeout */
                stTOut = (map_val & Com_stFrmRxTOut[idx + idxofs_u8]);

                if (stTOut != 0)
                {
                    /* Set the bit to report the signal block timeout DFC */
                    stTOutDFCRep = TRUE;
                }
                else
                {
                    /* Retain the previous state of stTOutDFCRep */
                }
                /*================================================================================*/

                /* at least one timeout DFC associated to the timeout-sum-DFC is in final defect */
                stTstdFlg &= ((Com_stFrmRxTOutTst[idx + idxofs_u8] & mask) == mask);
            }

            /*====================================================================================*/
            /*         Timeout Handling for each ECU in the CAN signal block                      */
            /*------------------------------------------------------------------------------------*/
            /* A separte DFC is set for each ECU in case if one of its CAN frames (as calibrated in
            * Com_stFrmECUAsgnMskHyb_MAP) has final timeout error. If none of the CAN frames are in
            * timeout, then the DFC is healed. These DFCs will have no debouncing since the debouncing
            * will be done by the Frame mangager for each DFC. */

            if (stTOutDFCRep != FALSE)
            {
            (void)DSM_RepCheck( *ComCIL_DFCComTOut_acs[ecu_idx+COM_STFRMRXTO_V4HYBSTRT],
                                 DSM_FAULT_PERCENT_100,
                                 DSM_TST_READY,
                                 DSM_DEBOUNCE_PERCENT_100,
                                 0 );
            }
            else
            {
            (void)DSM_RepCheck( *ComCIL_DFCComTOut_acs[ecu_idx+COM_STFRMRXTO_V4HYBSTRT],
                                 DSM_FAULT_PERCENT_00,
                                 (stTstdFlg != FALSE) ? DSM_TST_READY : DSM_TST_NOT_READY,
                                 DSM_DEBOUNCE_PERCENT_00,
                                 0 );
            }
            /*====================================================================================*/
       }
   #endif
}
/*
 **************************************************************************************************
 * Function Name        : ComCIL_EnaDisTxFrm
 * Function description : Enable/Disable TX frames. This function is used to enable/disable
 *                        the TX scheduler and enable/disable the CAN message.
 *
 * Input messages       : Name                 Description
 *                        none                 -
 *
 * Output messages      : Name                 Description
 *                        none                 -
 *
 * Return value         : Name                 Description
 *                        void                 -
 **************************************************************************************************
 */

__PRAGMA_USE__CODE__comcil__NormalSpeed__START

void ComCIL_EnaDisTxFrm(uint8 node_u8, bool ena_b)
{
    uint  bitpos;
    uint16 canhdl_u16;
    bool   frmena_b;

    /* loop over all TX frames */
    for (bitpos = COM_TXFRM_FIRST_BP; bitpos <= COM_TXFRM_LAST_BP; bitpos++)
    {
        /* check if frame is enabled on the specified CAN node */
        frmena_b = (bool)ComCIL_GetFrmEna(ComCIL_stFrmTxEnaCAN_acu8[node_u8], bitpos);

        if (frmena_b)
        {
            /* get CAN handle */
            canhdl_u16 = Frm_Ipdu_acs[COM_GET_TXFRMHDL(bitpos)].canhdl_u16;

            /* enable/disable scheduler according to the input */
            if (ena_b != FALSE)
            {
                /* enable scheduler */
                (void)FrmSch_EnableFrame( COM_GET_TXFRMHDL(bitpos) );

                /* enable CAN message */
                (void)Can_EnableMsg(canhdl_u16);
            }
            else
            {
                /* disable CAN message */
                (void)FrmSch_DisableFrame( COM_GET_TXFRMHDL(bitpos) );

                /* disable CAN message */
                (void)Can_DisableMsg(canhdl_u16);
            }
        }
        /* else: nothing to do */
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END

/*
 **************************************************************************************************
 * Function Name        : ComCIL_EnaDisRxFrm
 * Function description : Enable/Disable RX frames. This function is used to enable/disable
 *                        the RX scheduler and enable/disable the CAN message.
 *
 * Input messages       : Name                 Description
 *                        none                 -
 *
 * Output messages      : Name                 Description
 *                        none                 -
 *
 * Return value         : Name                 Description
 *                        void                 -
 **************************************************************************************************
 */

__PRAGMA_USE__CODE__comcil__NormalSpeed__START

void ComCIL_EnaDisRxFrm(uint8 node_u8, bool ena_b)
{
    uint  bitpos;
    uint16 canhdl_u16;
    bool   frmena_b;

    /* loop over all RX frames */
    for (bitpos = COM_RXFRM_FIRST_BP; bitpos <= COM_RXFRM_LAST_BP; bitpos++)
    {
        /* check if frame is enabled on the specified CAN node */
        frmena_b = (bool)ComCIL_GetFrmEna(ComCIL_stFrmRxEnaCAN_acu8[node_u8], bitpos);

        if (frmena_b)
        {
            /* get CAN handle */
            canhdl_u16 = Frm_Ipdu_acs[COM_GET_RXFRMHDL(bitpos)].canhdl_u16;

            /* enable/disable scheduler according to the input */
            if (ena_b != FALSE)
            {
                /* enable scheduler */
                (void)FrmSch_EnableFrame( COM_GET_RXFRMHDL(bitpos) );

                /* enable CAN message */
                (void)Can_EnableMsg(canhdl_u16);
            }
            else
            {
                /* disable CAN message */
                (void)FrmSch_DisableFrame( COM_GET_RXFRMHDL(bitpos) );

                /* disable CAN message */
                (void)Can_DisableMsg(canhdl_u16);
            }
        }
        /* else: nothing to do */
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END


/*
 **************************************************************************************************
 * Function Name        : ComCIL_SigBlk_Callback
 * Function description : Signal block callback function for diagnostics handling. The function
 *                        returns the norm value in the higher byte and the tester text
 *                        information in the lower byte to the tester.
 *
 * Input messages       : Name                   Description
 *                        none                   -
 *
 * Output messages      : Name                   Description
 *                        none                   -
 *
 * Return value         : Name                   Description
 *                        normval, testval       Normvalue available in the higher byte and the
 *                                               testval(Tester Val) is available in the lower byte
 *                                               of the returned value
 **************************************************************************************************
 */

__PRAGMA_USE__CODE__comcil__NormalSpeed__START

uint16 ComCIL_SigBlk_Callback(uint8 ecu_idx)
{
    uint16 result;
    uint8 normval;
    uint8 testval;
    /* Check if the ECU ID is within the range specified */
    if (ecu_idx < COM_STFRMRXTO_ARRAYSIZE)
    {
        normval = stFrmRxTOutNormVal[ecu_idx];
        testval = stFrmRxTOutTxt[ecu_idx];
    }
    else
    {
        normval  = COM_STFRMRXTOUTNORMVAL_NOTEXT;
        testval  = COM_STFRMRXTOUTTXT_NOTEXT;
    }
    result = (uint16)normval << 8;
    return (result | (uint16)testval);
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END


/*
 **************************************************************************************************
 * Function Name        : ComCIL_GetRxModeCycleTime_inl
 * Function description : Returns the scheduler time cycle for the given Frm receive handle.
 *
 * Input messages       : Name                   Description
 *                        none                   -
 *
 * Output messages      : Name                   Description
 *                        none                   -
 *
 * Return value         : Name                   Description
 *                        tiCycl_u32             scheduler cycle time
 **************************************************************************************************
 */

static inline uint32 ComCIL_GetRxModeCycleTime_inl(uint8 frmhdl_u8)
{
    uint32 tiCycl_u32 = 0;
    uint idx;

    /* loop over RX scheduler information */
    for (idx = 0; idx < (uint)(sizeof(ComCIL_RxSchedInfo)/sizeof(ComCIL_SchedInfo_t)); idx++)
    {
        /* if given handle is within the scheduler handle range */
        if ( (frmhdl_u8 >= ComCIL_RxSchedInfo[idx].dHndlStrt_u8) &&
             (frmhdl_u8 < ComCIL_RxSchedInfo[idx].dHndlEnd_u8) )
        {
            /* get scheduler cycle time for the given handle */
            tiCycl_u32 = ComCIL_RxSchedInfo[idx].tiCycl_u32;
        }
    }

    return (tiCycl_u32);
}


/*
 **************************************************************************************************
 * Function name        : ComCIL_RxDisbldFrm_inl
 * Function description : Disables error checking for the given disabled FRM and starts
 *                        the receive frame scheduler.
 *
 * Input messages       : Name                   Description
 *                        none                   -
 *
 * Output messages      : Name                   Description
 *                        none                   -
 *
 * Return value         : Name                   Description
 *                        none
 **************************************************************************************************
 */

static inline void ComCIL_RxDisbldFrm_inl(uint bitpos)
{
    if ((ComCIL_GetFrmEna(&Com_stFrmRxEna[0], bitpos) == FALSE) &&
        (COM_GET_RXFRMHDL(bitpos) != COM_FRMHDL_UNUSED))  /* Check for valid frame handle */
    {
        /* Disable error checking for diabled frame */
        ComCIL_DisblErrCheck(bitpos);

        /* Enable scheduler for disabled frame */
        (void)FrmSch_EnableFrame(COM_GET_RXFRMHDL(bitpos));
    }
}


/*
 **************************************************************************************************
 * Function Name        : ComCIL_Co_CodFrmDisbl_inl
 * Function description : Function collects all possible coding variants and proiveds a common
 *                        coding interface.
 *
 * Output messages      : Name                   Description
 *                        none                   -
 *
 * Return value         : Name                   Description
 *
 **************************************************************************************************
 */

static inline void ComCIL_Co_CodFrmDisbl_inl(void)
{
    uint8 stFuncCode;
    bool bFCodDisbl;
    bool bLCodDisbl;
    bool bCodDisbl;

    /* -------------------------------------------------------------------------------------- */
    /* check if AC is disabled via coding                                                     */
    /* -------------------------------------------------------------------------------------- */

    /* check AC function coding */
    if ( SrvB_GetBit(BasSvrAppl_stFCodPresent, BASSVRAPPL_STPOS_AC_BP) != FALSE )
    {
        /* Check for the proper fuction code - only the info of AC type is extracted */
        stFuncCode = (uint8)SrvB_GetBitField( BasSvrAppl_swtFCodAC,
                                              BASSVRAPPL_CODE_AC_BP,
                                              BASSVRAPPL_ACTYP_FRCTRQ_LEN );

        bFCodDisbl = (((stFuncCode == BASSVRAPPL_AC_CAN_TRQ_AIRT) ||
                         (stFuncCode == BASSVRAPPL_AC_CAN_TRQ_COOLP) ||
                         (stFuncCode == BASSVRAPPL_AC_CAN_TRQ_CAN)) == FALSE);
    }
    else
    {
        bFCodDisbl = FALSE;
    }

    /* check long coding */
    #if (VARCOD_SY == 1)
    bLCodDisbl = (BasSvrAppl_swtLCodAC == BASSVRAPPL_AC_DIS);
    #else
    bLCodDisbl = FALSE;
    #endif

    /* check concern coding */
    #if (VARCOD_SY == 3)
    bCodDisbl = (BasSvrAppl_swtCodAC == BASSVRAPPL_AC_CON_DIS);
    #else
    bCodDisbl = FALSE;
    #endif

    /* set status if AC is disabled via coding to Com_stCodFrmDisbl.0 */
    SrvB_PutBit(Com_stCodFrmDisbl,
                COM_STCODFRMDISBL_AC_BP,
                (bool)(bFCodDisbl || bLCodDisbl || bCodDisbl));


    /* -------------------------------------------------------------------------------------- */
    /* check if Airbag is disabled via coding                                                 */
    /* -------------------------------------------------------------------------------------- */

    if ( SrvB_GetBit(BasSvrAppl_stFCodPresent, BASSVRAPPL_STPOS_AIRBG1_BP) != FALSE )
    {
        bFCodDisbl = (BasSvrAppl_swtFCodAIRBG1 == FALSE);
    }
    else
    {
        bFCodDisbl = FALSE;
    }

    /* check concern coding */
    #if (VARCOD_SY == 3)
    bCodDisbl = (BasSvrAppl_swtCodAirb == BASSVRAPPL_COD_AIRBAG_DIS);
    #else
    bCodDisbl = FALSE;
    #endif

    /* set status if AIRBAG is disabled via coding */
    SrvB_PutBit(Com_stCodFrmDisbl,
                COM_STCODFRMDISBL_AIRBG_BP,
                (bool)(bFCodDisbl || bCodDisbl));


    /* -------------------------------------------------------------------------------------- */
    /* check if AWD is disabled via coding                                                    */
    /* -------------------------------------------------------------------------------------- */

    /* check long or concern coding */
    #if ( (VARCOD_SY == 1) || (VARCOD_SY == 3) )
    bCodDisbl = (BasSvrAppl_swtLCodPrePost == COM_BASSVRAPPL_PREPOST_DIS);
    #else
    bCodDisbl = FALSE;
    #endif

    /* set status if AWD is disabled via coding */
    SrvB_PutBit(Com_stCodFrmDisbl,
                COM_STCODFRMDISBL_AWD_BP,
                (bool)(bCodDisbl));


    /* -------------------------------------------------------------------------------------- */
    /* check if Park Assistent is disabled via coding                                         */
    /* -------------------------------------------------------------------------------------- */

    /* check concern coding */
    #if (VARCOD_SY == 3)
    bCodDisbl = (BasSvrAppl_swtCodPark == COM_BASSVRAPPL_PARK_DIS);
    #else
    bCodDisbl = FALSE;
    #endif

    /* set status if Park Assistent is disabled via coding */
    SrvB_PutBit(Com_stCodFrmDisbl,
                COM_STCODFRMDISBL_PRKH_BP,
                (bool)(bCodDisbl));


    /* -------------------------------------------------------------------------------------- */
    /* check if Satellite Tracking System is disabled via coding                              */
    /* -------------------------------------------------------------------------------------- */

    /* check long or concern coding */
    #if ( (VARCOD_SY == 1) || (VARCOD_SY == 3) )
    bCodDisbl = (BasSvrAppl_swtLCodSTS == COM_BASSVRAPPL_STS_DIS);
    #else
    bCodDisbl = FALSE;
    #endif

    /* set status if STS is disabled via coding */
    SrvB_PutBit(Com_stCodFrmDisbl,
                COM_STCODFRMDISBL_STS_BP,
                (bool)(bCodDisbl));
}
