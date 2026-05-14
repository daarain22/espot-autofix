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

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
*/

#include "mocmpu_co_wrappers.h"
#include "rbf_SftyHw_WdgM_Hook.h"



#if (RTE_VFB_TRACE == 1)

#define RBF_SFTYHW_WDGM_START_SEC_CODE
#include "rbf_SftyHw_WdgM_MemMap.h"

/* ************************************************************************************************************************************************************ */
/*                                                              BOSCH Ini Supervision                                                                           */
/* ************************************************************************************************************************************************************ */

<#if Runnable_Ini_Sorted_List ? has_content>
<#list 0..(Runnable_Ini_Sorted_List?size - 1) as Lists_Check>
<#if SE_Ini_Sorted_List ? has_content && CP_Ini_Sorted_List ? has_content>
<#if Lists_Check < SE_Ini_Sorted_List ?size && Lists_Check < CP_Ini_Sorted_List?size>
<#assign Runnable_Ini_Lists = Runnable_Ini_Sorted_List [Lists_Check]>
<#assign SupervisedEntity_Ini_Lists = SE_Ini_Sorted_List [Lists_Check]>
<#assign Checkpoints_Ini_StartList = CP_Ini_Sorted_List[Lists_Check]>
/**************************************************************************************************
 * Name         :   Rte_Runnable_${Runnable_Ini_Lists}_Start

 * Description  :   This API should support for Alive/Deadline Monitoring based on Runnable.
 *                  Rte_Runnable_${Runnable_Ini_Lists}_Start
 * Parameters[in]   :   None
 * Parameters[inout]:   None
 * Parameters[out]  :   None
 * Return Value     :   None
 * Limitations      :   None
 ***************************************************************************************************/
void Rte_Runnable_${Runnable_Ini_Lists}_Start(void)
{

   WdgM_CheckpointReached(WdgMConf_WdgMSupervisedEntity_${SupervisedEntity_Ini_Lists}, WdgMConf_WdgMCheckpoint_${Checkpoints_Ini_StartList}); 

}
</#if>
</#if>
</#list>
</#if>

<#if Deadline_Ini_Sorted_List ?has_content>
<#list 0..(Deadline_Ini_Sorted_List ?size - 1) as Lists_Check>
<#if SupervisedEntity_Ini_Sorted_List ? has_content && Deadline_Ini_StopCP_Sorted_List ? has_content>
<#if Lists_Check < SupervisedEntity_Ini_Sorted_List ?size && Lists_Check < Deadline_Ini_StopCP_Sorted_List?size>
<#assign Deadline_Ini_Runnable_Lists = Deadline_Ini_Sorted_List [Lists_Check]>
<#assign SupervisedEntity_Ini_Lists = SupervisedEntity_Ini_Sorted_List[Lists_Check]>
<#assign Checkpoints_Ini_EndList = Deadline_Ini_StopCP_Sorted_List[Lists_Check]>
/**************************************************************************************************
 * Name         :   Rte_Runnable_${Deadline_Ini_Runnable_Lists}_Return

 * Description  :   This API should support for Deadline Monitoring based on Runnable.
 *                  Rte_Runnable_${Deadline_Ini_Runnable_Lists}_Return
 * Parameters[in]   :   None
 * Parameters[inout]:   None
 * Parameters[out]  :   None
 * Return Value     :   None
 * Limitations      :   None
 ***************************************************************************************************/
void Rte_Runnable_${Deadline_Ini_Runnable_Lists}_Return(void)
{

   WdgM_CheckpointReached(WdgMConf_WdgMSupervisedEntity_${SupervisedEntity_Ini_Lists}, WdgMConf_WdgMCheckpoint_${Checkpoints_Ini_EndList}); 
 
}
</#if>
</#if>
</#list>
</#if>

