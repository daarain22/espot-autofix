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
* $Name______:Nm_GetUserData$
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


/********************************************************************************************************
 * Function
 ********************************************************************************************************
 ********************************************************************************************************
 * Function Name: Nm_GetUserData
 
 * Description:   This is the AUTOSAR interface for getting the user data out of the most recently received
 *                NM message, this API calls either CanNm_GetUserData or FrNm_GetUserData based on the
 *                channel handle.
 * Parameter1:     NetworkHandle   - Identification of the NM-channel
 * Parameter2:     nmUserDataPtr   - Pointer where user data out of the last successfully received
 *                                        NM message shall be copied to.
 * Return:         Nm_ReturnType
 * Retval:         NM_E_OK         - No error
 * Retval:         NM_E_NOT_OK     - Getting of user data has failed
********************************************************************************************************/

/* This function is only available if NM_USER_DATA_ENABLED is set to TRUE */
#if(NM_USER_DATA_ENABLED != STD_OFF)
/* MISRA RULE 16.7 VIOLATION: This AUTOSAR protoype can not be changed */
#define NM_START_SEC_CODE
#include "Nm_MemMap.h"
FUNC(Nm_ReturnType, NM_CODE) Nm_GetUserData(
                                            CONST(NetworkHandleType, AUTOMATIC) NetworkHandle,
                                            CONSTP2VAR(uint8, AUTOMATIC, NM_APPL_DATA) nmUserDataPtr
                                           )
{
    P2CONST(Nm_ConfigType,AUTOMATIC,NM_APPL_CONST)      ConfDataPtr; /* Configuration pointer holds referrence of configuration data */
    P2CONST(Nm_BusNmApiType,AUTOMATIC,NM_APPL_CONST)    FuncPtr;     /* Pointer to Bus specific APIs */
    VAR(uint8_least, AUTOMATIC)  RetVal_u;                           /* Return value */
    VAR(NetworkHandleType, AUTOMATIC) Nm_NetworkHandle;              /* Network handle is received from ComM */
    /**** End of declarations ****/

    /* Receive the Internal NmChannel structure index from the received ComM NetworkHandle*/
    Nm_NetworkHandle = NM_GET_HANDLE(NetworkHandle);

    /* process only if the channel handle is within allowed range and the data pointer is valid */
    if ((Nm_NetworkHandle < NM_NUMBER_OF_CHANNELS) && (nmUserDataPtr != NULL_PTR))
    {
        /* Configuration pointer initialization */
        ConfDataPtr = &Nm_ConfData_cs[Nm_NetworkHandle];
        /* Holds the reference to Bus specific APIs */
        FuncPtr = &Nm_BusNmApi[ConfDataPtr->BusNmType];
        /* Calls the Bus specific API, RetVal_u assigned with NM_E_OK or NM_E_NOT_OK */
        RetVal_u = (*FuncPtr->BusNm_GetUserData)(NetworkHandle, nmUserDataPtr);
    }
    else
    {
        if (!(Nm_NetworkHandle < NM_NUMBER_OF_CHANNELS))
        {
            /* Report to DET as the network handle parameter is not a configured network handle */
             NM_DET_REPORT_ERROR(NetworkHandle, NM_SID_GETUSERDATA, NM_E_HANDLE_UNDEF);
        }
        else
        {
            //do nothing
        }
        if (nmUserDataPtr == NULL_PTR)
        {
            /* Report to DET as the parameter passed is  a null pointer*/
            NM_DET_REPORT_ERROR(NetworkHandle, NM_SID_GETUSERDATA, NM_E_PARAM_POINTER);
        }
        else
        {
            //do nothing
        }

        /* Reject the call: either Nm_NetworkHandle is not within allowed range or data pointer is invalid */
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
* AR40.7.0.0; 0     25.03.2013 KHS4KOR
*   CSCRM00503699 [ComStd 4.0] Doxygen based API documentation.
*   CSCRM00489805 All SchM_xxx files should have a possibility to distinguish 
*   between different resources
*   CSCRM00512749 [ComStd] : provide comstd package for March baseline.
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
* AR40.3.0.0; 1     21.03.2012 KNA1COB
*   Req:CSCRM00396524:[ComStd]Add registration of output artifacts to BAMF 
*   files.
*   Req:CSCRM00388880:[COMSTD]Introduce CamecCase typing for OAWscripts.
*   Req:CSCRM00389300:[ComStd] The Communication components shall support the 
*   BAMF (Build action manifest file) concept of the CDG.
*   Req:CSCRM00367629:[NMIF4.0] P1 Misc - 1
*   Req:CSCRM00367631:[NMIF4.0] P2 newAttribute
* 
* AR40.3.0.0; 0     07.03.2012 KNA1COB
*   AR40.3.0.0 release preparation.
*   synchoronizing Git repos and eASEE.
*   Module Header is added for BASD as per Coding Guidelines.
* 
* $
*********************************************************************************************************
</BASDKey>*/
