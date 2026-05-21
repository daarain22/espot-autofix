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
* $Namespace_:\Comp\ComM$
* $Class_____:C$
* $Name______:ComM_GetMaxComMode$
* $Variant___:AR40.18.0.1$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "ComM_Priv.h"

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */
/* FC_VariationPoint_START */
#if(COMM_AR_RELEASE_MAJOR_VERSION != 4)
        #error COMM.H is not compatible with COMM_GETMAXCOMMODE.C
#endif
#if(COMM_AR_RELEASE_MINOR_VERSION != 0)
        #error COMM.H is not compatible with COMM_GETMAXCOMMODE.C
#endif
#if(COMM_AR_RELEASE_REVISION_VERSION != 2)
        #error COMM.H is not compatible with COMM_GETMAXCOMMODE.C
#endif
/* FC_VariationPoint_END */

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

#define COMM_START_SEC_CODE
#include "ComM_Cfg_MemMap.h"


/**************************************************************************************
 * Function name    : ComM_GetMaxComMode
 * Syntax           : Std_ReturnType ComM_GetMaxComMode
 *                   (
 *                     ComM_UserHandleType User, ComM_ModeType* ComMode
 *                     )
 * Description      : Function to query the maximum allowed Communication Mode of the corresponding
 *                    user.
 * Parameters       : User -> Handle of the user who requests a mode
 *                    ComMode ->  ComM_ModeType
 * Return value     : E_OK: Successfully returned maximum allowed Communication Mode
 *                    E_NOT_OK: Return of maximum allowed Communication Mode failed
 *                    COMM_E_UNINIT: ComM not initialized
 **************************************************************************************/
FUNC(Std_ReturnType,COMM_CODE) ComM_GetMaxComMode
                                            (
                                            VAR(ComM_UserHandleType, AUTOMATIC) User,
                                            P2VAR(ComM_ModeType, AUTOMATIC, COMM_APPL_DATA) ComMode
                                            )
{
    /* Local variables declaration */

    P2VAR(ComM_UserVarType, AUTOMATIC, COMM_APPL_DATA) userRamPtr_ps;
    
    /******************************************DET STARTS HERE***************************************************/

    /* DET check for ComM initialization */
    #if (COMM_DEV_ERROR_DETECT == STD_ON)

    if (ComM_GlobalStruct.ComM_InitStatus != COMM_INIT)
    {
        /* Report DET with ComM not initialized status*/
        Det_ReportError(COMM_MODULE_ID,COMM_INSTANCE_ID,COMM_GET_MAX_COMMODE_APIID,COMM_E_NOT_INITED);
        return E_NOT_INITIALIZED;
    }
    /* check if pointer used is NULL. If so raise DET and return status as E_NOT_OK */
    if (ComMode == NULL_PTR)
    {
        /* Report DET with NULL parameter*/
        Det_ReportError(COMM_MODULE_ID,COMM_INSTANCE_ID,COMM_GET_MAX_COMMODE_APIID,COMM_E_WRONG_PARAMETERS);
        return E_NOT_OK;
    }

    /* DET check for valid user */
    if (User >= COMM_NO_OF_USERS)
    {
        /* Report DET with Invalid Mode parameter*/
        Det_ReportError(COMM_MODULE_ID,COMM_INSTANCE_ID,COMM_GET_MAX_COMMODE_APIID,COMM_E_WRONG_PARAMETERS);
        return E_NOT_OK;
    }
    #endif

    /******************************************DET ENDS HERE***************************************************/
    
    userRamPtr_ps = &ComM_UserStruct[User];

#if (COMM_INHIBITION_ENABLED)
    if((userRamPtr_ps->WakeUpInhibitionCtr_u16)||(userRamPtr_ps->LimitToNoComCtr_u16))
    {
        *ComMode = COMM_NO_COMMUNICATION;
    }
    else
#endif
    {
    *ComMode = COMM_FULL_COMMUNICATION;
    }

    /* MISRA RULE 82 VIOLATION: As per the requirement for reporting DET error.  */
    return E_OK;
}

#define COMM_STOP_SEC_CODE
#include "ComM_Cfg_MemMap.h"

