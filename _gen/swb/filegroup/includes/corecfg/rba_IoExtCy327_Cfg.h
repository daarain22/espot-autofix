/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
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
*
*************************************************************************
* List Of Changes
*
* $History$
*
*
***************************************************************************************************
</RBHead>*/

#ifndef RBA_IOEXTCY327_CFG_H
#define RBA_IOEXTCY327_CFG_H

#define RBA_IOEXTCY327_MEMMAP_H              "rba_IoExtCy327_MemMap.h"
#define RBA_IOEXTCY327_CFG_MODULE_ACTIVE   STD_ON                


#if (RBA_IOEXTCY327_CFG_MODULE_ACTIVE == STD_ON)
/*=================================DIO MARCOS====================================*/
#define RBA_IOEXTCY327_DIO_CFG_API                                             STD_OFF


#define RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT   STD_OFF               
#define RBA_IOEXTCY327_CFG_MEM_API    STD_OFF               
#define RBA_IOEXTCY327_CFG_DIAGPWR_API     STD_ON                
#define RBA_IOEXTCY327_CFG_VERSION_INFO_API   STD_ON                
#define RBA_IOEXTCY327_CFG_STC_API                                             STD_ON
#define RBA_IOEXTCY327_CFG_CAN_WAKEUP_LOCK_ENABLE_API                          STD_OFF
#define RBA_IOEXTCY327_CAN_RX_XMCUDIO                                          0xFFFF
#define RBA_IOEXTCY327_NUM_CHIPS 1u
#define RBA_IOEXTCY327_CFG_EVT_MODULE_ACTIVE   STD_OFF 
#define RBA_IOEXTCY327_CFG_MRLY_DIAG_MODULE_ACTIVE   STD_ON 

#define RBA_IOEXTCY327_CFG_MAX_NO_MRLY 1

#define rba_IoExtCy327Conf_rba_IoExtCy327_SignalMrly_rba_IoSigPwr_SignalMrly   0x00
#define rba_IoExtCy327Conf_rba_IoExtCy327_SignalVltSply_rba_IoExtCy327_SignalVltSply_GS1 0x01
#define rba_IoExtCy327Conf_rba_IoExtCy327_SignalVltSply_rba_IoExtCy327_SignalVltSply_GS2 0x02
#define rba_IoExtCy327Conf_rba_IoExtCy327_SignalVltSply_rba_IoExtCy327_SignalVltSply_GS3 0x03
#define RBA_IOEXTCY327_MAXNO_VLTSPLY_SIGNALS  3
#define RBA_IOEXTCY327_CFG_VLT_SPLY_MODULE_ACTIVE   STD_ON 

#define RBA_IOEXTCY327_MAXNO_MRLY_VLTSPLY_EVT_SIGNALS  4
#define RBA_IOEXTCY327_NUM_TIMER_SIGNALS 1
#define rba_IoExtCy327Conf_rba_IoExtCy327_SignalRtc_StopCounter                0x00
#define RBA_IOEXTCY327_CFG_NUM_CONFIGSETS         1


                                                                     
/*-----------------------------------------------------------------* 
 * RBA_IOEXTCY327_ASWSet (original)          
 *-----------------------------------------------------------------*/
#define RBA_IOEXTCY327_ASWSET_LEN                 7
#define RBA_IOEXTCY327_ASWSET_SEQ                  \
            RBA_IOEXTCY327_WR_RESP3          |    0x0u      ,\
            RBA_IOEXTCY327_WR_RESP2          |    0x0u      ,\
            RBA_IOEXTCY327_WR_RESP1          |    0x0u      ,\
            RBA_IOEXTCY327_WR_RESP0          |    0x0u      ,\
            RBA_IOEXTCY327_RD_REQUHI         |    0x0u      ,\
            RBA_IOEXTCY327_RD_REQULO         |    0x0u      ,\
            RBA_IOEXTCY327_RD_RESP_TIME      |    0x0u
