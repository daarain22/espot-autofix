
/*
********************************************************************************************************************** 
*
* COPYRIGHT RESERVED, 2016 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
********************************************************************************************************************** 
*/
 

/*<VersionHead>
 ***************************************************************************************************
 * This Configuration File is generated using versions (automatically filled in) as listed below.
 *
 * $Generator__: Nm/ AR40.18.0.0                Module Package Version
 * $Editor_____: ECU.WorX_2015.1.1                Tool Version
 * $Model______: 2.3.0.4                ECU Parameter Definition Version
 ***************************************************************************************************
 </VersionHead>*/


/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
/* Nm interface main header file */
#include "Nm.h"
/* Nm interface private header file */
#include "Nm_Priv.h"


/*start of declarations*/






#define NM_START_SEC_CODE
#include "Nm_MemMap.h"
static FUNC(Nm_ReturnType, NM_CODE) Nm_DummyRequestBusSynchronization(CONST(NetworkHandleType, AUTOMATIC) nmChannelHandle);

/* MISRA RULE 16.7 VIOLATION: A pointer parameter in a function prototype should be declared as pointer to const if the pointer is not used to modify the addressed object       */
static FUNC(Nm_ReturnType, NM_CODE) Nm_DummyRequestBusSynchronization(CONST(NetworkHandleType, AUTOMATIC) nmChannelHandle)
{
	(void)nmChannelHandle;
    /* [REQ] Return NM_E_NOT_OK without executing any functionality */
    return(NM_E_NOT_OK);

}
#define NM_STOP_SEC_CODE
#include "Nm_MemMap.h"

























#define NM_START_SEC_CONST_UNSPECIFIED
#include "Nm_MemMap.h"
CONST(Nm_ConfigType, NM_CONST) Nm_ConfData_cs[NM_NUMBER_OF_CHANNELS] =
{
    // Channel 0
    {
        0,             // Shutdown delay time
#if (NM_STATE_REPORT_ENABLED != STD_OFF)
        NM_NMS_REPORT_DISABLED,                            // NMS report not used for the channel
#endif
        NM_BUS_TYPE_CAN,     // BusNm Type
        0,                             // Index of the cluster this channel belongs to
        0               // Handle of the ComM channel
    }
};
#define NM_STOP_SEC_CONST_UNSPECIFIED
#include "Nm_MemMap.h"

#define NM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "Nm_MemMap.h"
VAR(Nm_NetworkRamType, NM_VAR) Nm_CoordData_s[NM_NUMBER_OF_CHANNELS];
#define NM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "Nm_MemMap.h"


/* APIs of BusNm */

#define NM_START_SEC_CONST_UNSPECIFIED
#include "Nm_MemMap.h"
CONST(Nm_BusNmApiType, NM_CONST) Nm_BusNmApi[] =
{
    {
        &CanNm_NetworkRelease,
        &CanNm_NetworkRequest,
        &CanNm_PassiveStartUp,
        &Nm_DummyRequestBusSynchronization,
        &CanNm_CheckRemoteSleepIndication,
        &CanNm_DisableCommunication,
        &CanNm_EnableCommunication,
        &CanNm_GetLocalNodeIdentifier,
        &CanNm_GetNodeIdentifier,
        &CanNm_GetPduData,
        &CanNm_GetState,
        &CanNm_GetUserData,
        &CanNm_RepeatMessageRequest,
        &CanNm_SetUserData
    }
};
#define NM_STOP_SEC_CONST_UNSPECIFIED
#include "Nm_MemMap.h"


/* Call-back functions called by Nm, defined by User application */

#define NM_START_SEC_CONST_UNSPECIFIED
#include "Nm_MemMap.h"
CONST(Nm_UserCallbackType, NM_CONST) Nm_UserCallbacks =
{
   /* PduRxIndication */
    NULL_PTR,

    //RemoteSleepCancel
    NULL_PTR,

    //RemoteSleepInd
    NULL_PTR,

    //StateChangeInd
    NULL_PTR

};
#define NM_STOP_SEC_CONST_UNSPECIFIED
#include "Nm_MemMap.h"




