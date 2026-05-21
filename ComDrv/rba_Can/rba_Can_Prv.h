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
* $Namespace_:\Comp\rba_Can$
* $Class_____:H$
* $Name______:rba_Can_Prv$
* $Variant___:AR40_TC27XX.18.0.2$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#ifndef RBA_CAN_PRV_H
#define RBA_CAN_PRV_H

#include "rba_Can_Cfg_Time.h"
#include "CanIf.h"
#include "canif_cbk.h"

/*
 **************************************************************************************************
 * Defines
 **************************************************************************************************
 */

/*Macros for shifting operation / mod operation / increment operation*/
#define RBA_CAN_INCREMENT_ONE                   1u
#define RBA_CAN_MOD_BY_FOUR                     3u
/* Number of times to read the hardware object */
#define RBA_CAN_RX_RETRY                       3

/*Macros for Masking the Dlc, Panctr, Std/Ext id, Mspnd bits, FD/Classic CAN*/
#define RBA_CAN_DLC_PANCTR_MASK                 24u
#define RBA_CAN_PANAR1_PANCTR_MASK              16u
#define RBA_CAN_STD_ID_MASK                     0x7FFu
#define RBA_CAN_DLC_LEN_MASK                    255u
#define RBA_CAN_ID_MASK                         18u
#define RBA_CAN_MASK_VALUE                      0xFFFFFFFFUL
#define RBA_CAN_EXD_ID_MASK                     0x1FFFFFFFUL
#define RBA_CAN_MOAR_PRIO_MASK                  30UL
#define RBA_CAN_MAX_BIT_INDEX_MSPND             31UL
#define RBA_CAN_FD_CLSC_EXT_OFFSET              24u
#define RBA_CAN_FD_CLSC_STD_OFFSET              8u



/*Macro for enabling debug counter variables*/
#define RBA_CAN_DEBUG_COUNTER_VARIABLES         STD_OFF

/*Macros for rba_Can DET calls*/

#define RBA_CAN_APIID_WRITE                     (6U)
#define RBA_CAN_APIID_CHANGEBAUDRATE            (13U)

/*Counter variables for debugging purpose*/
#if(RBA_CAN_DEBUG_COUNTER_VARIABLES)
typedef struct
{
   uint32 rba_Can_Write_OK_Ctr_u32;   /*Counter variable for Can_Write returning Can_OK*/
   uint32 rba_Can_Write_Busy_Ctr_u32; /*Counter variable for Can_Write returning Can_Busy*/
   uint32 rba_Can_Polling_Tx_Ctr_u32; /*Counter variable for Tx polling*/
   uint32 rba_Can_Polling_Rx_Ctr_u32; /*Counter variable for Rx Polling*/
   uint32 rba_Can_Tx_Isr_Ctr_u32;     /*Counter variable for Tx ISR*/
   uint32 rba_Can_Rx_Isr_Ctr_u32;     /*Counter variable for Rx_ISR*/
}rba_Can_Debug_Counters_tst;
#endif

/*
 ***************************************************************************************************
 * Macro definition
 ***************************************************************************************************
 */
/* Check for Whether given condition is satisfied,If "Yes" then call DetReportError */
#if (CAN_DEV_ERROR_DETECT == STD_ON)
#define RBA_CAN_DET_REPORT_ERROR(x,i,s,e) if(x)                                                            	   \
                                      {                                                                            \
                                           (void) Det_ReportError(CAN_MODULE_ID, (uint8)i, (uint8)s, (uint8)e);    \
                                           return;                                                                 \
                                      }

#define RBA_CAN_DET_REPORT_ERROR_NOTOK(x,i,s,e) if(x)                                                              \
                                      {                                                                            \
                                            (void) Det_ReportError(CAN_MODULE_ID, (uint8)i, (uint8)s, (uint8)e);   \
                                            return CAN_NOT_OK;                                                     \
                                      }