#define RBA_IOEXTCY327_WR_IDX_WR_RESP3            0
#define RBA_IOEXTCY327_WR_IDX_WR_RESP2            1
#define RBA_IOEXTCY327_WR_IDX_WR_RESP1            2
#define RBA_IOEXTCY327_WR_IDX_WR_RESP0            3
#define RBA_IOEXTCY327_WR_IDX_RD_REQUHI           4
#define RBA_IOEXTCY327_WR_IDX_RD_REQULO           5
#define RBA_IOEXTCY327_WR_IDX_RD_RESP_TIME        6
                                                                     
/*-----------------------------------------------------------------* 
 * RBA_IOEXTCY327_DIAGet (original)          
 *-----------------------------------------------------------------*/
#define RBA_IOEXTCY327_DIAGET_LEN                 2
#define RBA_IOEXTCY327_DIAGET_SEQ                  \
            RBA_IOEXTCY327_RD_DIA_Gx_REG     |    0x0u      ,\
            RBA_IOEXTCY327_RD_DIA_Gx_SCG     |    0x0u
#define RBA_IOEXTCY327_DG_IDX_RD_DIA_Gx_REG       0
#define RBA_IOEXTCY327_DG_IDX_RD_DIA_Gx_SCG       1
                                                                     
/*-----------------------------------------------------------------* 
 * RBA_IOEXTCY327_INISet (original)          
 *-----------------------------------------------------------------*/
#define RBA_IOEXTCY327_INISET_LEN                 8
#define RBA_IOEXTCY327_INISET_SEQ                  \
            RBA_IOEXTCY327_RD_IDENT          |    0x0u      ,\
            RBA_IOEXTCY327_RD_REV            |    0x0u      ,\
            RBA_IOEXTCY327_RD_STC_CON        |    0x0u      ,\
            RBA_IOEXTCY327_RD_MR             |    0x0u      ,\
            RBA_IOEXTCY327_RD_STATUS         |    0x0u      ,\
            RBA_IOEXTCY327_RD_INIT           |    0x0u      ,\
            RBA_IOEXTCY327_RD_WAK_CAN        |    0x0u      ,\
            RBA_IOEXTCY327_RD_WAKPIN_INI     |    0x0u
#define RBA_IOEXTCY327_IN_IDX_RD_IDENT            0
#define RBA_IOEXTCY327_IN_IDX_RD_REV              1
#define RBA_IOEXTCY327_IN_IDX_RD_STC_CON          2
#define RBA_IOEXTCY327_IN_IDX_RD_MR               3
#define RBA_IOEXTCY327_IN_IDX_RD_STATUS           4
#define RBA_IOEXTCY327_IN_IDX_RD_INIT             5
#define RBA_IOEXTCY327_IN_IDX_RD_WAK_CAN          6
#define RBA_IOEXTCY327_IN_IDX_RD_WAKPIN_INI       7
                                                                     
/*-----------------------------------------------------------------* 
 * RBA_IOEXTCY327_MRSet (original)          
 *-----------------------------------------------------------------*/
#define RBA_IOEXTCY327_MRSET_LEN                  7
#define RBA_IOEXTCY327_MRSET_SEQ                   \
            RBA_IOEXTCY327_UNLOCK            |    0x0u      ,\
            RBA_IOEXTCY327_WR_FIN_WAK        |    0x10u     ,\
            RBA_IOEXTCY327_RD_IDENT0         |    0x0u      ,\
            RBA_IOEXTCY327_RD_IDENT1         |    0x0u      ,\
            RBA_IOEXTCY327_RD_IDENT0         |    0x0u      ,\
            RBA_IOEXTCY327_WR_STATUS         |    0x40u     ,\
            RBA_IOEXTCY327_LOCK              |    0x0u
