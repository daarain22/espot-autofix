<#--
<RBHead>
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
</RBHead>
-->
/*
********************************************************************************************************************** 
*
* COPYRIGHT RESERVED, ${YEAR} Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
********************************************************************************************************************** 
*/

#ifndef _RBF_SFTYHW_WDGM_RTECFG_
#define _RBF_SFTYHW_WDGM_RTECFG_

/* Defines for enable the required hooks (in the Rte_Hooks.h).
 * File has to be included by the Rte_UserCfg.h (or Rte_Cfg.h)
 * which will be included by the Rte_Hooks.h */
 

<#if Runnable_List ? has_content>
<#list 0..(Runnable_List ?size - 1) as Lists_Check>
<#assign Runnable_Lists = Runnable_List [Lists_Check]>
#define Rte_Runnable_${Runnable_Lists}_Start     1
</#list>
</#if>
 
<#if Deadline_Runnable_List ? has_content>
<#list 0..(Deadline_Runnable_List ? size - 1) as Lists_Check>
<#assign Deadline_Runnable_Lists = Deadline_Runnable_List[Lists_Check]>
#define Rte_Runnable_${Deadline_Runnable_Lists}_Return    1
</#list>
</#if>

<#if Int_Transition_Final_StrtPt ?has_content>
<#list 0..(Int_Transition_Final_StrtPt ?size - 1) as Lists_Check>
<#assign Int_Transition_StartPt = Int_Transition_Final_StrtPt [Lists_Check]>
extern void ${Int_Transition_StartPt}_Start(void);
</#list>
</#if>

<#if Int_Transition_Final_EndPt ?has_content>
<#list 0..(Int_Transition_Final_EndPt ?size - 1) as Lists_Check>
<#assign Int_Transition_EndPt = Int_Transition_Final_EndPt [Lists_Check]>
extern void ${Int_Transition_EndPt}_Return(void);
</#list>
</#if>

<#if Ext_Transition_Final_StrtPt?has_content>
<#list 0..(Ext_Transition_Final_StrtPt ?size - 1) as Lists_Check>
<#assign Ext_Transition_StartPt = Ext_Transition_Final_StrtPt [Lists_Check]>
extern void ${Ext_Transition_StartPt}_Start(void);
</#list>
</#if>

<#if Ext_Transition_Final_EndPt?has_content>
<#list 0..(Ext_Transition_Final_EndPt ?size - 1) as Lists_Check>
<#assign Ext_Transition_EndPt = Ext_Transition_Final_EndPt [Lists_Check]>
extern void ${Ext_Transition_EndPt}_Return(void);
</#list>
</#if>


#endif /* _RBF_SFTYHW_WDGM_RTECFG_ */
