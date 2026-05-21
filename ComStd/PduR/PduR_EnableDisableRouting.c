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
* $Namespace_:\Comp\PduR$
* $Class_____:C$
* $Name______:PduR_EnableDisableRouting$
* $Variant___:AR40.18.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/
#include "IPduR.h"

/* ------------------------------------------------------------------------ */
/* Begin section for code */


/**
 **************************************************************************************************
 * PduR_DisableRouting : Control function to disable routing of PDUs from one src to one or more
 *                       than one dest layers.
 *
 * \param           PduR_RoutingPathGroupIdType id: RoutingPathGroupId
 *
 * \retval          None
 * \seealso
 * \usedresources
 **************************************************************************************************
 */

#define PDUR_START_SEC_CODE
#include "PduR_MemMap.h"


FUNC( void, PDUR_CODE ) PduR_DisableRouting( VAR(PduR_RoutingPathGroupIdType, AUTOMATIC) id)
{
/* checking for mode dependent routing is enabled or not during Pre-compile time */
#if defined(PDUR_MODE_DEPENDENT_ROUTING) && (PDUR_MODE_DEPENDENT_ROUTING != 0)
    /* Checking for Routing path id */
    if ((id != 0) && (id <= PDUR_RPGID_MAX))
    {
        /* Enter Critical Section */
        SchM_Enter_PduR_LockDisableRoutingNoNest();
        if((PDUR_RPG_ENROUTING_INFO)[(PDUR_RPG_CONFIG_INFO[id].rpg_Idx)] == TRUE)
        {
            /* Disable routing for this RPG */
            (PDUR_RPG_ENROUTING_INFO)[(PDUR_RPG_CONFIG_INFO[id].rpg_Idx)] = FALSE;
            /* Checking for data*/
            if (PDUR_RPG_CONFIG_INFO[id].targetInfo != NULL_PTR)
            {
                PduR_FifoDynIfPtr       dyn_If;
                PduR_TpSessDynPtr       dyn_Tp;
                P2VAR(PduR_BuffLockType, AUTOMATIC, PDUR_VAR)  buffPtr;
                P2CONST( PduR_TargetInfoType, AUTOMATIC, PDUR_CONST ) targetInfo;
                VAR(uint8, AUTOMATIC)   cntDest;
                VAR(uint8, AUTOMATIC)   index;

                targetInfo = PDUR_RPG_CONFIG_INFO[id].targetInfo;
                cntDest = PDUR_RPG_CONFIG_INFO[id].cntDest;

                for(index=0;index < cntDest;index++)
                {

                    switch(targetInfo->pathType)
                    {
                        case PDUR_FIFO_IF:

                                        dyn_If = (PduR_FifoDynIfPtr)targetInfo->destInfo;

                                        dyn_If->used           = 0;
                                        dyn_If->txConfPending  = 0;            /* Reset txConfPending to ignore TtxConfirmation. */
                                        dyn_If->writePtr       = dyn_If->readPtr; /* Remove all elements from the FIFO */

                            break;

                        case PDUR_UCSEB_TP:
                                        /* Buffer Lock needs to be locked */
                                        buffPtr = (P2VAR(PduR_BuffLockType, AUTOMATIC, PDUR_VAR))targetInfo->destInfo;
                                        buffPtr->bufferLock = 0;
                            break;

                        case PDUR_MCSEB_TP:
                                        buffPtr = (P2VAR(PduR_BuffLockType, AUTOMATIC, PDUR_VAR))targetInfo->destInfo;
                                        /* Decrement the lower Layer */
                                        buffPtr->lowerLayers = buffPtr->lowerLayers - 1;

                            break;

                        case PDUR_UCFIFO_TP:
                                        dyn_Tp = (PduR_TpSessDynPtr)targetInfo->destInfo;
                                        /*Reset the FIFO TP buffer*/
                                        dyn_Tp->writePtr =  dyn_Tp->readPtr;
                                        dyn_Tp->numRxLength = 0;
                                        dyn_Tp->numTxLength = 0;
                                        dyn_Tp->SduLength = 0;
                            break;

                        default:
                            break;


                    }
                    targetInfo++;

                }

            }/*End of if (PDUR_RPG_CONFIG_INFO[id].targetInfo != NULL_PTR)*/
        }/*End of if((PDUR_RPG_ENROUTING_INFO)[(PDUR_RPG_CONFIG_INFO[id].rpg_Idx)] == TRUE)*/
        SchM_Exit_PduR_LockDisableRoutingNoNest();
        /* Exit Critical section */
    }
    else
    {
        /* Routing path table id does not exist and the PduRDevErrorDetect is enabled */
        PDUR_REPORT_ERROR(PDUR_SID_DISABLEROUTING, PDUR_E_ROUTING_TABLE_ID_INVALID);
    }

   #else
        (void)id;
   #endif
}

#define PDUR_STOP_SEC_CODE
#include "PduR_MemMap.h"