#define RBA_CAN_DET_REPORT_ERROR_ENOTOK(x,i,s,e) if(x)                                                             \
                                      {                                                                            \
                                            (void) Det_ReportError(CAN_MODULE_ID, (uint8)i, (uint8)s, (uint8)e);   \
                                            return E_NOT_OK;                                                       \
                                      }
#else
#define RBA_CAN_DET_REPORT_ERROR(x,i,s,e)
#define RBA_CAN_DET_REPORT_ERROR_NOTOK(x,i,s,e)
#define RBA_CAN_DET_REPORT_ERROR_ENOTOK(x,i,s,e)
#endif

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
#define RBA_CAN_START_SEC_SMALL_RAM0_CLEARED_UNSPECIFIED
#include "rba_Can_MemMap.h"

/* Store the CanIf Tx Pdu Ids to be passed via CanIf_TxConfirmation() */
extern VAR(PduIdType,CAN_VAR) rba_Can_TxpduID_uo[CAN_MAX_TX_HANDLES];

#define RBA_CAN_STOP_SEC_SMALL_RAM0_CLEARED_UNSPECIFIED
#include "rba_Can_MemMap.h"

#define RBA_CAN_START_SEC_SMALL_RAM0_CLEARED_8
#include "rba_Can_MemMap.h"

/* CAN Message Status */
extern VAR(uint8,CAN_VAR) Can_MsgStatus_MP[CAN_MAX_HANDLES];

/* Buffer alloted to Message by CAN Driver */
extern VAR(uint8,CAN_VAR) rba_Can_MsgBuffer_au8[];

#define RBA_CAN_STOP_SEC_SMALL_RAM0_CLEARED_8
#include "rba_Can_MemMap.h"

#define RBA_CAN_START_SEC_SMALL_RAM0_CLEARED_32
#include "rba_Can_MemMap.h"

#ifdef RBA_CAN_MCAN
/* Set the Init Status for the configured messages for MCAN */
extern VAR(uint32,CAN_VAR) rba_Can_MsgInBuffer_au32[];
#endif

#ifdef RBA_CAN_MCANR
/* Set the Init Status for the configured messages MCANR+*/
extern VAR(uint32,CAN_VAR) rba_MCanr_MsgInBuffer_au32[];
#endif

#define RBA_CAN_STOP_SEC_SMALL_RAM0_CLEARED_32
#include "rba_Can_MemMap.h"

#if(RBA_CAN_DEBUG_COUNTER_VARIABLES)
#define RBA_CAN_START_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
#include "rba_Can_MemMap.h"

/*Counter variables for debugging purpose*/
extern VAR(rba_Can_Debug_Counters_tst,CANDRV_VAR) rba_Can_Debug_Variables_st;

#define RBA_CAN_STOP_SEC_DEFAULT_RAM0_CLEARED_UNSPECIFIED
#include "rba_Can_MemMap.h"
#endif

#define RBA_CAN_START_SEC_SPRAM_CODE
#include "rba_Can_MemMap.h"

/**
 ***************************************************************************************************
 * rba_Can_Rx_Isr - Interrupt Service routine for Receive for all CAN Nodes in METIS.
 *
 * This function is ISR for Reception of a message and is invoked by CPU on sucessfull
 * reception if interrupt is enabled and it services all the pending interrupts for all the nodes.
 * and invokes the callback function configured.
 *
 * \seealso         CAN-API description
 * \usedresources
 ***************************************************************************************************
 */
extern FUNC(void,CAN_CODE) rba_Can_Rx_Isr(P2VAR(rba_Can_Reg_tst,AUTOMATIC,CAN_VAR) BaseAddressPtr_pst, P2CONST(uint32,AUTOMATIC,CAN_VAR) rba_MCanr_TxPduId_Ptr_pu32,
        VAR(uint8, AUTOMATIC) rba_Can_Rx_MSPND_u8, VAR(uint32, AUTOMATIC) rba_Can_Rx_MSPND_Offset_u32, VAR(uint16, AUTOMATIC) rba_Can_Tx_Handles_Count_u16);