#define RBA_IOEXTCY327_MR_IDX_UNLOCK              0
#define RBA_IOEXTCY327_MR_IDX_WR_FIN_WAK          1
#define RBA_IOEXTCY327_MR_IDX_RD_IDENT0           2
#define RBA_IOEXTCY327_MR_IDX_RD_IDENT1           3
#define RBA_IOEXTCY327_MR_IDX_WR_STATUS           5
#define RBA_IOEXTCY327_MR_IDX_LOCK                6
                                                                     
/*-----------------------------------------------------------------* 
 * RBA_IOEXTCY327_NVRrd (original)          
 *-----------------------------------------------------------------*/
#define RBA_IOEXTCY327_NVRRD_LEN                  2
#define RBA_IOEXTCY327_NVRRD_SEQ                   \
            RBA_IOEXTCY327_WR_CUI_ADR        |    0x0u      ,\
            RBA_IOEXTCY327_RD_CUI            |    0x0u
#define RBA_IOEXTCY327_NR_IDX_WR_CUI_ADR          0
#define RBA_IOEXTCY327_NR_IDX_RD_CUI              1
                                                                     
/*-----------------------------------------------------------------* 
 * RBA_IOEXTCY327_NVRwr (original)          
 *-----------------------------------------------------------------*/
#define RBA_IOEXTCY327_NVRWR_LEN                  4
#define RBA_IOEXTCY327_NVRWR_SEQ                   \
            RBA_IOEXTCY327_UNLOCK            |    0x0u      ,\
            RBA_IOEXTCY327_WR_CUI_ADR        |    0x0u      ,\
            RBA_IOEXTCY327_WR_CUI            |    0x0u      ,\
            RBA_IOEXTCY327_LOCK              |    0x0u
#define RBA_IOEXTCY327_NW_IDX_UNLOCK              0
#define RBA_IOEXTCY327_NW_IDX_WR_CUI_ADR          1
#define RBA_IOEXTCY327_NW_IDX_WR_CUI              2
#define RBA_IOEXTCY327_NW_IDX_LOCK                3
                                                                     
/*-----------------------------------------------------------------* 
 * RBA_IOEXTCY327_PSOFSet (original)          
 *-----------------------------------------------------------------*/
#define RBA_IOEXTCY327_PSOFSET_LEN                8
#define RBA_IOEXTCY327_PSOFSET_SEQ                 \
            RBA_IOEXTCY327_UNLOCK            |    0x0u      ,\
            RBA_IOEXTCY327_WR_FIN_WAK        |    0x10u     ,\
            RBA_IOEXTCY327_RD_IDENT0         |    0x0u      ,\
            RBA_IOEXTCY327_RD_IDENT1         |    0x0u      ,\
            RBA_IOEXTCY327_RD_IDENT0         |    0x0u      ,\
            RBA_IOEXTCY327_RD_WAK            |    0x0u      ,\
            RBA_IOEXTCY327_WR_STATUS         |    0x40u     ,\
            RBA_IOEXTCY327_LOCK              |    0x0u
#define RBA_IOEXTCY327_PSOF_IDX_UNLOCK            0
#define RBA_IOEXTCY327_PSOF_IDX_WR_FIN_WAK        1
#define RBA_IOEXTCY327_PSOF_IDX_RD_IDENT0         2
#define RBA_IOEXTCY327_PSOF_IDX_RD_IDENT1         3
#define RBA_IOEXTCY327_PSOF_IDX_RD_WAK            5
#define RBA_IOEXTCY327_PSOF_IDX_WR_STATUS         6
#define RBA_IOEXTCY327_PSOF_IDX_LOCK              7
                                                                     
/*-----------------------------------------------------------------* 
 * RBA_IOEXTCY327_PWRGet (original)          
 *-----------------------------------------------------------------*/
