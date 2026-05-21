/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2014. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\Com$
* $Class_____:C$
* $Name______:Com_DeInit$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

/**************************************************************************************************/
/* Preprocessor includes                                                                          */
/**************************************************************************************************/
#include "Com.h"
#include "Com_Priv.h"
/**************************************************************************************************/
/* Global functions (declared in header files )                                                   */
/**************************************************************************************************/


/***************************************************************************************************
 Function name    : Com_DeInit
 Syntax           : void Com_DeInit(void)
 Description      : Service for COM DeInitialization
 Parameter        : void
 Return value     : None
 ***************************************************************************************************/
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
FUNC(void, COM_CODE) Com_DeInit(void)
{

    VAR(uint16_least, AUTOMATIC) Idx_ui;
    Com_TxIpduRamPtrType TxIpduRamPtr;
    Com_RxIpduRamPtrType RxIPduRamPtr;
    /*Interrupt is locked due to the updation of Com_Uninit_Flag, Ipdu Group Status & IPdu Group DM Status
      In most of the API's, if Ipdu group is stopped, no further processing of data is performed.*/

    /* Check if the module is already Initialised */
    if(Com_Uninit_Flag == COM_INIT)
    {
        /* Reset the UNINIT flag */
        Com_Uninit_Flag = COM_UNINIT;

        for (Idx_ui=0;Idx_ui < COM_NUM_ARR_IPDUGRPVECT ;Idx_ui++ )
        {
            Com_IpduGrpVector[Idx_ui] = (uint8)0;  /* reset the Ipdu Group vector array */
            Com_IpduGrpVector_DM[Idx_ui] = (uint8)0;    /* reset the Dealine Monitoring */
        }

        TxIpduRamPtr = &Com_TxIpduRam_s[0];
        /* Start: Reset all Tx Flags */
        for(Idx_ui=0 ; Idx_ui < COM_NUM_TX_IPDU;Idx_ui++)
        {
            Com_IpduCounter_s[Idx_ui + COM_NUM_RX_IPDU] = 0;
            /*Disabling Tx deadline monitoring*/
            /* TxIpduRamPtr->Com_TxFlags.TickTxTimeout_Flag = COM_STOP */
            Com_SetRamValue(TXIPDU,_TICKTXTO,TxIpduRamPtr->Com_TxFlags,COM_STOP);

            /* Update Com_TxModeState[] to NONE */
            /* TxIpduRamPtr->Com_TransMode.TxModeState = COM_NONE */
            Com_SetRamValue(TXIPDU,_TXMODESTATE,TxIpduRamPtr->Com_TransMode,COM_NONE);

            /*Reset all other Tx Global variables including Min Delays*/
            /* TxIpduRamPtr->Com_TxFlags.TxConfirFlag = COM_RESET */
            Com_SetRamValue(TXIPDU,_CONFIR,TxIpduRamPtr->Com_TxFlags,COM_RESET);

#ifdef COM_TxIPduTimeOut
            TxIpduRamPtr->Com_TickTxTimeout = 0;
#endif /* #ifdef COM_TxIPduTimeOut */
            TxIpduRamPtr->Com_n = 0;
            /* TxIpduRamPtr->Com_TxFlags.MDT_Flag = COM_RESET */
            Com_SetRamValue(TXIPDU,_MDT,TxIpduRamPtr->Com_TxFlags,COM_RESET);
            TxIpduRamPtr->Com_MinDelayTick = 0; /*Minimum Delay Tick for the Tx IPDU's */
            TxIpduRamPtr++;

        }
        /* End: Reset all Tx Flags */

        /* Start: Reset all Rx Flags */
        RxIPduRamPtr = &Com_RxIpduRam_s[0];
        for(Idx_ui=0 ; Idx_ui < COM_NUM_RX_IPDU;Idx_ui++)
        {
            /* RxIPduRamPtr ->RxFlags.RxIndicationFlag = COM_RESET */
            Com_SetRamValue(RXIPDU,_INDICATION,RxIPduRamPtr ->RxFlags,(uint8)COM_RESET);   /* reset of Rx ipdu indication flag */
            RxIPduRamPtr++;
            Com_IpduCounter_s[Idx_ui] = 0;        /* reset of the Rx ipdu status */
            Com_IpduCounter_DM[Idx_ui] = 0;        /* reset of the Rx dealine monitoring */
        }

        /* End: Reset all Rx Flags */
    }



}
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.18.0.0; 0     10.07.2015 BSH4KOR
*   CSCRM00881937;CSCRM00893937;CSCRM00782247;CSCRM00881967;CSCRM00881994;CSCRM0
*   0882012;CSCRM00882024;CSCRM00895818;CSCRM00896438;CSCRM00902183;CSCRM0091021
*   9;CSCRM00938201
* 
* AR40.17.1.0; 0     15.05.2015 BSH4KOR
*   CSCRM00848828;CSCRM00874858;CSCRM00857403
* 
* AR40.14.1.0; 0     07.08.2014 BSH4KOR
*   CSCRM00688160	[Com] Improve readability of flags
* 
* AR40.10.0.0; 0     28.10.2013 KHS4KOR
*   CSCRM00585613	[COM40]Generate correct symbolic names for ComSignal, 
*   ComSignalGroup and ComGroupSignal
*   CSCRM00580079	[ComStd]Provide function-reference of BSW-diagnostics to 
*   support DSM calibration approach (SHIFTVIEW)
*   CSCRM00580078	[ComStd]Provide function-reference of BSW-diagnostics to 
*   support DSM MULTICORE concept (call-context)
*   CSCRM00582024	[Com] oAW TypeSystem BugFix
*   CSCRM00584437	BugFix: [Com4.0] Fix problem with timing of Rx Timeout 
*   notification call
*   CSCRM00582034 [Com AR40] Provide a MemMap header for each COMP (AR4.0.x) 
*   with default configuration for TC27/JDP57
*   CSCRM00569754	CUBAS COM: Structure padding should be taken care for all 
*   comstack Modules for better resource Optimisation
* 
* AR40.7.0.0; 0     25.03.2013 KHS4KOR
*   CSCRM00503699 [ComStd 4.0] Doxygen based API documentation.
*   CSCRM00513873 [ComStd] : provide comstd bug fix for freecubas team in 
*   AR40.7.0.0 package.
*   CSCRM00514078 Fix the defect CSCRM00514007
*   CSCRM00491200 [Com40] Optimize critical sections
*   CSCRM00504738 [ComStd-AR40]Use of service lib functions instead of own 
*   implementations
* 
* AR40.5.0.0; 1     28.12.2012 BIJ4KOR
*   CSCRM00412503 [ComStd]  ComIpduSize shall be moved to PduCollection as 
*   specified in AR4.0
* 
* AR40.5.0.0; 0     24.09.2012 KNA1COB
*   CSCRM00439152 : [COM4.0]Disable/enable  Rx/Tx Pdu processing via XCP
* 
* AR40.4.0.0; 1     25.06.2012 KNA1COB
*   CSCRM00404127	[COM3.1] Replace bitfields by macro functions for bit 
*   manipulations
*   CSCRM00404129	[COM4.0] P10 Update-bits (Sender Side)
*   CSCRM00404130	[COM4.0] P12 InterModule Checks
*   CSCRM00404133	[COM4.0] P4 Sign extension
*   CSCRM00404135	[COM4.0] P6 MDT
*   CSCRM00404136	[COM4.0] P7 Handling of I-PDU Groups
*   CSCRM00404137	[COM4.0] P8 Reception Deadline Monitoring
*   CSCRM00404138	[COM4.0] P9 Validations
*   
*   CSCRM00417080	[ComStd]EcuC-ParamDef change of path
*   CSCRM00404517	[BSW4.0] Comstack-Monitorings must report "Good-Condition" 
*   towards DEM
* 
* AR40.4.0.0; 0     31.05.2012 KNA1COB
*   CSCRM00414307 : [CUBAS] History info in C- and H- header.
*   CSCRM00417080 : [ComStd]EcuC-ParamDef change of path.
*   
*   CSCRM00404136 : [COM4.0] P7 Handling of I-PDU Groups
* 
* AR40.3.0.0; 1     07.03.2012 KNA1COB
*   AR40.3.0.0 release preparation.
*   synchoronizing Git repos and eASEE.
*   Module Header is added for BASD as per Coding Guidelines.
* 
* $
*********************************************************************************************************
</BASDKey>*/
