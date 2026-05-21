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
* $Name______:Com_Filter$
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
 Function name    : Com_Filter
 Syntax           : boolean Com_Filter(uint32 NewVal,uint8 Algorithm, Com_FilterType FilterIndex)
 Description      : Service used for filtering the signal depending on the conditions
 Parameter        : Algorithm -> Filter type
                  : NewVal  -> New value for filtering
                  : FilterIndex -> Filter Index
 Return value     : COM_TRUE/COM_FALSE
***************************************************************************************************/

#if (defined(COM_TxFilters) || defined(COM_RxFilters))
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
FUNC(boolean, COM_CODE) Com_Filter(VAR(uint32, AUTOMATIC) NewVal, VAR(uint8, AUTOMATIC) Algorithm,
                            VAR(Com_FilterType, AUTOMATIC) FilterIndex,VAR(uint8,AUTOMATIC) callContext_u8 )
{
    VAR(boolean, AUTOMATIC) State;
    State = COM_FALSE;

#ifndef COM_F_ONEEVERYN
    (void)callContext_u8;
#endif
    switch(Algorithm)
    {
        case COM_ALWAYS:
            State = COM_TRUE;
            break;
        case COM_NEVER:
            /* State = COM_FALSE; */
            break;

#ifdef COM_F_MASKEDNEWEQUALSX
        case COM_MASKED_NEW_EQUALS_X:
            if((NewVal & Com_MaskX[FilterIndex].Mask)
                         == Com_MaskX[FilterIndex].X_Val)
            {
                State = COM_TRUE;
            }
            break;

#endif /* #ifdef COM_F_MASKEDNEWEQUALSX */

#ifdef COM_F_MASKEDNEWDIFFERSX
        case COM_MASKED_NEW_DIFFERS_X:
            if((NewVal & Com_MaskX[FilterIndex].Mask)
                 != Com_MaskX[FilterIndex].X_Val)
            {
                State = COM_TRUE;
            }
            break;
#endif /* #ifdef COM_F_MASKEDNEWDIFFERSX */

#ifdef COM_F_MASKEDNEWDIFFERSOLD
        case COM_MASKED_NEW_DIFFERS_MASKED_OLD:
            if((NewVal & Com_Mask[FilterIndex]) !=
                        (Com_F_OldVal[FilterIndex] & Com_Mask[FilterIndex]))
            {
                State = COM_TRUE;
            }
            break;
#endif /* COM_F_MASKEDNEWDIFFERSOLD */
#ifdef COM_F_NEWISWITHIN_POS
        case COM_NEW_IS_WITHIN_POS:
            if((Com_POSMinMax[FilterIndex].Min <= NewVal) &&
                    (NewVal <= Com_POSMinMax[FilterIndex].Max))
            {
                State = COM_TRUE;
            }
            break;
#endif /* #ifdef COM_F_NEWISWITHIN_POS */

#ifdef COM_F_NEWISWITHIN_NEG
        case COM_NEW_IS_WITHIN_NEG:
            if((Com_NEGMinMax[FilterIndex].Min <= (sint32)NewVal) &&
                    ((sint32)NewVal <= Com_NEGMinMax[FilterIndex].Max))
            {
                State = COM_TRUE;
            }
            break;
#endif /* #ifdef COM_F_NEWISWITHIN_NEG */

#ifdef COM_F_NEWISOUTSIDE_POS
        case COM_NEW_IS_OUTSIDE_POS:
            if((NewVal < Com_POSMinMax[FilterIndex].Min) ||
                (NewVal > Com_POSMinMax[FilterIndex].Max))
            {
                State = COM_TRUE;
            }
            break;
#endif /* #ifdef COM_F_NEWISOUTSIDE_POS */

#ifdef COM_F_NEWISOUTSIDE_NEG
        case COM_NEW_IS_OUTSIDE_NEG:
            if(((sint32)NewVal < Com_NEGMinMax[FilterIndex].Min) ||
                ((sint32)NewVal > Com_NEGMinMax[FilterIndex].Max))
            {
                State = COM_TRUE;
            }
            break;
#endif /* #ifdef COM_F_NEWISOUTSIDE_NEG */


#ifdef COM_F_ONEEVERYN
        case COM_ONE_EVERY_N:
            if(Com_OneEveryN[FilterIndex].Occurrence == Com_OneEveryN[FilterIndex].Offset)
            {
                State = COM_TRUE;
            }
            /* NOTE on callContext_u8:
             * 1.Currently the values for the parameter callContext_u8 are COM_TRUE/COM_FALSE
             * 2.It is used only for filter ONE_EVERYN */
            if(callContext_u8 !=COM_FALSE)
            {
                /* Increment Occurance */
                Com_OneEveryN[FilterIndex].Occurrence++;
            }

            if(Com_OneEveryN[FilterIndex].Occurrence == Com_OneEveryN[FilterIndex].Period)
            {
                /*Reset the Occurrence to 0x00*/
                Com_OneEveryN[FilterIndex].Occurrence = 0;
            }
            break;
#endif /* #ifdef COM_F_ONEEVERYN */
        default:
            break;
    }
#ifdef COM_F_MASKEDNEWDIFFERSOLD
    if((State != COM_FALSE) && (Algorithm == COM_MASKED_NEW_DIFFERS_MASKED_OLD))
    {
        /* If Filter evaluates to TRUE then the New_value is placed
         * into Old_Value
         */
        Com_F_OldVal[FilterIndex] = NewVal;
    }
#endif /* #ifdef COM_F_MASKEDNEWDIFFERSOLD */
    return (State);
}
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
#endif /* #if (defined(COM_TxFilters) || defined(COM_RxFilters)) */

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
* AR40.16.2.0; 0     10.03.2015 BSH4KOR
*   CSCRM00782409	[ComStd][COM] Support Callout out of an I-PDU callout, 
*   AR.4.0.3 [COM381], [COM346],...
*   CSCRM00792708	Com4.0: Porting AR4016.2.0 tasks into CI repo
*   CSCRM00781519	[Com 4.0] Provide missing features needed for GM-IOT
* 
* AR40.15.2.0; 0     04.12.2014 BSH4KOR
*   CSCRM00690795	[FrIf] Fr_GeneralTypes limits FlexRay to 256 PDUs so extend to
*    uint16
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
* AR40.8.0.0; 0     10.07.2013 KHS4KOR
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
* $
*********************************************************************************************************
</BASDKey>*/