/**
 ***************************************************************************************************
 * rba_Can_Tx_Isr - Interrupt Service routine for Transmission for all CAN node in  METIS.
 *
 * This function is ISR for transmission of a message and is invoked by CPU on sucessfull
 * transmit if interrupt is enabled and it services all the pending interrupts for all the nodes
 * and invokes the callback function configured.
 *
 * \seealso         CAN-API description
 * \usedresources
 ***************************************************************************************************
 */
extern FUNC(void,CAN_CODE) rba_Can_Tx_Isr (P2VAR(rba_Can_Reg_tst,AUTOMATIC,CAN_VAR) BaseAddressPtr_pst, P2CONST(uint32,AUTOMATIC,CAN_VAR) rba_Can_TxPduId_Ptr_pu32,
        VAR(uint8, AUTOMATIC) rba_Can_Tx_MSPND_u8, VAR(uint32, AUTOMATIC) rba_Can_Tx_MSPND_Offset_u32);

#define RBA_CAN_STOP_SEC_SPRAM_CODE
#include "rba_Can_MemMap.h"
/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */

/**************************************************************************************************/
/*                            Type Definitions                                                    */
/**************************************************************************************************/

/**************************************************************************************************/

/**************************************************************************************************/
#endif /*RBA_CAN_PRV_H*/

/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40_TC27XX.18.0.2; 0     11.09.2015 ROP6KOR
*   Solve the new set of MISRA warnings generated from cchecker tool version 
*   1.4.1
* 
* AR40_TC27XX.18.0.1; 1     31.08.2015 ROP6KOR
*   CSCRM00955889 : Solve the new set of MISRA warnings generated from cchecker 
*   tool version 1.4.1
* 
* AR40_TC27XX.18.0.1; 0     18.08.2015 ROP6KOR
*   CSCRM00955900 : Solve the new set of MISRA warnings generated from cchecker 
*   tool version 1.4.1
* 
* AR40_TC27XX.18.0.0; 0     26.06.2015 ROP6KOR
*   CSCRM00882601 : Run-Time Optimization accessing CAN HW registers Word-wise 
*   (uint32) instead of byte-wise (uint8).
* 
* AR40_TC27XX.15.0.0; 0     03.11.2014 SMD5KOR
*   CSCRM00710503: Software Support for IFX Dev3 D step
*   CSCRM00615756: CAN-FD support 64 Bytes IFX
*   CSCRM00547509: Software support of CAN Driver for for IFX2 Device(A and B 
*   step)
* 
* AR40_TC27XX.14.1.0; 0     26.08.2014 SMD5KOR
*   CSCRM00696806: Resource optimaztion points
* 
* AR40_TC27XX.14.0.0; 0     23.06.2014 SMD5KOR
*   CSCRM00588835: Support 2 MSBs in Can_IdType for FD and Extended
* 
* AR40_TC27XX.5.0.0; 0     28.01.2014 SMD5KOR
*   CSCRM00570231:	PreRelease for IFX Dev. 4
*   CSCRM00610477:	Resolve Code Review issues in COMP : rba_Can / 
*   AR40_TC27XX.4.2.0; 1
*   CSCRM00610555:	Modify ISR-Processing
*   CSCRM00613179:	Support Component Health-Status
* 
* AR40_TC27XX.4.2.0; 1     30.09.2013 SMD5KOR
*   Updated the file with review point.
* 
* AR40_TC27XX.4.2.0; 0     27.09.2013 SMD5KOR
*   CSCRM00528874: Implementation of review findings
*   CSCRM00523765: Implementation of module specific memmap and integration to 
*   bsw_memmap header file
*   CSCRM00545254: Multicore support for IFX Can driver
*   CSCRM00570764: Removal of compiler warnings
*   CSCRM00577479: DEM timeout indication correction in rba_Can component for 
*   IFX
*   CSCRM00577475: Can calibration feature made compatible for RTE update
* 
* $
**********************************************************************************************************************
</BASDKey>*/
