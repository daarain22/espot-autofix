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
* $Name______:ComM_EcuM_WakeupIndication$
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
/* Compatibility Check */
#if(COMM_AR_RELEASE_MAJOR_VERSION != 4)
        #error COMM.H is not compatible with COMM_ECUM_WAKEUPINDICATION.C
#endif
#if(COMM_AR_RELEASE_MINOR_VERSION != 0)
        #error COMM.H is not compatible with COMM_ECUM_WAKEUPINDICATION.C
#endif
#if(COMM_AR_RELEASE_REVISION_VERSION != 2)
        #error COMM.H is not compatible with COMM_ECUM_WAKEUPINDICATION.C
#endif

/* FC_VariationPoint_END */
/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

#define COMM_START_SEC_CODE
#include "ComM_Cfg_MemMap.h"

/*******************************************************************************
 * Function name    : ComM_EcuM_WakeUpIndication
 * Syntax           : void ComM_EcuM_WakeUpIndication( NetworkHandleType Channel )
 * Description      : Notification of a wake up on the corresponding channel.
 * Parameters       : Channel
 * Return value     : void
 ******************************************************************************/
FUNC (void,COMM_CODE)ComM_EcuM_WakeUpIndication
                                            (
                                            VAR(NetworkHandleType,AUTOMATIC)Channel
                                            )
{

    /* Local variables declaration */
    P2VAR(ComM_ChannelVarType, AUTOMATIC, COMM_APPL_DATA) channelRamPtr_ps;

    #if (COMM_SYNCHRONOUS_WAKE_UP == STD_ON )
    #if COMM_PNC_ENABLED != STD_OFF

    P2VAR(ComM_PncRamStructType, AUTOMATIC, COMM_APPL_DATA) pncRamPtr_ps;

    #endif
    VAR(uint8,AUTOMATIC) loopCtr_u8;
    #endif /* COMM_SYNCHRONOUS_WAKE_UP */


    /*****************************************DET START************************************************/
    #if (COMM_DEV_ERROR_DETECT == STD_ON)
    /* Check if ComM is initialized */
    if (ComM_GlobalStruct.ComM_InitStatus != COMM_INIT)
    {
        /* Report DET with ComM not initialized*/

        Det_ReportError(COMM_MODULE_ID,COMM_INSTANCE_ID,COMM_ECUM_WAKEUP_INDICATION,COMM_E_NOT_INITED);
        return;
    }
    /* Check if the channel is present in the configured channels */
    if (Channel >= COMM_NO_OF_CHANNELS)
    {
        /* Report DET if the channel is not valid*/

        Det_ReportError(COMM_MODULE_ID,COMM_INSTANCE_ID,COMM_ECUM_WAKEUP_INDICATION,COMM_E_WRONG_PARAMETERS);
        return;
    }
    #endif
    /*********************************************DET END************************************************/

    /* If COMM_SYNCHRONOUS_WAKE_UP is enabled,
    change state of all channels to Wait For RunMode State */
    #if (COMM_SYNCHRONOUS_WAKE_UP == STD_ON )

    /*  As synchronous wake up is enabled, all channels needs to be waken up*/
    /*  Wake up detected on a particular channel should wake up all channels */

    SchM_Enter_ComM_ChannelNoNest();

    for (loopCtr_u8 = C_ZERO; loopCtr_u8 < COMM_NO_OF_CHANNELS ;loopCtr_u8++)
    {
        channelRamPtr_ps = &ComM_ChannelStruct[loopCtr_u8];
    	
        if(channelRamPtr_ps->ChannelMode_u8 == COMM_NO_COMMUNICATION)
        {
    	    COMM_SET_BIT((channelRamPtr_ps -> PassiveRequestState_u8),(0x01));
        }

    }
    SchM_Exit_ComM_ChannelNoNest();

	#if (COMM_PNC_ENABLED != STD_OFF)

    SchM_Enter_ComM_PNC1NoNest();

    for (loopCtr_u8 = C_ZERO; loopCtr_u8 < COMM_NO_OF_PNCS ;loopCtr_u8++)
    {
        pncRamPtr_ps = &ComM_PncRamStruct[loopCtr_u8];

        if(pncRamPtr_ps->PncState_e == PNC_NO_COMMUNICATION)
        {
            pncRamPtr_ps->WakeUpStatus_b = TRUE;
        }
    }
    SchM_Exit_ComM_PNC1NoNest();

    #endif

    #else  /* COMM_SYNCHRONOUS_WAKE_UP disabled */
	
    /* Wake up only the requested channel */
    channelRamPtr_ps = &ComM_ChannelStruct[Channel];

    SchM_Enter_ComM_ChannelNoNest();
    /* Wake up indication is processed only in COMM_NO_COMMUNICATION mode, in other modes it is ignored */
    if(channelRamPtr_ps->ChannelMode_u8 == COMM_NO_COMMUNICATION)
    {

        COMM_SET_BIT((channelRamPtr_ps ->PassiveRequestState_u8 ),(0x01));

    }
    SchM_Exit_ComM_ChannelNoNest();

    #endif  /* COMM_SYNCHRONOUS_WAKE_UP disabled */
	
	#if ((COMM_DEV_ERROR_DETECT == STD_OFF) && (COMM_SYNCHRONOUS_WAKE_UP == STD_ON))
    (void)(Channel);
	#endif
	
    /* MISRA RULE 82 VIOLATION: As per the requirement for reporting DET error.  */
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
* AR40.10.0.0; 1     25.11.2013 KHS4KOR
*   CSCRM00591986	[ComM 4.0] ComM requested mode should be ignored if the ComM 
*   is already in the desired state and it should not overwrite the new Nm 
*   request
*   CSCRM00588833	[CUBAS] Change of AR-Package path in references within ARXML 
*   files
*   CSCRM00599905	[ComM40]Introduce module specific memmap header file
* 
* $
*********************************************************************************************************
</BASDKey>*/