#define RBA_IOEXTCY327_PWRGET_LEN                 15
#define RBA_IOEXTCY327_PWRGET_SEQ                  \
            RBA_IOEXTCY327_RD_STATUS         |    0x0u      ,\
            RBA_IOEXTCY327_RD_INIT           |    0x0u      ,\
            RBA_IOEXTCY327_RD_WAK            |    0x0u      ,\
            RBA_IOEXTCY327_RD_WAK_CAN        |    0x0u      ,\
            RBA_IOEXTCY327_RD_REGOV          |    0x0u      ,\
            RBA_IOEXTCY327_RD_CAN_DIAG       |    0x0u      ,\
            RBA_IOEXTCY327_RD_VREG           |    0x0u      ,\
            RBA_IOEXTCY327_RD_CONF           |    0x0u      ,\
            RBA_IOEXTCY327_RD_WAKPIN_INI     |    0x0u      ,\
            RBA_IOEXTCY327_RD_SYSSTAT        |    0x0u      ,\
            RBA_IOEXTCY327_RD_STC_CON        |    0x0u      ,\
            RBA_IOEXTCY327_RD_CUI_ADR        |    0x0u      ,\
            RBA_IOEXTCY327_RD_CUI            |    0x0u      ,\
            RBA_IOEXTCY327_RD_MR             |    0x0u      ,\
            RBA_IOEXTCY327_RD_AB1_LOCK       |    0x0u
#define RBA_IOEXTCY327_RP_IDX_RD_STATUS           0
#define RBA_IOEXTCY327_RP_IDX_RD_INIT             1
#define RBA_IOEXTCY327_RP_IDX_RD_WAK              2
#define RBA_IOEXTCY327_RP_IDX_RD_WAK_CAN          3
#define RBA_IOEXTCY327_RP_IDX_RD_REGOV            4
#define RBA_IOEXTCY327_RP_IDX_RD_CAN_DIAG         5
#define RBA_IOEXTCY327_RP_IDX_RD_VREG             6
#define RBA_IOEXTCY327_RP_IDX_RD_CONF             7
#define RBA_IOEXTCY327_RP_IDX_RD_WAKPIN_INI       8
#define RBA_IOEXTCY327_RP_IDX_RD_SYSSTAT          9
#define RBA_IOEXTCY327_RP_IDX_RD_STC_CON          10
#define RBA_IOEXTCY327_RP_IDX_RD_CUI_ADR          11
#define RBA_IOEXTCY327_RP_IDX_RD_CUI              12
#define RBA_IOEXTCY327_RP_IDX_RD_MR               13
#define RBA_IOEXTCY327_RP_IDX_RD_AB1_LOCK         14
                                                                     
/*-----------------------------------------------------------------* 
 * RBA_IOEXTCY327_QERGet (original)          
 *-----------------------------------------------------------------*/
#define RBA_IOEXTCY327_QERGET_LEN                 3
#define RBA_IOEXTCY327_QERGET_SEQ                  \
            RBA_IOEXTCY327_RD_REQUHI         |    0x0u      ,\
            RBA_IOEXTCY327_RD_REQULO         |    0x0u      ,\
            RBA_IOEXTCY327_RD_RESP_TIME      |    0x0u
#define RBA_IOEXTCY327_RQ_IDX_RD_REQUHI           0
#define RBA_IOEXTCY327_RQ_IDX_RD_REQULO           1
#define RBA_IOEXTCY327_RQ_IDX_RD_RESP_TIME        2
                                                                     
/*-----------------------------------------------------------------* 
 * RBA_IOEXTCY327_RdInit (original)          
 *-----------------------------------------------------------------*/
#define RBA_IOEXTCY327_RDINIT_LEN                 1
#define RBA_IOEXTCY327_RDINIT_SEQ                  \
            RBA_IOEXTCY327_RD_INIT           |    0x0u
#define RBA_IOEXTCY327_PM_IDX_RD_INIT             0
                                                                     
/*-----------------------------------------------------------------* 
 * RBA_IOEXTCY327_STCGet (original)          
 *-----------------------------------------------------------------*/
