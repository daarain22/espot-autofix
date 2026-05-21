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
* $Namespace_:\Comp\Nm$
* $Class_____:C$
* $Name______:Nm_GetCoordState$
* $Variant___:AR40.17.1.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/
/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

/* NM Interface private header file, this file is included only by Nm module */
#include "Nm_Priv.h"

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/**************************************************************************************************************
 * Function
 **************************************************************************************************************
 **************************************************************************************************************
 * Function Name: Nm_GetCoordState
 * Syntax :  FUNC(Nm_ReturnType, NM_CODE) Nm_GetCoordState(
                                                const NetworkHandleType NetworkHandle,
                                                CONSTP2VAR(Nm_CoordStateType, AUTOMATIC, NM_APPL_DATA) nmCoordStatePtr
                                             )
 * Description:   To get the current state of NM Coordinator
 * Parameter1:    NetworkHandle   - Identification of the NM-channel
 * Parameter2:    nmCoordStatePtr - Pointer to the location where the coordinator state shall be copied
 * Return:        Nm_ReturnType
 * Retval:        NM_E_OK         - No error
 * Retval:        NM_E_NOT_OK     - Getting of NmCoord state has failed
*************************************************************************************************************/

#if (NM_COORDINATOR_SUPPORT_ENABLED != STD_OFF)
#define NM_START_SEC_CODE
#include "Nm_MemMap.h"
FUNC(Nm_ReturnType, NM_CODE) Nm_GetCoordState(
                                                const NetworkHandleType NetworkHandle,
                                                CONSTP2VAR(Nm_CoordStateType, AUTOMATIC, NM_APPL_DATA) nmCoordStatePtr
                                             )
{
    P2VAR(Nm_NetworkRamType,AUTOMATIC,NM_APPL_DATA) NetworkRamDataPtr; /* Holds coordinator state */
    P2VAR(Nm_GlobalRamType,AUTOMATIC,NM_APPL_DATA)  GlobalRamDataPtr;  /* Gets global Data from Network */
    VAR(uint8_least, AUTOMATIC)  RetVal_u;                             /* Return value */
    VAR(NetworkHandleType, AUTOMATIC) Nm_NetworkHandle;                /* Network handle is stored */
    /**** End of declarations ****/

    /* Receive the Internal NmChannel structure index from the received ComM NetworkHandle*/
    Nm_NetworkHandle = NM_GET_HANDLE(NetworkHandle);

    /* Gets global data of Timers, initialisation status, Network States, Cluster status */
    GlobalRamDataPtr = &Nm_GlobalData_s;

    /* process only if the channel handle is within allowed range && valid pointer && Nm is initialised */
    if ((Nm_NetworkHandle < NM_NUMBER_OF_CHANNELS) && (nmCoordStatePtr != NULL_PTR) && \
        (GlobalRamDataPtr->InitStatus != FALSE))
    {
        /* Gets the Coordstate data and holds in NetworkRamDataPtr */
        NetworkRamDataPtr = &Nm_CoordData_s[Nm_NetworkHandle];
        /* Holds coordinator state */
        *nmCoordStatePtr = NetworkRamDataPtr->CoordState;

        RetVal_u = NM_E_OK;
    }
    else
    {
        /* reject the call: either Nm_NetworkHandle is invalid OR pointer passed is invalid */
        RetVal_u = NM_E_NOT_OK;
    }

    return((Nm_ReturnType)RetVal_u);
}
#define NM_STOP_SEC_CODE
#include "Nm_MemMap.h"
#endif
/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.17.1.0; 0     15.05.2015 BSH4KOR
*   CSCRM00874858;CSCRM00857403
* 
* AR40.17.0.0; 0     04.04.2015 BSH4KOR
*   CSCRM00835835;CSCRM00774569;CSCRM00797886;CSCRM00813329
* 
* AR40.10.0.0; 0     29.10.2013 KHS4KOR
*   CSCRM00580079	[ComStd]Provide function-reference of BSW-diagnostics to 
*   support DSM calibration approach (SHIFTVIEW)
*   CSCRM00582043	[Nm AR40] Provide a MemMap header for each COMP (AR4.0.x) with
*    default configuration for TC27/JDP57
*   CSCRM00580078	[ComStd]Provide function-reference of BSW-diagnostics to 
*   support DSM MULTICORE concept (call-context)
*   CSCRM00582138	CUBAS COMStack: Structure padding should be taken care for all
*    comstack Modules for better resource Optimisation
* 
* AR40.6.0.0; 0     26.12.2012 KNA1COB
*   Variant name changed to 
*   AR40.6.0.0.
*   for AWB 1.6.0 templates are updated.
*   CSCRM00476593 : Integration of freeCUBAS changes(Hex Neutral) into CUBAS 
*   development line.
* 
* AR40.6_2012-12; 0     21.12.2012 KNA1COB
*   CSCRM00469585 : [ComStd]Optimize BAMF Files to reduce build time with 
*   AWB/BCT
* 
* AR40.4.0.0; 1     25.06.2012 KNA1COB
*   CSCRM00403964	[NMIF4.0] P4 ChannelID harmonization
*   CSCRM00404997	[NMIF4.0] P4 ChannelID harmonization
*   CSCRM00405010	[NMIF4.0] P4 ChannelID harmonization
*   CSCRM00403961	[NMIF4.0] P10 Nm_TxTimeoutException
*   CSCRM00403962	[NMIF4.0] P11 Version Check
*   CSCRM00403965	[NMIF4.0] P5 DET
*   CSCRM00403967	[NMIF4.0] P6 shutdown timer per channel
*   CSCRM00403968	[NMIF4.0] P7 Nm_GetVersionInfo
*   CSCRM00403970	[NMIF4.0] P8 NmStateReportEnabled
*   CSCRM00403971	[NMIF4.0] P9 Nm_RepeatMessageIndication
*   
*   CSCRM00410384	DNC_CUBAS_ComStack_COMMON	[ComStd] Package Delivery AR40.4.0.0
*   CSCRM00417080	DNC_CUBAS_ComStack_COMMON	[ComStd]EcuC-ParamDef change of path
* 
* AR40.4.0.0; 0     31.05.2012 KNA1COB
*   CSCRM00414307 : [CUBAS] History info in C- and H- header.
*   CSCRM00417080 : [ComStd]EcuC-ParamDef change of path.
*   CSCRM00367637 [NMIF4.0] P4 ChannelID harmonization
*   CSCRM00367645 [NMIF4.0] P11 Version Check
*   CSCRM00367641 [NMIF4.0] P7 Nm_GetVersionInfo
* 
* AR40.3.0.0; 0     07.03.2012 KNA1COB
*   AR40.3.0.0 release preparation.
*   synchoronizing Git repos and eASEE.
*   Module Header is added for BASD as per Coding Guidelines.
* 
* AR40.01.00.00; 1     30.09.2011 PBT2KOR
*   CamelCase
* 
* AR40.01.00.00; 0     30.09.2011 PBT2KOR
*   NM AR40.01.00.00 release
* 
* $
*********************************************************************************************************
</BASDKey>*/