/* ************************************************************************************************************************************************************ */
/*                                                              BOSCH Supervision                                                                           */
/* ************************************************************************************************************************************************************ */
<#if Runnable_Sorted_List ? has_content>
<#list 0..(Runnable_Sorted_List?size - 1) as Lists_Check>
<#if SE_Sorted_List ? has_content && CP_Sorted_List ? has_content>
<#if Lists_Check < SE_Sorted_List ?size && Lists_Check < CP_Sorted_List?size>
<#assign Runnable_Lists = Runnable_Sorted_List [Lists_Check]>
<#assign SupervisedEntityLists = SE_Sorted_List [Lists_Check]>
<#assign Checkpoints_StartList = CP_Sorted_List[Lists_Check]>
/**************************************************************************************************
 * Name         :   Rte_Runnable_${Runnable_Lists}_Start

 * Description  :   This API should support for Alive/Deadline Monitoring based on Runnable.
 *                  Rte_Runnable_${Runnable_Lists}_Start
 * Parameters[in]   :   None
 * Parameters[inout]:   None
 * Parameters[out]  :   None
 * Return Value     :   None
 * Limitations      :   None
 ***************************************************************************************************/
void Rte_Runnable_${Runnable_Lists}_Start(void)
{  
    WdgM_CheckpointReached(WdgMConf_WdgMSupervisedEntity_${SupervisedEntityLists}, WdgMConf_WdgMCheckpoint_${Checkpoints_StartList}); 
}
</#if>
</#if>
</#list>
</#if>

<#if Deadline_Sorted_List ?has_content>
<#list 0..(Deadline_Sorted_List ?size - 1) as Lists_Check>
<#if SupervisedEntity_Sorted_List ? has_content && Deadline_StopCP_Sorted_List ? has_content>
<#if Lists_Check < SupervisedEntity_Sorted_List ?size && Lists_Check < Deadline_StopCP_Sorted_List?size>
<#assign Deadline_Runnable_Lists = Deadline_Sorted_List [Lists_Check]>
<#assign SupervisedEntityLists = SupervisedEntity_Sorted_List[Lists_Check]>
<#assign Checkpoints_EndList = Deadline_StopCP_Sorted_List[Lists_Check]>
/**************************************************************************************************
 * Name         :   Rte_Runnable_${Deadline_Runnable_Lists}_Return

 * Description  :   This API should support for Deadline Monitoring based on Runnable.
 *                  Rte_Runnable_${Deadline_Runnable_Lists}_Return
 * Parameters[in]   :   None
 * Parameters[inout]:   None
 * Parameters[out]  :   None
 * Return Value     :   None
 * Limitations      :   None
 ***************************************************************************************************/
void Rte_Runnable_${Deadline_Runnable_Lists}_Return(void)
{
    WdgM_CheckpointReached(WdgMConf_WdgMSupervisedEntity_${SupervisedEntityLists}, WdgMConf_WdgMCheckpoint_${Checkpoints_EndList}); 
   
}
</#if>
</#if>
</#list>
</#if>




<#if Int_Transition_Final_StrtPt ?has_content>
<#list 0..(Int_Transition_Final_StrtPt ?size - 1) as Lists_Check>
<#if Int_Transition_Final_SEStrt ? has_content && Int_Transition_Final_CPStrt ? has_content>
<#if Lists_Check < Int_Transition_Final_SEStrt ?size && Lists_Check < Int_Transition_Final_CPStrt?size>
<#assign Int_Transition_StartPt = Int_Transition_Final_StrtPt [Lists_Check]>
<#assign SE_Strt = Int_Transition_Final_SEStrt [Lists_Check]>
<#assign CP_Strt = Int_Transition_Final_CPStrt[Lists_Check]>
/**************************************************************************************************
 * Name         :   ${Int_Transition_StartPt}_Start

 * Description  :   This API should support for Internal Logical Graph.
 *                  ${Int_Transition_StartPt}_Start
 * Parameters[in]   :   None
 * Parameters[inout]:   None
 * Parameters[out]  :   None
 * Return Value     :   None
 * Limitations      :   None
 ***************************************************************************************************/
void ${Int_Transition_StartPt}_Start(void)
{

   WdgM_CheckpointReached(WdgMConf_WdgMSupervisedEntity_${SE_Strt}, WdgMConf_WdgMCheckpoint_${CP_Strt}); 

}
</#if>
</#if>
</#list>
</#if>