#define RBA_IOEXTCY327_STCGET_LEN                 4
#define RBA_IOEXTCY327_STCGET_SEQ                  \
            RBA_IOEXTCY327_RD_STC_TRIG       |    0x0u      ,\
            RBA_IOEXTCY327_RD_STC2           |    0x0u      ,\
            RBA_IOEXTCY327_RD_STC1           |    0x0u      ,\
            RBA_IOEXTCY327_RD_STC0           |    0x0u
#define RBA_IOEXTCY327_SG_IDX_RD_STC_TRIG         0
#define RBA_IOEXTCY327_SG_IDX_RD_STC2             1
#define RBA_IOEXTCY327_SG_IDX_RD_STC1             2
#define RBA_IOEXTCY327_SG_IDX_RD_STC0             3
                                                                     
/*-----------------------------------------------------------------* 
 * RBA_IOEXTCY327_STCSet (original)          
 *-----------------------------------------------------------------*/
#define RBA_IOEXTCY327_STCSET_LEN                 15
#define RBA_IOEXTCY327_STCSET_SEQ                  \
            RBA_IOEXTCY327_UNLOCK            |    0x0u      ,\
            RBA_IOEXTCY327_WR_STC0           |    0x0u      ,\
            RBA_IOEXTCY327_WR_STC1           |    0x0u      ,\
            RBA_IOEXTCY327_WR_STC2           |    0x0u      ,\
            RBA_IOEXTCY327_RD_IDENT          |    0x0u      ,\
            RBA_IOEXTCY327_RD_IDENT          |    0x0u      ,\
            RBA_IOEXTCY327_RD_IDENT          |    0x0u      ,\
            RBA_IOEXTCY327_RD_IDENT          |    0x0u      ,\
            RBA_IOEXTCY327_RD_IDENT          |    0x0u      ,\
            RBA_IOEXTCY327_RD_IDENT          |    0x0u      ,\
            RBA_IOEXTCY327_RD_IDENT          |    0x0u      ,\
            RBA_IOEXTCY327_RD_IDENT          |    0x0u      ,\
            RBA_IOEXTCY327_RD_IDENT          |    0x0u      ,\
            RBA_IOEXTCY327_RD_IDENT          |    0x0u      ,\
            RBA_IOEXTCY327_LOCK              |    0x0u
#define RBA_IOEXTCY327_SS_IDX_UNLOCK              0
#define RBA_IOEXTCY327_SS_IDX_WR_STC0             1
#define RBA_IOEXTCY327_SS_IDX_WR_STC1             2
#define RBA_IOEXTCY327_SS_IDX_WR_STC2             3
#define RBA_IOEXTCY327_SS_IDX_RD_IDENT            4
#define RBA_IOEXTCY327_SS_IDX_LOCK                14
                                                                     
/*-----------------------------------------------------------------* 
 * RBA_IOEXTCY327_SWRst (original)          
 *-----------------------------------------------------------------*/
#define RBA_IOEXTCY327_SWRST_LEN                  3
#define RBA_IOEXTCY327_SWRST_SEQ                   \
            RBA_IOEXTCY327_UNLOCK            |    0x0u      ,\
            RBA_IOEXTCY327_SW_RST            |    0xA5u     ,\
            RBA_IOEXTCY327_LOCK              |    0x0u
#define RBA_IOEXTCY327_SR_IDX_UNLOCK              0
#define RBA_IOEXTCY327_SR_IDX_SW_RST              1
#define RBA_IOEXTCY327_SR_IDX_LOCK                2
                                                                     
/*-----------------------------------------------------------------* 
 * RBA_IOEXTCY327_StcConSet (original)          
 *-----------------------------------------------------------------*/
#define RBA_IOEXTCY327_STCCONSET_LEN              3
#define RBA_IOEXTCY327_STCCONSET_SEQ               \
            RBA_IOEXTCY327_UNLOCK            |    0x0u      ,\
            RBA_IOEXTCY327_WR_STC_CON        |    0x0u      ,\
            RBA_IOEXTCY327_LOCK              |    0x0u
