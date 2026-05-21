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
* $Namespace_:\Comp\CanNm$
* $Class_____:C$
* $Name______:CanNm_SetUserData$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "CanNm_Inl.h"


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

/**************************************************************************************************/
/* Global functions (declared in header files )                                                   */
/**************************************************************************************************/
/***************************************************************************************************
 Function name    : CanNm_SetUserData
 
 Description      : This is the AUTOSAR interface to set user data for messages transmitted next
                    on the bus
 Parameter        : nmChannelHandle - Identification of the NM-channel
                  : nmUserDataPtr - Pointer where the user data for the next transmit of NM message
                    shall be copied from
 Return value     : NM_E_OK - Setting of User data was successful
                  : NM_E_NOT_OK - Setting of User data failed.
 ***************************************************************************************************
 */
/* Configuration of CanNm_SetUserData is optional and available only if CANNM_USER_DATA_ENABLED is
   set to TRUE, CANNM_PASSIVE_MODE_ENABLED and CANNM_COM_USER_DATA_SUPPORT are disabled */
#if((CANNM_USER_DATA_ENABLED != STD_OFF) && (CANNM_PASSIVE_MODE_ENABLED == STD_OFF) && (CANNM_COM_USER_DATA_SUPPORT == STD_OFF))

#define CANNM_START_SEC_CODE
#include "CanNm_MemMap.h"
FUNC(Nm_ReturnType, CANNM_CODE) CanNm_SetUserData(
                                                     CONST(NetworkHandleType, AUTOMATIC) nmChannelHandle,
                                                     CONSTP2CONST(uint8, AUTOMATIC, CANNM_APPL_DATA) nmUserDataPtr
                                                  )
{
    /* Variable to hold the length of User Data */
    VAR(uint8, AUTOMATIC)   UserDataLen;

    /* Pointer to global buffer holding User Data */
    P2VAR(uint8, AUTOMATIC, CANNM_APPL_DATA) BufferPtr;

    /* Variable to hold the Network Handle of CanNm */
    VAR(NetworkHandleType, AUTOMATIC) CanNm_NetworkHandle;

    /**** End Of Declarations ****/

    /* Receive CanNm Channel Index from the received ComM ChannelID */
    CanNm_NetworkHandle = CANNM_GET_HANDLE(nmChannelHandle);

    /********************************* Start: DET *************************************/

    /* Report DET if Network Handle is Invalid */
    CANNM_DET_REPORT_ERROR_NOK((CanNm_NetworkHandle >= CANNM_NUMBER_OF_CHANNELS),
                            nmChannelHandle, CANNM_SID_SETUSERDATA, CANNM_E_INVALID_CHANNEL)

    /* Report DET if received Pointer is a Null Pointer*/
    CANNM_DET_REPORT_ERROR_NOK((nmUserDataPtr == NULL_PTR),
                            nmChannelHandle, CANNM_SID_SETUSERDATA, CANNM_E_NULL_POINTER)

    /* Report DET if CANNM is Uninitialized */
    CANNM_DET_REPORT_ERROR_NOK((CanNm_RamData_s[CanNm_NetworkHandle].State_u8 == NM_STATE_UNINIT),
                            nmChannelHandle, CANNM_SID_SETUSERDATA, CANNM_E_NO_INIT)

    /*********************************  End: DET  *************************************/

    /* Get the length of user data to be transmitted next on the bus    */
    UserDataLen = CanNm_ConfigData_cs[CanNm_NetworkHandle].UserDataLength_u8;

    BufferPtr = &(CanNm_RamData_s[CanNm_NetworkHandle].UserDataBuffer_au8[0]);

    /* suspend interrupts to provide Data consistency */
    /* Enter Critical Section */
    /* This line might throw MISRA warning if critical section SETUSERDATA is not defined */
    SchM_Enter_CanNm_SetUserDataNoNest();

    /* This is an internal function with predictable run-time; hence doesn't affect interrupt lock */
    CanNm_CopyBuffer(nmUserDataPtr,BufferPtr,UserDataLen);

    /* enable interrupts */
    /* Leave Critical Section */
    /* This line might throw MISRA warning if critical section SETUSERDATA is not defined */
    SchM_Exit_CanNm_SetUserDataNoNest();

    /* return successful operation */
    return NM_E_OK;
}
#define CANNM_STOP_SEC_CODE
#include "CanNm_MemMap.h"
#endif