/**
 **************************************************************************************************
 * PduR_EnableRouting : Control function to enable routing of PDUs from one src to one or more than
 *                      one dest layers.
 *
 * \param           PduR_RoutingPathGroupIdType id: RoutingPathGroupId
 *
 * \retval          None
 * \seealso
 * \usedresources
 **************************************************************************************************
 */


#define PDUR_START_SEC_CODE
#include "PduR_MemMap.h"

FUNC( void, PDUR_CODE ) PduR_EnableRouting( VAR(PduR_RoutingPathGroupIdType, AUTOMATIC) id)
{
/* check for mode dependent routing is enabled or not during Pre-compile time */
#if defined(PDUR_MODE_DEPENDENT_ROUTING) && (PDUR_MODE_DEPENDENT_ROUTING != 0)

     /* Checking for Routing path id */
     if ((id != 0) && (id <= PDUR_RPGID_MAX))
     {
         /* Enter Critical Section */
         SchM_Enter_PduR_LockEnableRoutingNoNest();

         /* Enable routing for this RPG */
         if ((PDUR_RPG_ENROUTING_INFO)[(PDUR_RPG_CONFIG_INFO[id].rpg_Idx)] == FALSE)
         {
            (PDUR_RPG_ENROUTING_INFO)[(PDUR_RPG_CONFIG_INFO[id].rpg_Idx)] = TRUE;

            /* Decrement the lower layers if the Routing path is Multicast SEB */
            if (PDUR_RPG_CONFIG_INFO[id].targetInfo != NULL_PTR)
            {
                PduR_TpSessDynPtr       dyn_Tp;
                P2VAR(PduR_BuffLockType, AUTOMATIC, PDUR_VAR) buffPtr;
                const PduR_TargetInfoType     *targetInfo;
                VAR(uint8, AUTOMATIC)   cntDest;
                VAR(uint8, AUTOMATIC)   index;

                targetInfo = PDUR_RPG_CONFIG_INFO[id].targetInfo;
                cntDest = PDUR_RPG_CONFIG_INFO[id].cntDest;
                for(index=0;index < cntDest;index++)
                {
                    switch(targetInfo->pathType)
                    {
                            case PDUR_MCSEB_TP:
                                        buffPtr = (PduR_BuffLockType*)targetInfo->destInfo;
                                        /* Increment the lower Layer */
                                        buffPtr->lowerLayers = buffPtr->lowerLayers + 1;

                                 break;
                            case PDUR_UCSEB_TP:
                                        buffPtr = (PduR_BuffLockType*)targetInfo->destInfo;
                                        /* Increment the lower Layer */
                                        buffPtr->lowerLayers = 1;
                                        buffPtr->bufferLock = 0;

                                 break;
                            case PDUR_UCFIFO_TP:
                                        dyn_Tp = (PduR_TpSessDynPtr)targetInfo->destInfo;
                                        /*Reset the FIFO TP buffer*/
                                        dyn_Tp->writePtr =  dyn_Tp->readPtr;
                                        dyn_Tp->numRxLength = 0;
                                        dyn_Tp->numTxLength = 0;
                                        dyn_Tp->SduLength = 0;
                                 break;
                            default:
                                 break;

                    }

                    targetInfo++;

                }

            }
         }


         SchM_Exit_PduR_LockEnableRoutingNoNest();
         /* Exit Critical Section */
     }
     else
     {
        /* Routing path group id does not exist and the PduRDevErrorDetect is enabled */
        PDUR_REPORT_ERROR(PDUR_SID_ENABLEROUTING, PDUR_E_ROUTING_TABLE_ID_INVALID);
     }

   #else
      (void)id;
   #endif
}
/* ------------------------------------------------------------------------ */
/* End section for code */

#define PDUR_STOP_SEC_CODE
#include "PduR_MemMap.h"