#define RBA_IOEXTCY327_SCS_IDX_UNLOCK             0
#define RBA_IOEXTCY327_SCS_IDX_WR_STC_CON         1
#define RBA_IOEXTCY327_SCS_IDX_LOCK               2
                                                                     
/*-----------------------------------------------------------------* 
 * RBA_IOEXTCY327_TI0Set (original)          
 *-----------------------------------------------------------------*/
#define RBA_IOEXTCY327_TI0SET_LEN                 11
#define RBA_IOEXTCY327_TI0SET_SEQ                  \
            RBA_IOEXTCY327_UNLOCK            |    0x0u      ,\
            RBA_IOEXTCY327_WR_MR0            |    0x1u      ,\
            RBA_IOEXTCY327_WR_STATUS_OFF     |    0x0u      ,\
            RBA_IOEXTCY327_RD_STATUS         |    0x0u      ,\
            RBA_IOEXTCY327_RD_MR_OLSCG       |    0x0u      ,\
            RBA_IOEXTCY327_WR_STATUS_ON      |    0x0u      ,\
            RBA_IOEXTCY327_RD_WAK            |    0x0u      ,\
            RBA_IOEXTCY327_RD_MR_SCB         |    0x0u      ,\
            RBA_IOEXTCY327_WR_STATUS_ORI     |    0x0u      ,\
            RBA_IOEXTCY327_WR_MR1            |    0x0u      ,\
            RBA_IOEXTCY327_LOCK              |    0x0u
#define RBA_IOEXTCY327_T0_IDX_UNLOCK              0
#define RBA_IOEXTCY327_T0_IDX_WR_MR0              1
#define RBA_IOEXTCY327_T0_IDX_WR_STATUS_OFF       2
#define RBA_IOEXTCY327_T0_IDX_RD_STATUS           3
#define RBA_IOEXTCY327_T0_IDX_RD_MR_OLSCG         4
#define RBA_IOEXTCY327_T0_IDX_WR_STATUS_ON        5
#define RBA_IOEXTCY327_T0_IDX_RD_WAK              6
#define RBA_IOEXTCY327_T0_IDX_RD_MR_SCB           7
#define RBA_IOEXTCY327_T0_IDX_WR_STATUS_ORI       8
#define RBA_IOEXTCY327_T0_IDX_WR_MR1              9
#define RBA_IOEXTCY327_T0_IDX_LOCK                10
                                                                     
/*-----------------------------------------------------------------* 
 * RBA_IOEXTCY327_TIMSet (original)          
 *-----------------------------------------------------------------*/
#define RBA_IOEXTCY327_TIMSET_LEN                 4
#define RBA_IOEXTCY327_TIMSET_SEQ                  \
            RBA_IOEXTCY327_WR_RESP_TIME      |    0x0u      ,\
            RBA_IOEXTCY327_RD_REQUHI         |    0x0u      ,\
            RBA_IOEXTCY327_RD_REQULO         |    0x0u      ,\
            RBA_IOEXTCY327_RD_RESP_TIME      |    0x0u
#define RBA_IOEXTCY327_WT_IDX_WR_RESP_TIME        0
#define RBA_IOEXTCY327_WT_IDX_RD_REQUHI           1
#define RBA_IOEXTCY327_WT_IDX_RD_REQULO           2
#define RBA_IOEXTCY327_WT_IDX_RD_RESP_TIME        3
                                                                     
/*-----------------------------------------------------------------* 
 * RBA_IOEXTCY327_WDAGet (original)          
 *-----------------------------------------------------------------*/
#define RBA_IOEXTCY327_WDAGET_LEN                 1
#define RBA_IOEXTCY327_WDAGET_SEQ                  \
            RBA_IOEXTCY327_RD_STATUS         |    0x0u
#define RBA_IOEXTCY327_WA_IDX_RD_STATUS           0
                                                                     