/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.18.0.0; 0     01.07.2015 BSH4KOR
*   CSCRM00782244;CSCRM00881944;CSCRM00881975;CSCRM00882019;CSCRM00893937;CSCRM0
*   0902183;CSCRM00938201
* 
* AR40.17.1.0; 0     15.05.2015 BSH4KOR
*   CSCRM00855712;CSCRM00874858;CSCRM00857403
* 
* AR40.10.0.0; 0     28.10.2013 KHS4KOR
*   CSCRM00580079	[ComStd]Provide function-reference of BSW-diagnostics to 
*   support DSM calibration approach (SHIFTVIEW)
*   CSCRM00580078	[ComStd]Provide function-reference of BSW-diagnostics to 
*   support DSM MULTICORE concept (call-context)
*   CSCRM00582038	[CanNm AR40] Provide a MemMap header for each COMP (AR4.0.x) 
*   with default configuration for TC27/JDP57
*   CSCRM00582138	CUBAS COMStack: Structure padding should be taken care for all
*    comstack Modules for better resource Optimisation
* 
* AR40.7.0.0; 0     25.03.2013 KHS4KOR
*   CSCRM00503699 [ComStd 4.0] Doxygen based API documentation.
*   CSCRM00513873 [ComStd] : provide comstd bug fix for freecubas team in 
*   AR40.7.0.0 package.
*   CSCRM00489805 All SchM_xxx files should have a possibility to distinguish 
*   between different resources
*   CSCRM00513158 [CanNm40] Fix integration issues
*   CSCRM00499233 [NM40] Change certain validation ERROR to WARNING
* 
* AR40.6.0.0; 0     26.12.2012 KNA1COB
*   for AWB 1.6.0 templates are updated.
*   Comments updated in all files.
* 
* AR40.4.0.0; 1     25.06.2012 KNA1COB
*   CSCRM00403933	[CANNM4.0] P10 Version check
*   CSCRM00403934	[CANNM4.0] P11 CanNm_GetVersionInfo
*   CSCRM00403936	[CANNM4.0] P3 ChannelID harmonization
*   CSCRM00403939	[CANNM4.0] P4 CanNm_NetworkRelease
*   CSCRM00403940	[CANNM4.0] P5 CanNmTxConfirmationPduId
*   CSCRM00403942	[CANNM4.0] P6 Intramodule validations
*   CSCRM00403944	[CANNM4.0] P7 DEM
*   CSCRM00403945	[CANNM4.0] P8 DET
*   CSCRM00403946	[CANNM4.0] P9 RemoteSleepIndication
*   
*   
*   
*   CSCRM00417080	[ComStd]EcuC-ParamDef change of path
*   CSCRM00404517	[BSW4.0] Comstack-Monitorings must report "Good-Condition" 
*   towards DEM
* 
* AR40.4.0.0; 0     31.05.2012 KNA1COB
*   AR40.4.0.0 release
* 
* AR40.3.0.0; 1     07.03.2012 KNA1COB
*   AR40.3.0.0 release preparation.
*   synchoronizing Git repos and eASEE.
*   Module Header is added for BASD as per Coding Guidelines.
* 
* AR40.3.0.0; 0     05.03.2012 KNA1COB
*   AR40.3.0.0 release preparation.
*   synchoronizing Git repos and eASEE
* 
* AR40.01.00.00; 0     30.09.2011 PDA1COB
*   B_CANNM_AR40.1.0.0 Release
* 
* $
*********************************************************************************************************
</BASDKey>*/
