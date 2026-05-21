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
* $Name______:Com_InvalidateSignalGroup$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

/**************************************************************************************************/
/* Preprocessor includes                                                                          */
/**************************************************************************************************/
#include "Com.h"
#include "Com_Priv.h"
/* MISRA RULE 111 VIOLATION: The behaviour of bit-fields not of type int is undefined because the type should fit into 1 byte*/
/**************************************************************************************************/
/* Global functions (declared in header files )                                                   */
/**************************************************************************************************/
/***************************************************************************************************
 Function name    : Com_InvalidateSignalGroup
 Syntax           : uint8 Com_InvalidateSignalGroup(Com_SignalGroupIdType   SignalGroupId)
 Description      : Service for Invalidating the Signal Group
 Parameter        : SignalGroupId -> Id of the Signal Group
 Return value     : E_OK/COM_SERVICE_NOT_AVAILABLE
***************************************************************************************************/

#ifdef COM_TX_SIGNALGROUP
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
/* FC_VariationPoint_START */
uint8 Com_InvalidateSignalGroup(VAR(Com_SignalGroupIdType, AUTOMATIC) SignalGroupId)
/* FC_VariationPoint_END */
{

    VAR(uint8, AUTOMATIC) Status;  /* return status */
#ifdef COM_TxGrpSigInvalid
    VAR(uint16_least, AUTOMATIC) Index_ui;
    VAR(uint16_least, AUTOMATIC) No_Of_GrpSig_ui; /* Local variable to store the no. of group signals for a signal group */
    Com_TxSigGrpConstPtrType TxSigGrpConstPtr;  /* Local pointer to store the address of the Tx signal group static configuration */
    Com_TxGrpSigConstPtrType    TxGrpSigConstPtr; /* Local pointer to store the address of the Tx group signal static configuration */

    Status = E_OK;

    /* Start: Det */
    COM_REPORT_ERROR1((Com_Uninit_Flag == COM_UNINIT), COMServiceId_InvalidateSignalGroup, COM_E_UNINIT)

    COM_REPORT_ERROR1((SignalGroupId >= COM_NUM_TX_SIGNALGRP), COMServiceId_InvalidateSignalGroup,COM_E_PARAM)
    /* End: Det */

    /* check if the IpduGroup is started
     *If the IPdu group is stopped the call to the function shall still update the values
     * in the COM internal buff-ers but the COM_SERVICE_NOT_AVAILABLE is returned */
   /* For Each Group signal of this Signal Group perform the Invalidate shadow signal */
    TxSigGrpConstPtr = &Com_TxSigGrp[SignalGroupId];
    TxGrpSigConstPtr = &Com_TxGrpSig[TxSigGrpConstPtr->FirstGrpSig_Index];
    No_Of_GrpSig_ui = (uint32)TxSigGrpConstPtr->FirstGrpSig_Index + (uint32)TxSigGrpConstPtr->No_Of_GrpSig;
    for(Index_ui=(uint32)TxSigGrpConstPtr->FirstGrpSig_Index;Index_ui<No_Of_GrpSig_ui;Index_ui++)
    {
        /*Note: Uint8[n] check is done in Com_InvalidateShadowSignal() so no need of Checking here*/
        /* Call to  Com_InvalidateShadowSignal( ) has to be done to invalidate the signal, with the signal Id */

        /* if (TxGrpSigConstPtr->txGrpSigFields.GrpSigInvalid) */
        if (Com_GetValue(TXGRPSIG,_INVACTION,TxGrpSigConstPtr->txGrpSigFields))
        {
            Com_InvalidateShadowSignal((Com_SignalIdType)Index_ui);
        }
        TxGrpSigConstPtr++;
    }
    /*As per COM557: Com_SendSignalGroup() is performed internally */
    Status = Com_SendSignalGroup(SignalGroupId);

    return (Status);
    /* MISRA RULE 82 VIOLATION: More than one return path required because of DET check */
#else
    (void)SignalGroupId;
    Status = COM_SERVICE_NOT_AVAILABLE;
    return(Status);
#endif /* #ifdef COM_TxGrpSigInvalid */

}
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
#endif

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
* AR40.8.0.0; 0     05.07.2013 BIJ4KOR
*   CSCRM00514166 : [Com40] Optimize critical sections - refactor Tx part 
*   handling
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
* $
*********************************************************************************************************
</BASDKey>*/