/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.18.0.1; 0     11.09.2015 BSH4KOR
*   CSCRM00707993	[ComM 40] :Bus wake up inhibition
* 
* AR40.18.0.0; 0     01.07.2015 BSH4KOR
*   CSCRM00782239;CSCRM00881938;CSCRM00882013;CSCRM00893937;CSCRM00894654;CSCRM0
*   0770429;CSCRM00902183;CSCRM00938201
* 
* AR40.17.2.0; 0     15.06.2015 BSH4KOR
*   CSCRM00783223;CSCRM00878615;CSCRM00874884;CSCRM00880573
* 
* AR40.17.1.0; 0     15.05.2015 BSH4KOR
*   CSCRM00874858;CSCRM00857403
* 
* AR40.16.2.0; 0     13.03.2015 BSH4KOR
*   CSCRM00707991	[ComM 4.0] Pnc issue
*   CSCRM00754309	[ComM 4.0] PN Statemachine redesign
*   CSCRM00788987	[ComStd] [ComM] Porting of all the changes from AR40.16.0.1 to
*    AR40.16.2.0
*   CSCRM00782942	[COM - COMM 40] serialization after preperae action
* 
* AR40.16.0.0; 0     07.01.2015 KHS4KOR
*   CSCRM00757346	[CUBAS][iSolar] incomplete AR Schema name
*   CSCRM00755048	[ComStd]AEEE-Pro 2014.2.0 tool compatibility changes required 
*   in ComStd modules
*   CSCRM00758948	[ComStd]: Data output declaration in BAMF
*   CSCRM00765626	[ComM 40] : ComM redesign review points
*   CSCRM00723808	[ComStd]NISSAN XHk2: VC: CAN bus off detection
* 
* AR40.15.2.0; 0     02.12.2014 BSH4KOR
*   CSCRM00676737	[ComM] Support NmVariant=PASSIVE
*   CSCRM00719790	[ComStd Ar40] xxxSm shall not call ComM_BusSM_ModeIndication 
*   during init.
*   CSCRM00708619	[ComM 40] : Redesign of channel state machine
*   CSCRM00733715	[ComM 40] : Redesign of channel state machine
* 
* AR40.14.2.0; 0     15.09.2014 BSH4KOR
*   CSCRM00707828	[ComM4.0] Code Generation problem due to error in 
*   ComM_BswMD_EcucValues.arxml
*   CSCRM00696368	[ComM40]: Communication limitation feature has to be disabled
* 
* AR40.14.0.0; 0     01.07.2014 KHS4KOR
*   CSCRM00668774	[ComM AR40]Update OAW scripts to generate correct 
*   configuration within BSWMD file for calibration and measurement data in A2L
*   CSCRM00670185	[ComM AR40] Api ComM_LimitChannelToNoComMode never returns 
*   E_OK
*   CSCRM00682238	[ComStd][ComM] EIRA call back to be made optional
*   CSCRM00687761	[ComM 40]: Static BSWMD file should be provided in tools 
*   folder instead of as template
*   CSCRM00672759	[ComStd]EcuCValues of ComStd development project shall be use 
*   the correct structure according the Coding Guidelines
*   CSCRM00641079	[ComStd 4.0]: Compatibility check for Multiple configurations 
*   in ESB1 project
*   CSCRM00679941	[ComSrv] activation of PlausibilityCheck "BCT Error"
*   CSCRM00679939	[ComSrv] CDG-SMT identification in BAMF
*   CSCRM00679943	[ComSrv Ar40] ARXML files must using the correct encoding.
*   CSCRM00673977	Integration of COMASSO contributed sources(Q2'2014) - having 
*   Hex neutral changes to upcoming CUBAS release_2014.7
*   CSCRM00684184	EcuCValues change short names according to CodingGuidelines
* 
* AR40.11.0.0; 0     28.03.2014 BSH4KOR
*   CSCRM00645779	[Bugfix][ComM4.0]Release of Critical Sections in ComM has to 
*   be revisited
*   CSCRM00645796	[ComM4.0]:ComM_generator.aow file has to be updated for Code 
*   generation in Japanese PC
*   CSCRM00646062	[ComStd]Correct the wrong forwarding value to 
*   demRbEventChangedOutsideOfRunningOS per Dem paramdef
*   CSCRM00648467	[ComStd 4.0] Prepare Integration stand for March baseline.
*   CSCRM00648369	[ComStd] Fix the problem in oaw forwarding script when Dem 
*   module paramdef is not present.
* 
* $
*********************************************************************************************************
</BASDKey>*/
