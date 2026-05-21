/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:BASD$Namespace_:
* $Class_____:H_TPL$Name______:
* $Variant___:AR40.15.2.0$Revision__:
**********************************************************************************************************************
</BASDKey>*/


#ifndef COMM_CFG_SCHM_H
#define COMM_CFG_SCHM_H

#include "SchM.h"
/*This header file should be included if locks from "rba_srv" module needs to be invoked */
#include "rba_BswSrv.h"

extern rba_BswSrv_Lock_to ComM_Lock_st;

/* If the RTE code generation is Involved please include the below file */
//#include "SchM_ComM.h"

/* The integrator shall implement the particular services SchM_Enter and SchM_Exit */

/* Since there is currently only one resource used, there is no need to consider the resource name */

LOCAL_INLINE FUNC(void, COMM_CODE) SchM_Enter_ComM_UserNoNest(void);
LOCAL_INLINE FUNC(void, COMM_CODE) SchM_Exit_ComM_UserNoNest(void);

LOCAL_INLINE FUNC(void, COMM_CODE) SchM_Enter_ComM_ChannelNoNest(void);
LOCAL_INLINE FUNC(void, COMM_CODE) SchM_Exit_ComM_ChannelNoNest(void);

LOCAL_INLINE FUNC(void, COMM_CODE) SchM_Enter_ComM_EIRANoNest(void);
LOCAL_INLINE FUNC(void, COMM_CODE) SchM_Exit_ComM_EIRANoNest(void);
LOCAL_INLINE FUNC(void, COMM_CODE) SchM_Enter_ComM_ERANoNest(void);
LOCAL_INLINE FUNC(void, COMM_CODE) SchM_Exit_ComM_ERANoNest(void);
LOCAL_INLINE FUNC(void, COMM_CODE) SchM_Enter_ComM_PNCNoNest(void);
LOCAL_INLINE FUNC(void, COMM_CODE) SchM_Exit_ComM_PNCNoNest(void);

LOCAL_INLINE FUNC(void, COMM_CODE) SchM_Enter_ComM_PNC1NoNest(void);
LOCAL_INLINE FUNC(void, COMM_CODE) SchM_Exit_ComM_PNC1NoNest(void);
LOCAL_INLINE FUNC(void, COMM_CODE) SchM_Enter_ComM_PNCNoNest(void)
{

    /* The integrator shall place here the code which would lock the interrupts */
    rba_BswSrv_GetLockNonest(&ComM_Lock_st);
}

LOCAL_INLINE FUNC(void, COMM_CODE) SchM_Exit_ComM_PNCNoNest(void)
{
    rba_BswSrv_ReleaseLockNonest(&ComM_Lock_st);
}

LOCAL_INLINE FUNC(void, COMM_CODE) SchM_Enter_ComM_EIRANoNest(void)
{
    rba_BswSrv_GetLockNonest(&ComM_Lock_st);
}
LOCAL_INLINE FUNC(void, COMM_CODE) SchM_Exit_ComM_EIRANoNest(void)
{
    rba_BswSrv_ReleaseLockNonest(&ComM_Lock_st);
}
    /* The integrator shall place here the code which would unlock the interrupts */
LOCAL_INLINE FUNC(void, COMM_CODE) SchM_Enter_ComM_ERANoNest(void)
{
    rba_BswSrv_GetLockNonest(&ComM_Lock_st);
}

LOCAL_INLINE FUNC(void, COMM_CODE) SchM_Exit_ComM_ERANoNest(void)
{
    rba_BswSrv_ReleaseLockNonest(&ComM_Lock_st);
}
LOCAL_INLINE FUNC(void, COMM_CODE) SchM_Enter_ComM_PNC1NoNest(void)
{
    rba_BswSrv_GetLockNonest(&ComM_Lock_st);
}
LOCAL_INLINE FUNC(void, COMM_CODE) SchM_Exit_ComM_PNC1NoNest(void)
{
    rba_BswSrv_ReleaseLockNonest(&ComM_Lock_st);
}
LOCAL_INLINE FUNC(void, COMM_CODE) SchM_Enter_ComM_UserNoNest(void)
{

    /* The integrator shall place here the code which would lock the interrupts */
    rba_BswSrv_GetLockNonest(&ComM_Lock_st);
}

LOCAL_INLINE FUNC(void, COMM_CODE) SchM_Exit_ComM_UserNoNest(void)
{

    /* The integrator shall place here the code which would unlock the interrupts */
    rba_BswSrv_ReleaseLockNonest(&ComM_Lock_st);
}

LOCAL_INLINE FUNC(void, COMM_CODE) SchM_Enter_ComM_ChannelNoNest(void)
{

    /* The integrator shall place here the code which would lock the interrupts */
    rba_BswSrv_GetLockNonest(&ComM_Lock_st);
}

LOCAL_INLINE FUNC(void, COMM_CODE) SchM_Exit_ComM_ChannelNoNest(void)
{

    /* The integrator shall place here the code which would unlock the interrupts */
    rba_BswSrv_ReleaseLockNonest(&ComM_Lock_st);
}

