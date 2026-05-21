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
* $Name______:ComM_BusSM_ModeIndication$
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
#include "EcuM.h"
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
        #error COMM.H is not compatible with COMM_BUSSM_MODEINDICATION.C
#endif
#if(COMM_AR_RELEASE_MINOR_VERSION != 0)
        #error COMM.H is not compatible with COMM_BUSSM_MODEINDICATION.C
#endif
#if(COMM_AR_RELEASE_REVISION_VERSION != 2)
        #error COMM.H is not compatible with COMM_BUSSM_MODEINDICATION.C
#endif
/* FC_VariationPoint_END */



/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
#define COMM_START_SEC_CODE
#include "ComM_Cfg_MemMap.h"

/* ComM_BusSM_ModeIndication */
/*******************************************************************************
 * Function name    : ComM_BusSM_ModeIndication
 * Syntax           : void ComM_BusSM_ModeIndication
 *                    (
 *                      NetworkHandleType Channel, ComM_ModeType* ComMode
 *                      )
 * Description      : Indication of the actual bus mode by the corresponding Bus State Manager.
 * Parameters       : Channel
 *                    ComMode
 * Return value     : void
 ******************************************************************************/

/* [MISRA2004-16.7: Violated since SWS gives function definition in the given way] */
/* MISRA RULE 81 VIOLATION: Violated since SWS gives function definition in the given way */

FUNC(void,COMM_CODE) ComM_BusSM_ModeIndication
                                        (
                                        VAR(NetworkHandleType,AUTOMATIC ) Channel ,
                                        P2VAR(ComM_ModeType,AUTOMATIC,COMM_APPL_DATA) ComMode
                                        )
{
    /* Local Variables Declaration */

    /**********************************************DET CHECKS STARTS HERE*********************************/
    #if (COMM_DEV_ERROR_DETECT == STD_ON)
    /* DET check for communication manager initialization */
    /* Check if ComManager is initialized */
    if (ComM_GlobalStruct.ComM_InitStatus != COMM_INIT)
    {
        /* Report DET with ComM not initialized*/
        Det_ReportError(COMM_MODULE_ID,COMM_INSTANCE_ID,COMM_BUSSM_MODEINDICATION,COMM_E_NOT_INITED);
        return;
    }
    /* DET check for pointer passed to be a NULL pointer */
    if (ComMode == NULL_PTR)
    {
        /* Report DET with NULL parameter*/
        Det_ReportError(COMM_MODULE_ID,COMM_INSTANCE_ID,COMM_BUSSM_MODEINDICATION,COMM_E_WRONG_PARAMETERS);
        return;
    }
    /* Check if the channel is present in the configured channels */
    if (Channel >= COMM_NO_OF_CHANNELS)
    {
        /* Report DET with Invalid channel parameter*/

        Det_ReportError(COMM_MODULE_ID,COMM_INSTANCE_ID,COMM_BUSSM_MODEINDICATION,COMM_E_WRONG_PARAMETERS);
        return;
    }
    #endif
    /*****************************************DET ENDS HERE*************************************************/

    /* MISRA RULE 82 VIOLATION: More than one return path required because of DET check */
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
* AR40.17.0.0; 0     08.04.2015 BSH4KOR
*   CSCRM00824220;CSCRM00788949;CSCRM00835835;CSCRM00797954;CSCRM00823949;CSCRM0
*   0774569;CSCRM00797886;CSCRM00813329;CSCRM00793370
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
* AR40.10.0.0; 2     26.12.2013 KHS4KOR
*   CSCRM00610318	[ComStd] Remove classification rules from CLF files
*   CSCRM00610949	[ComStd] Double registration of <comp>_Cfg_BSWMD.arxml files
*   CSCRM00594518	[ComM]Update and extend content of _fs.XML documentation of 
*   ComStd components
*   CSCRM00591984	[ComM 4.0] ComM should set the value 1 for the bit 
*   representing PNC which is been requested but not for all PNCs of the channel
*   CSCRM00600642	[ComM] Multi-Core Support
* 
* $
*********************************************************************************************************
</BASDKey>*/