/*-----------------------------------------------------------------* 
 * RBA_IOEXTCY327_PWRSet (original)          
 *-----------------------------------------------------------------*/
#define RBA_IOEXTCY327_PWRSET_0_LEN               7
#define RBA_IOEXTCY327_PWRSET_0_SEQ                \
            RBA_IOEXTCY327_UNLOCK            |    0x0u      ,\
            RBA_IOEXTCY327_WR_STATUS         |    0x40u     ,\
            RBA_IOEXTCY327_WR_VREG           |    0x39u     ,\
            RBA_IOEXTCY327_WR_CONF           |    0x5u      ,\
            RBA_IOEXTCY327_WR_WAK_CAN        |    0x92u     ,\
            RBA_IOEXTCY327_WR_AB1_LOCK       |    0x0u      ,\
            RBA_IOEXTCY327_LOCK              |    0x0u
#define RBA_IOEXTCY327_WP_IDX_UNLOCK              0
#define RBA_IOEXTCY327_WP_IDX_WR_STATUS           1
#define RBA_IOEXTCY327_WP_IDX_WR_VREG             2
#define RBA_IOEXTCY327_WP_IDX_WR_CONF             3
#define RBA_IOEXTCY327_WP_IDX_WR_WAK_CAN          4
#define RBA_IOEXTCY327_WP_IDX_WR_AB1_LOCK         5
#define RBA_IOEXTCY327_WP_IDX_LOCK                6
                                                                     
/*-----------------------------------------------------------------* 
 * RBA_IOEXTCY327_PWRSetInitReg (original)          
 *-----------------------------------------------------------------*/
#define RBA_IOEXTCY327_PWRSETINITREG_0_LEN        3
#define RBA_IOEXTCY327_PWRSETINITREG_0_SEQ         \
            RBA_IOEXTCY327_UNLOCK            |    0x0u      ,\
            RBA_IOEXTCY327_WR_INIT           |    0x18u     ,\
            RBA_IOEXTCY327_LOCK              |    0x0u
#define RBA_IOEXTCY327_PSIR_IDX_UNLOCK            0
#define RBA_IOEXTCY327_PSIR_IDX_WR_INIT           1
#define RBA_IOEXTCY327_PSIR_IDX_LOCK              2
                                                                     
/*-----------------------------------------------------------------* 
 * RBA_IOEXTCY327_STCRegSet (original)          
 *-----------------------------------------------------------------*/
#define RBA_IOEXTCY327_STCREGSET_0_LEN            4
#define RBA_IOEXTCY327_STCREGSET_0_SEQ             \
            RBA_IOEXTCY327_UNLOCK            |    0x0u      ,\
            RBA_IOEXTCY327_WR_WAKPIN_INI     |    0x87u     ,\
            RBA_IOEXTCY327_WR_STC_CON        |    0x0u      ,\
            RBA_IOEXTCY327_LOCK              |    0x0u
#define RBA_IOEXTCY327_SRS_IDX_UNLOCK             0
#define RBA_IOEXTCY327_SRS_IDX_WR_WAKPIN_INI      1
#define RBA_IOEXTCY327_SRS_IDX_WR_STC_CON         2
#define RBA_IOEXTCY327_SRS_IDX_LOCK               3
                                                                     
/*-----------------------------------------------------------------* 
 * RBA_IOEXTCY327_TI1Set (original)          
 *-----------------------------------------------------------------*/