<#if Int_Transition_Final_EndPt ?has_content>
<#list 0..(Int_Transition_Final_EndPt ?size - 1) as Lists_Check>
<#if Int_Transition_Final_SEEnd ? has_content && Int_Transition_Final_CPEnd ? has_content>
<#if Lists_Check < Int_Transition_Final_SEEnd ?size && Lists_Check < Int_Transition_Final_CPEnd?size>
<#assign Int_Transition_EndPt = Int_Transition_Final_EndPt [Lists_Check]>
<#assign SE_End = Int_Transition_Final_SEEnd [Lists_Check]>
<#assign CP_End = Int_Transition_Final_CPEnd[Lists_Check]>
/**************************************************************************************************
 * Name         :   ${Int_Transition_EndPt}_Return

 * Description  :   This API should support for Internal Logical Graph.
 *                  ${Int_Transition_EndPt}_Return
 * Parameters[in]   :   None
 * Parameters[inout]:   None
 * Parameters[out]  :   None
 * Return Value     :   None
 * Limitations      :   None
 ***************************************************************************************************/
void ${Int_Transition_EndPt}_Return(void)
{

  WdgM_CheckpointReached(WdgMConf_WdgMSupervisedEntity_${SE_End}, WdgMConf_WdgMCheckpoint_${CP_End}); 

}
</#if>
</#if>
</#list>
</#if>

<#if Ext_Transition_Final_StrtPt ?has_content>
<#list 0..(Ext_Transition_Final_StrtPt ?size - 1) as Lists_Check>
<#if Ext_Transition_Final_SEStrt ? has_content && Ext_Transition_Final_CPStrt ? has_content>
<#if Lists_Check < Ext_Transition_Final_SEStrt ?size && Lists_Check < Ext_Transition_Final_CPStrt ?size>
<#assign Ext_Transition_StartPt = Ext_Transition_Final_StrtPt [Lists_Check]>
<#assign SE_Strt = Ext_Transition_Final_SEStrt [Lists_Check]>
<#assign CP_Strt = Ext_Transition_Final_CPStrt[Lists_Check]>
/**************************************************************************************************
 * Name         :   ${Ext_Transition_StartPt}_Start

 * Description  :   This API should support for Internal Logical Graph.
 *                  ${Ext_Transition_StartPt}_Start
 * Parameters[in]   :   None
 * Parameters[inout]:   None
 * Parameters[out]  :   None
 * Return Value     :   None
 * Limitations      :   None
 ***************************************************************************************************/
void ${Ext_Transition_StartPt}_Start(void)
{

   WdgM_CheckpointReached(WdgMConf_WdgMSupervisedEntity_${SE_Strt}, WdgMConf_WdgMCheckpoint_${CP_Strt}); 

}
</#if>
</#if>
</#list>
</#if>


<#if Ext_Transition_Final_EndPt ?has_content>
<#list 0..(Ext_Transition_Final_EndPt ?size - 1) as Lists_Check>
<#if Ext_Transition_Final_SEEnd ? has_content && Ext_Transition_Final_CPEnd ? has_content>
<#if Lists_Check < Ext_Transition_Final_SEEnd ?size && Lists_Check < Ext_Transition_Final_CPEnd?size>
<#assign Ext_Transition_EndPt = Ext_Transition_Final_EndPt [Lists_Check]>
<#assign SE_End = Ext_Transition_Final_SEEnd [Lists_Check]>
<#assign CP_End = Ext_Transition_Final_CPEnd[Lists_Check]>
/**************************************************************************************************
 * Name         :   ${Ext_Transition_EndPt}_Return

 * Description  :   This API should support for Internal Logical Graph.
 *                  ${Ext_Transition_EndPt}_Return
 * Parameters[in]   :   None
 * Parameters[inout]:   None
 * Parameters[out]  :   None
 * Return Value     :   None
 * Limitations      :   None
 ***************************************************************************************************/
void ${Ext_Transition_EndPt}_Return(void)
{

   WdgM_CheckpointReached(WdgMConf_WdgMSupervisedEntity_${SE_End}, WdgMConf_WdgMCheckpoint_${CP_End}); 

}
</#if>
</#if>
</#list>
</#if>

#define RBF_SFTYHW_WDGM_STOP_SEC_CODE
#include "rbf_SftyHw_WdgM_MemMap.h"

#else

#error VFB trace optional is not enabled. VFB-Trace has to be enabled in configuration and MAK.

#endif