LOCAL_INLINE FUNC(void, COMM_CODE) SchM_Enter_ComM_LimitationNoNest(void)
{
  /* This lock is to protect, inhibition related parameters:
     This lock protects the following resources:
     ComM_ChannelVarType[].InhibitionReqStatus_u8
     ComM_PncRamStructType[].WakeUpInhibitionCtr_u16
     ComM_PncRamStructType[].LimitToNoComCtr_u16
     ComM_UserVarType[].LimitToNoComCtr_u16
     ComM_UserVarType[].WakeUpInhibitionCtr_u16

     Enable this lock if
     Either of ComMModeLimitationEnabled or ComMWakeupInhibitionEnabled is configured as TRUE and
     If the api's ComM_LimitChannelToNoComMode(), ComM_LimitECUToNoComMode() and ComM_PreventWakeUp()
     can interrupt each other or themselves.
     */
}
LOCAL_INLINE FUNC(void, COMM_CODE) SchM_Exit_ComM_LimitationNoNest(void)
{
}
LOCAL_INLINE FUNC(void, COMM_CODE) SchM_Enter_ComM_Channel(void)
{
    /* This lock is to protect channel mode counters for users.
     * Following resources are protected by this lock:
     * userRamPtr_ps->numChannelsInNoCom_u8
     * userRamPtr_ps->numChannelsInFullCom_u8
     * userRamPtr_ps->numChannelsInSilentCom_u8
     *
     *
     * Enable this lock if
     * 1. Channel main functions can interrupt each other and
     * 2. If there are common users accross channels
     *
     * Configure this lock as Common lock if,
     * 1. ComMRteEnabled is configured as True and
     * 2. Sender receiver interface ComM_CurrentMode is used
     *
     * otherwise
     *
     * This lock can be configured as a NoNest lock
     */
}
LOCAL_INLINE FUNC(void, COMM_CODE) SchM_Exit_ComM_Channel(void)
{
}

#endif /* _COMM_CFG_SCHM_H */


/*<BASDKey>
*********************************************************************************************************
* $History___:
*
* AR40.15.2.0; 0     02.12.2014 BSH4KOR
*   CSCRM00676737   [ComM] Support NmVariant=PASSIVE
*   CSCRM00719790   [ComStd Ar40] xxxSm shall not call ComM_BusSM_ModeIndication
*   during init.
*   CSCRM00708619   [ComM 40] : Redesign of channel state machine
*   CSCRM00733715   [ComM 40] : Redesign of channel state machine
*
* AR40.14.0.0; 0     01.07.2014 KHS4KOR
*   CSCRM00668774   [ComM AR40]Update OAW scripts to generate correct
*   configuration within BSWMD file for calibration and measurement data in A2L
*   CSCRM00670185   [ComM AR40] Api ComM_LimitChannelToNoComMode never returns
*   E_OK
*   CSCRM00682238   [ComStd][ComM] EIRA call back to be made optional
*   CSCRM00687761   [ComM 40]: Static BSWMD file should be provided in tools
*   folder instead of as template
*   CSCRM00672759   [ComStd]EcuCValues of ComStd development project shall be use
*   the correct structure according the Coding Guidelines
*   CSCRM00641079   [ComStd 4.0]: Compatibility check for Multiple configurations
*   in ESB1 project
*   CSCRM00679941   [ComSrv] activation of PlausibilityCheck "BCT Error"
*   CSCRM00679939   [ComSrv] CDG-SMT identification in BAMF
*   CSCRM00679943   [ComSrv Ar40] ARXML files must using the correct encoding.
*   CSCRM00673977   Integration of COMASSO contributed sources(Q2'2014) - having
*   Hex neutral changes to upcoming CUBAS release_2014.7
*   CSCRM00684184   EcuCValues change short names according to CodingGuidelines
*
* AR40.10.0.0; 0     26.12.2013 KHS4KOR
*   CSCRM00610318   [ComStd] Remove classification rules from CLF files
*   CSCRM00610949   [ComStd] Double registration of <comp>_Cfg_BSWMD.arxml files
*   CSCRM00594518   [ComM]Update and extend content of _fs.XML documentation of
*   ComStd components
*   CSCRM00591984   [ComM 4.0] ComM should set the value 1 for the bit
*   representing PNC which is been requested but not for all PNCs of the channel
*   CSCRM00600642   [ComM] Multi-Core Support
*
* AR40.7.0.0; 1     25.03.2013 KHS4KOR
*   CSCRM00503699 [ComStd 4.0] Doxygen based API documentation.
*   CSCRM00513873 [ComStd] : provide comstd bug fix for freecubas team in
*   AR40.7.0.0 package.
*   CSCRM00514078 Fix the defect CSCRM00514007
*   CSCRM00511505 [COMM40] Support multiple EIRA signals for PNC and
*   Implementation of ComM959
*   CSCRM00502731 [COMM40] Support multiple EIRA signals for PNC and
*   Implementation of ComM959
*   CSCRM00492395 [ComStd AR40]Update OAW scripts due to discontinuation of
*   CUBEC compatiblity support
*
* AR40.7.0.0; 0     01.03.2013 BIJ4KOR
*
*
* $
*********************************************************************************************************
</BASDKey>*/
