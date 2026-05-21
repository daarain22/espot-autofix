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
* $Name______:Com_IpduGroupStop$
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
 Function name    : Com_TxIPduStop
 Syntax           : void Com_TxIPduStop(Com_IpduIdType   IpduId)
 Description      : Service to stop the ipdu
 Parameter        : IpduId -> Id of the ipdu
 Return value     : None
***************************************************************************************************/
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
FUNC(void, COM_CODE) Com_TxIPduStop(VAR(Com_IpduIdType, AUTOMATIC) IpduId)
{
#ifdef COM_ERRORNOTIFICATION
    Com_TxIpduConstPtrType TxIPduConstPtr;
#endif
    Com_TxIpduRamPtrType TxIpduRamPtr;

#ifdef COM_ERRORNOTIFICATION
    TxIPduConstPtr = &Com_TxIpdu[IpduId];
#endif
    TxIpduRamPtr = &Com_TxIpduRam_s[IpduId];

#ifdef COM_ERRORNOTIFICATION
                /* All outstanding not confirmed transmitted signals/ signal groups shall
                immediately receive an error notification if configured */
                /*Check the variable TickTxTimeout_Flag, if it is STARTED,
                then call the error Notification and Set this variable to STOPPED*/
    /*if(TxIpduRamPtr->Com_TxFlags.TickTxTimeout_Flag == COM_START) */
    if(((Com_GetRamValue(TXIPDU,_TICKTXTO,TxIpduRamPtr->Com_TxFlags) == COM_START) ||(TxIpduRamPtr->Com_n != 0))
            /* (TxIpduRamPtr->Com_TxFlags.TxConfirFlag == COM_RESET) */
            && (Com_GetRamValue(TXIPDU,_CONFIR,TxIpduRamPtr->Com_TxFlags) == COM_RESET))
        /*Here TxIpduRamPtr->Com_n != 0 is checked for Direct-N/Mixed TM, whereas COM_START is for Periodic*/
    {

        if (TxIPduConstPtr->NotificationError_Cbk != NULL_PTR)
        {
            TxIPduConstPtr->NotificationError_Cbk();

        }
    }
#endif /* #ifdef COM_ERRORNOTIFICATION */
    /* TxIpduRamPtr->Com_TxFlags.TickTxTimeout_Flag = COM_STOP */
    Com_SetRamValue(TXIPDU,_TICKTXTO,TxIpduRamPtr->Com_TxFlags,(uint8)COM_STOP); /*Disabling Tx deadline monitoring*/

                /* Update Com_TxModeState[] to NONE */
    /* TxIpduRamPtr->Com_TransMode.TxModeState = COM_NONE */
    Com_SetRamValue(TXIPDU,_TXMODESTATE,TxIpduRamPtr->Com_TransMode,(uint8)COM_NONE);
    /*Com_LatestTransMode[i] = NONE;*/

    /*Reset all other Tx Global variables including Min Delays*/
    /* TxIpduRamPtr->Com_TxFlags.TxConfirFlag = COM_RESET */
    Com_SetRamValue(TXIPDU,_CONFIR,TxIpduRamPtr->Com_TxFlags,(uint8)COM_RESET);
#ifdef COM_TxIPduTimeOut
    TxIpduRamPtr->Com_TickTxTimeout = 0;
#endif /* #ifdef COM_TxIPduTimeOut */
    TxIpduRamPtr->Com_n = 0;
    /* TxIpduRamPtr->Com_TxFlags.MDT_Flag = COM_RESET */
    Com_SetRamValue(TXIPDU,_MDT,TxIpduRamPtr->Com_TxFlags,(uint8)COM_RESET);
    TxIpduRamPtr->Com_MinDelayTick = 0;

     /* Reset the large data Tx Pdu flag, if the Ipdu group is stopped */
      Com_SetRamValue(TXIPDU,_LARGEDATAINPROG,TxIpduRamPtr->Com_TxFlags,(uint8)COM_RESET);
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
* AR40.17.2.0; 0     15.06.2015 BSH4KOR
*   CSCRM00514070;CSCRM00892826;CSCRM00882158;CSCRM00878614;CSCRM00874884;CSCRM0
*   0880573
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
* AR40.6.0.0; 1     28.12.2012 BIJ4KOR
*   CSCRM00412503 [ComStd]  ComIpduSize shall be moved to PduCollection as 
*   specified in AR4.0
* 
* AR40.6.0.0; 0     27.12.2012 SMO2COB
*   Changes merged from AR40.6_2012-12
*   **For proper CSCRM info on files refer to the corresponding baselines 
*   checked in
*   CSCRM00463226
*   CSCRM00412503
*   CSCRM00471485
*   CSCRM00477499
*   CSCRM00484664
*   CSCRM00452338
*   CSCRM00463238
*   CSCRM00475678
*   CSCRM00471558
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
* $
*********************************************************************************************************
</BASDKey>*/
        
        
        

