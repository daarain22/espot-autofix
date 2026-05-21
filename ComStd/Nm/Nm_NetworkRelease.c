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
* $Name______:Nm_NetworkRelease$
* $Variant___:AR40.18.0.0$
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
 * Function Name: Nm_NetworkRelease
 
 * Description:   This is the AUTOSAR interface to release Network, this API calls either CanNm_NetworkRelease
 *                or FrNm_NetworkRelease based on the configuration.
 * Parameter:     NetworkHandle- Identification of the NM-channel
 * Return:        Nm_ReturnType
 * Retval:        NM_E_OK             - No error
 * Retval:        NM_E_NOT_OK         - Release for bus communication has failed
 * Retval:        NM_E_NOT_EXECUTED   - Function to release bus communication not executed
 *************************************************************************************************************/


#define NM_START_SEC_CODE
#include "Nm_MemMap.h"
FUNC(Nm_ReturnType, NM_CODE) Nm_NetworkRelease(CONST(NetworkHandleType, AUTOMATIC) NetworkHandle)
{
    P2CONST(Nm_ConfigType,AUTOMATIC,NM_APPL_CONST)      ConfDataPtr;
    P2CONST(Nm_BusNmApiType,AUTOMATIC,NM_APPL_CONST)    FuncPtr;

    #if (NM_COORDINATOR_SUPPORT_ENABLED != STD_OFF)
    P2VAR(Nm_NetworkRamType,AUTOMATIC,NM_APPL_DATA)     NetworkRamDataPtr;
    P2VAR(Nm_GlobalRamType,AUTOMATIC,NM_APPL_DATA)      GlobalRamDataPtr;
    #endif

    VAR(uint8_least, AUTOMATIC) RetVal_u;
    VAR(NetworkHandleType, AUTOMATIC) Nm_NetworkHandle;
    /**** End of declarations ****/

    /* Receive the Internal NmChannel structure index from the received ComM NetworkHandle*/
    Nm_NetworkHandle = NM_GET_HANDLE(NetworkHandle);
    RetVal_u = NM_E_NOT_OK;

    /* process only if the channel handle is within allowed range */
    if (Nm_NetworkHandle < NM_NUMBER_OF_CHANNELS)
    {
        ConfDataPtr = &Nm_ConfData_cs[Nm_NetworkHandle];

        #if (NM_COORDINATOR_SUPPORT_ENABLED == STD_OFF)
        FuncPtr = &Nm_BusNmApi[ConfDataPtr->BusNmType];
        RetVal_u = (*FuncPtr->BusNm_NetworkRelease)(NetworkHandle);
        #else

        GlobalRamDataPtr = &Nm_GlobalData_s;
        if (GlobalRamDataPtr->InitStatus != FALSE)
        {
            /* continue only if Nm_NetworkHandle is part of a Coordination cluster */
            if (ConfDataPtr->ClusterIdx != 0xFFu)
            {
                NetworkRamDataPtr = &Nm_CoordData_s[Nm_NetworkHandle];

                /* store the application sleep request (NetworkState = Release) */
                NetworkRamDataPtr->NetworkState = NM_E_RELEASED;

                if ((NetworkRamDataPtr->CoordState == NM_COORD_STATE_NORMAL) && \
                    (NetworkRamDataPtr->RemoteSleepStatus != FALSE))
                {
                    NetworkRamDataPtr->CoordState = NM_COORD_STATE_READY_SLEEP;
                    NM_DEC_COUNTER(GlobalRamDataPtr->ctNormal);
                }

                RetVal_u = NM_E_OK;
            }
            else
            {
                FuncPtr = &Nm_BusNmApi[ConfDataPtr->BusNmType];
                RetVal_u = (*FuncPtr->BusNm_NetworkRelease)(NetworkHandle);
            }
        }
        else
        {
            /* Report to DET as the NmCoordinator is not initialised */
            NM_DET_REPORT_ERROR(NetworkHandle, NM_SID_NETWORKRELEASE, NM_E_UNINIT);
        }
        #endif

    }
    else
    {
        /* Report to DET as the network handle parameter is not a configured network handle */
        NM_DET_REPORT_ERROR(NetworkHandle, NM_SID_NETWORKRELEASE, NM_E_HANDLE_UNDEF);
    }

    return ((Nm_ReturnType) RetVal_u);
}
#define NM_STOP_SEC_CODE
#include "Nm_MemMap.h"

/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.18.0.0; 0     01.07.2015 BSH4KOR
*   CSCRM00782245;CSCRM00881943;CSCRM00882000;CSCRM00882018;CSCRM00893792;CSCRM0
*   0893937;CSCRM00902183;CSCRM00938201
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