/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.18.0.0; 1     18.07.2015 BSH4KOR
*   CSCRM00514069;CSCRM00514077;CSCRM00782242;CSCRM00881941;CSCRM00882016;CSCRM0
*   0893798;CSCRM00895649;CSCRM00902183;CSCRM00911023;CSCRM00938201;CSCRM0095130
*   3;CSCRM00881998;CSCRM00893937;CSCRM00909385;CSCRM00910120;CSCRM00930309;CSCR
*   M00934389;CSCRM00955859
* 
* AR40.18.0.0; 0     14.07.2015 BSH4KOR
*   CSCRM00514069;CSCRM00514077;CSCRM00782242;CSCRM00881941;CSCRM00882016;CSCRM0
*   0893798;CSCRM00895649;CSCRM00902183;CSCRM00911023;CSCRM00938201;CSCRM0095130
*   3;CSCRM00881998;CSCRM00893937;CSCRM00909385;CSCRM00910120;CSCRM00930309;CSCR
*   M00934389
* 
* AR40.17.1.0; 0     15.05.2015 BSH4KOR
*   CSCRM00874858;CSCRM00857403;CSCRM00830296;CSCRM00856937
* 
* AR40.16.1.0; 0     02.02.2015 BSH4KOR
*   CSCRM00779453	[AEEE-Pro] : *Cfg_BSWMD.arxml not getting registered to 
*   MetaDataFramework in AEEE-Pro
*   CSCRM00766318	[PduR] Support for Queueing in PduR
* 
* AR40.10.0.0; 1     25.11.2013 KHS4KOR
*   CSCRM00599668	[PduR AR40]  Correct file names in include statements.
*   CSCRM00591882	[PduR] Correct Id's in PduR has to be generated for SoAd
*   CSCRM00588833	[CUBAS] Change of AR-Package path in references within ARXML 
*   files
*   CSCRM00598180	[PduR 4.0] Multi-Core Support
* 
* AR40.10.0.0; 0     29.10.2013 KHS4KOR
*   CSCRM00580079	[ComStd]Provide function-reference of BSW-diagnostics to 
*   support DSM calibration approach (SHIFTVIEW)
*   CSCRM00586606	[PduR]Provide function-reference of BSW-diagnostics to support
*    DSM MULTICORE concept (call-context)
*   CSCRM00582070	[PduR AR40] Provide a MemMap header for each COMP (AR4.0.x) 
*   with default configuration for TC27/JDP57
*   CSCRM00582138	CUBAS COMStack: Structure padding should be taken care for all
*    comstack Modules for better resource Optimisation
*   CSCRM00582026	[PduR] oAW TypeSystem BugFix
*   CSCRM00582246	[PduR] Make shortnames in PduRRoutingPath unique
* 
* AR40.8.0.0; 0     03.07.2013 KHS4KOR
*   CSCRM00517892	[PduR] Usage of Symbolic names for Diagnosis path in PduR
*   CSCRM00535551	[PduR] Removal of KLineTp and UpL related code from PduR 
*   templates
*   CSCRM00538244	[ComStd]Add importer scripts to CUBAS moduls
*   CSCRM00534519	[PduR 4.0] Fix for Wrong file inclusion in PduR_Com.h
*   CSCRM00545208	[Pdur 4.0] : Fix for difference in function name & function 
*   definition when Tx Muticast Routing path is configured from IpduM to 
*   Multiple LoIf.
*   CSCRM00529240	[PduR] Handling of Tx Confirmation incase of communication 
*   interface multicast transmission
*   CSCRM00531088	[PduR] Different usecases with communication interface 
*   multicast transmission
*   CSCRM00545576	[PduR] Change Cdd user module header file name
*   CSCRM00442392	[PDUR4.0] IPDU Gateways for TP
*   CSCRM00541778	[CUBAS] CLF-Update for every CUBAS COMP, AR4.0
*   CSCRM00526913	[ComStd-AR40] Remove EcucDefinitionCollection from 
*   *_EcucParamDef.arxml
* 
* AR40.7.0.0; 0     25.03.2013 KHS4KOR
*   CSCRM00489806 All SchM_xxx files should have a possibility to distinguish 
*   between different resources
*   CSCRM00512749 [ComStd] : provide comstd bug fix for freecubas team in 
*   AR40.7.0.0 package.
*   CSCRM00503652 [PduR] I-PDU Gateway for CDD layers
*   CSCRM00437581 [PDUR4.0] P11 Mischellaneous_Code_Changes_02
* 
* AR40.6.0.0; 0     21.12.2012 KNA1COB
*   CSCRM00469902 : [PDUR] Code Coverage and RTMG improvement for PDUR.
* 
* AR40.4.0.0; 1     26.06.2012 KNA1COB
*   CSCRM00375217	[BSW4.0] Comstack-Monitorings must report "Good-Condition" 
*   towards DEM
*   CSCRM00418044	[ComStd]The signature of the API <msn>_TriggerTransmit() is 
*   changed in all 
*   
*   the modules.
*   CSCRM00418048	[ComStd]The signature of the API <msn>_TriggerTransmit() is 
*   changed in all 
*   
*   the modules.
*   CSCRM00418071	[PDUR] OAW templates causes Java Stack Overflow error in some 
*   scenarios
*   CSCRM00416194	[PduR]: Compiler error in PduR_IpduMTriggerTransmit.c (Defect:
*    
*   
*   CSCRM00414128)
*   CSCRM00404541	[PDUR4.0] P6 OAW Restructure
*   CSCRM00405678	[PDUR] P1 support interfaces for DCM and TP implementation 
*   specifics to 
*   
*   SAWJ1939Tp
*   CSCRM00404543	[PduR40] PDUR modifications to support Ethernet stack
*   CSCRM00423570	[PDUR] Dem.h header file include to be uniform across modules
*   CSCRM00423574	[PDUR] Update of DCM and Tp Related Interfaces to AR4.0.2
*   CSCRM00424827	[PDUR] GetVersion Info macro has to be moved into 
*   Pdur_GetVersion info file 	
*   
*   	       to avoid misra warning
*   
*   CSCRM00404028	[PduR40] PDUR modifications to support Ethernet stack
*   
*   CSCRM00410384	DNC_CUBAS_ComStack_COMMON	[ComStd] Package Delivery AR40.4.0.0
*   CSCRM00417080	DNC_CUBAS_ComStack_COMMON	[ComStd]EcuC-ParamDef change of path
* 
* $
*********************************************************************************************************
</BASDKey>*/