#define RBA_IOEXTCY327_TI1SET_0_LEN               10
#define RBA_IOEXTCY327_TI1SET_0_SEQ                \
            RBA_IOEXTCY327_UNLOCK            |    0x0u      ,\
            RBA_IOEXTCY327_WR_MR             |    0x0u      ,\
            RBA_IOEXTCY327_WR_STATUS_OFF     |    0x0u      ,\
            RBA_IOEXTCY327_RD_WAK            |    0x0u      ,\
            RBA_IOEXTCY327_RD_STATUS         |    0x0u      ,\
            RBA_IOEXTCY327_RD_STATUS         |    0x0u      ,\
            RBA_IOEXTCY327_RD_MR_OLSCG       |    0x0u      ,\
            RBA_IOEXTCY327_WR_STATUS_ORI     |    0x0u      ,\
            RBA_IOEXTCY327_WR_MR_ORI         |    0x0u      ,\
            RBA_IOEXTCY327_LOCK              |    0x0u
#define RBA_IOEXTCY327_T1_IDX_UNLOCK              0
#define RBA_IOEXTCY327_T1_IDX_WR_MR               1
#define RBA_IOEXTCY327_T1_IDX_WR_STATUS_OFF       2
#define RBA_IOEXTCY327_T1_IDX_RD_WAK              3
#define RBA_IOEXTCY327_T1_IDX_RD_STATUS           4
#define RBA_IOEXTCY327_T1_IDX_RD_MR_OLSCG         6
#define RBA_IOEXTCY327_T1_IDX_WR_STATUS_ORI       7
#define RBA_IOEXTCY327_T1_IDX_WR_MR_ORI           8
#define RBA_IOEXTCY327_T1_IDX_LOCK                9
                                                                     
/*-----------------------------------------------------------------* 
 * RBA_IOEXTCY327_TI2Set (original)          
 *-----------------------------------------------------------------*/
#define RBA_IOEXTCY327_TI2SET_0_LEN               10
#define RBA_IOEXTCY327_TI2SET_0_SEQ                \
            RBA_IOEXTCY327_UNLOCK            |    0x0u      ,\
            RBA_IOEXTCY327_WR_MR             |    0x0u      ,\
            RBA_IOEXTCY327_WR_STATUS_OFF     |    0x0u      ,\
            RBA_IOEXTCY327_RD_WAK            |    0x0u      ,\
            RBA_IOEXTCY327_RD_STATUS         |    0x0u      ,\
            RBA_IOEXTCY327_RD_STATUS         |    0x0u      ,\
            RBA_IOEXTCY327_RD_MR_OLSCG       |    0x0u      ,\
            RBA_IOEXTCY327_WR_STATUS_ORI     |    0x0u      ,\
            RBA_IOEXTCY327_WR_MR_ORI         |    0x0u      ,\
            RBA_IOEXTCY327_LOCK              |    0x0u
#define RBA_IOEXTCY327_T2_IDX_UNLOCK              0
#define RBA_IOEXTCY327_T2_IDX_WR_MR               1
#define RBA_IOEXTCY327_T2_IDX_WR_STATUS_OFF       2
#define RBA_IOEXTCY327_T2_IDX_RD_WAK              3
#define RBA_IOEXTCY327_T2_IDX_RD_STATUS           4
#define RBA_IOEXTCY327_T2_IDX_RD_MR_OLSCG         6
#define RBA_IOEXTCY327_T2_IDX_WR_STATUS_ORI       7
#define RBA_IOEXTCY327_T2_IDX_WR_MR_ORI           8
#define RBA_IOEXTCY327_T2_IDX_LOCK                9


#define  RBA_IOEXTCY327_START_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H
extern uint32 ASWSettiStamp_u32; 
extern void rba_IoExtCy327_0_ASWSet_Seq_Callback_wrapper(void); 
extern uint32 QERGettiStamp_u32; 
extern void rba_IoExtCy327_0_QERGet_Seq_Callback_wrapper(void); 
extern uint32 TIMSettiStamp_u32; 
extern void rba_IoExtCy327_0_TIMSet_Seq_Callback_wrapper(void); 

#define  RBA_IOEXTCY327_STOP_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H






#endif /**#if (RBA_IOEXTCY327_CFG_MODULE_ACTIVE == STD_ON)**/
/* RBA_IOEXTCY327_CFG_H */
#endif














