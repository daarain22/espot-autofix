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
* $Name______:Com_SwitchIpduTxMode$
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
 Function name    : Com_SwitchIpduTxMode
 Syntax           : void Com_SwitchIpduTxMode(PduIdType PduId, boolean Mode)
 Description      : The service Com_SwitchIpduTxMode sets the transmission mode of the I-PDU referenced by PduId to Mode.
 Parameter        : PduId,Mode
 Return value     : None
 ***************************************************************************************************/
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
FUNC(void,COM_CODE) Com_SwitchIpduTxMode(VAR(PduIdType, AUTOMATIC) PduId, VAR(boolean, AUTOMATIC) Mode)
{
    Com_TxIpduConstPtrType TxIPduConstPtr;
    Com_TxIpduRamPtrType TxIpduRamPtr;
    VAR(uint8, AUTOMATIC) LatestTransMode_u8;

    /* Start: Det */

    COM_REPORT_ERROR((Com_Uninit_Flag == COM_UNINIT), COMServiceId_SwitchIpduTxMode, COM_E_UNINIT)

    COM_REPORT_ERROR((PduId >= COM_NUM_TX_IPDU), COMServiceId_SwitchIpduTxMode, COM_E_PARAM)

    COM_REPORT_ERROR(((Mode!=COM_TRUE) &&(Mode!=COM_FALSE)), COMServiceId_SwitchIpduTxMode, COM_E_PARAM)

    /* End: Det */


    TxIpduRamPtr = &Com_TxIpduRam_s[PduId];
    TxIPduConstPtr = &Com_TxIpdu[PduId];

    /* If a change of the TMS causes a change of the transmission mode for one I-PDU, the timer for the cycle
    time of the periodic and the Mixed Tx Mode shall be restarted */

    /* if(TxIpduRamPtr->Com_TransMode.TxModeState != COM_NONE) */
    if((Com_GetRamValue(TXIPDU,_TXMODESTATE,TxIpduRamPtr->Com_TransMode) != Mode))
        /*Check if requested mode is already active */
    {
        /* Update the Mode state with the Mode */
        /* TxIpduRamPtr->Com_TransMode.TxModeState = Mode */
        Com_SetRamValue(TXIPDU,_TXMODESTATE,TxIpduRamPtr->Com_TransMode,(uint8)Mode);

        /* Update the Com_LatestTransMode and the Timers */
        /*Com_SetCurrentTxModePtr(TxIpduRamPtr,TxIPduConstPtr,TxIPduConstPtr->txIPduFields.TMSCalclation,Mode)*/
        Com_SetCurrentTxModePtr(TxIpduRamPtr,TxIPduConstPtr,Com_GetValue(TXIPDU,_TMS,TxIPduConstPtr->txIPduFields),Mode);
        /* TxIpduRamPtr->Com_TransMode.LatestTransMode = TxIpduRamPtr->CurrentTxModePtr->Mode */
        Com_SetRamValue(TXIPDU,_LATESTMODE,TxIpduRamPtr->Com_TransMode,TxIpduRamPtr->CurrentTxModePtr->Mode);
        LatestTransMode_u8 = TxIpduRamPtr->CurrentTxModePtr->Mode;

/* FC_VariationPoint_START */
#ifdef COM_MIXEDPHASESHIFT
        /* Initialise MixedPhaseShift state, when IPdu tx mode is calculated in Com_IPduGroupStart() */
        /* TxIpduRamPtr->Com_TransMode.MixedPhaseShift = TxIpduRamPtr->CurrentTxModePtr->MixedPhaseShift */
        Com_SetRamValue(TXIPDU,_MIXEDPHASESHIFT,TxIpduRamPtr->Com_TransMode,(uint8)TxIpduRamPtr->CurrentTxModePtr->MixedPhaseShift);
#endif /* #ifdef COM_MIXEDPHASESHIFT */
/* FC_VariationPoint_END */
        if (LatestTransMode_u8 != COM_TXMODE_NONE)
        {

            /* All unused flags are reset here */
            Com_SendIpduInfo sendIpduFlag_u16 = {0,0,0,0,0,0};
            sendIpduFlag_u16.isEventTrig     =  COM_TRUE;
            /* Call Com_SendIpdu,for the Ipdu, indicating mode change */
            sendIpduFlag_u16.isModeChangd     =  COM_TRUE;
            /* For a MIXED Ipdu, as the signal transfer property information is not known.
             * It is assumed, for transmission from this APi,the signal transfer property is Pending */
            /* Time out monitoring cannot be performed for event part */

            Com_SendIpdu((PduIdType)PduId, sendIpduFlag_u16);
        }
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
* AR40.17.0.0; 0     03.04.2015 BSH4KOR
*   CSCRM00823946;CSCRM00827954;CSCRM00774569;CSCRM00797886;CSCRM00813329;CSCRM0
*   0835835
* 
* AR40.15.0.0; 0     15.10.2014 BSH4KOR
*   CSCRM00688823	[Com]  Support Signal Gateway according to 4.0.3
*   CSCRM00706970	[ComStd]ComSrv: New postfixes for workflowfiles  
*   [COMPname]_Generate.oaw/.mwe
*   CSCRM00721506	[CUBAS] ComSrv:EcucParamDef improvements regarding 
*   PostBuildSelectable support, only AR4.0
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
* AR40.8.0.0; 0     02.07.2013 KHS4KOR
*   CSCRM00538244	[ComStd]Add importer scripts to CUBAS moduls
*   CSCRM00514166	[Com40] Optimize critical sections - refactor Tx part handling
*   CSCRM00543882	[ComStd AR40] Access method for calibration values must be 
*   accordingly AR40 Specification
*   CSCRM00540378	[ComStd] use SwAddrMethoden from CUCEL  CALIB and 
*   INTERNAL_VAR_INIT
*   CSCRM00541778	[CUBAS] CLF-Update for every CUBAS COMP, AR4.0
*   CSCRM00526913	[ComStd-AR40] Remove EcucDefinitionCollection from 
*   *_EcucParamDef.arxml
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
* AR40.6.0.0; 2     28.12.2012 BIJ4KOR
*   CSCRM00412503 [ComStd]  ComIpduSize shall be moved to PduCollection as 
*   specified in AR4.0
* 
* AR40.6.0.0; 1     27.12.2012 SMO2COB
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
* $
*********************************************************************************************************
</BASDKey>*/
