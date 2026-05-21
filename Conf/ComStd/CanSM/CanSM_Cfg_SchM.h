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
* $Variant___:AR40.10.0.0$Revision__:
**********************************************************************************************************************
</BASDKey>*/


#ifndef CANSM_CFG_SCHM_H
#define CANSM_CFG_SCHM_H

#include "SchM.h"
/*This header file should be included if locks from "rba_srv" module needs to be invoked */
#include "rba_BswSrv.h"

extern rba_BswSrv_Lock_to CanSM_Lock_st;

/* If the RTE code generation is Involved please include the below file */
//#include "SchM_CanSM.h"

/* The integrator shall implement the particular services SchM_Enter and SchM_Exit */

/* Since there is currently only one resource used, there is no need to consider the resource name */

LOCAL_INLINE FUNC(void, CANSM_CODE) SchM_Enter_CanSM_BOR_Nw_ModesNoNest(void);
LOCAL_INLINE FUNC(void, CANSM_CODE) SchM_Exit_CanSM_BOR_Nw_ModesNoNest(void);

LOCAL_INLINE FUNC(void, CANSM_CODE) SchM_Enter_CanSM_BaudModesNoNest(void);
LOCAL_INLINE FUNC(void, CANSM_CODE) SchM_Exit_CanSM_BaudModesNoNest(void);

LOCAL_INLINE FUNC(void, CANSM_CODE) SchM_Enter_CanSM_GetMutexNoNest(void);
LOCAL_INLINE FUNC(void, CANSM_CODE) SchM_Exit_CanSM_GetMutexNoNest(void);


LOCAL_INLINE FUNC(void, CANSM_CODE) SchM_Enter_CanSM_BOR_Nw_ModesNoNest(void)
{
	/* The integrator shall place here the code which would lock the interrupts */
    rba_BswSrv_GetLockNonest(&CanSM_Lock_st);
}

LOCAL_INLINE FUNC(void, CANSM_CODE) SchM_Exit_CanSM_BOR_Nw_ModesNoNest(void)
{
	/* The integrator shall place here the code which would unlock the interrupts */
    rba_BswSrv_ReleaseLockNonest(&CanSM_Lock_st);
}


LOCAL_INLINE FUNC(void, CANSM_CODE) SchM_Enter_CanSM_BaudModesNoNest(void)
{
	/* The integrator shall place here the code which would lock the interrupts */
    rba_BswSrv_GetLockNonest(&CanSM_Lock_st);
}

LOCAL_INLINE FUNC(void, CANSM_CODE) SchM_Exit_CanSM_BaudModesNoNest(void)
{
	/* The integrator shall place here the code which would unlock the interrupts */
    rba_BswSrv_ReleaseLockNonest(&CanSM_Lock_st);
}


LOCAL_INLINE FUNC(void, CANSM_CODE) SchM_Enter_CanSM_GetMutexNoNest(void)
{
	/* The integrator shall place here the code which would lock the interrupts */
    rba_BswSrv_GetLockNonest(&CanSM_Lock_st);
}

LOCAL_INLINE FUNC(void, CANSM_CODE) SchM_Exit_CanSM_GetMutexNoNest(void)
{
	/* The integrator shall place here the code which would unlock the interrupts */
    rba_BswSrv_ReleaseLockNonest(&CanSM_Lock_st);
}

#endif /* _CANSM_CFG_SCHM_H */


/*<BASDKey>
*********************************************************************************************************
* $History___:
*
* AR40.10.0.0; 0     26.12.2013 KHS4KOR
*   CSCRM00610318	[ComStd] Remove classification rules from CLF files
*   CSCRM00610949	[ComStd] Double registration of <comp>_Cfg_BSWMD.arxml files
*   CSCRM00601712	[CanSM] Multi-Core Support
*   CSCRM00611681	[CanSM][AR40]Change MemMap tags from __SPRAM to __DEFAULT
*   CSCRM00596294	[CanSM]Update and extend content of _fs.XML documentation of
*   ComStd components
*   CSCRM00607494	[ComStd] Update the oaw forwarding scripts as per the latest
*   understanding
*
* AR40.7.0.0; 1     25.03.2013 KHS4KOR
*   CSCRM00503699 [ComStd 4.0] Doxygen based API documentation.
*   CSCRM00513873 [ComStd] : provide comstd bug fix for freecubas team in
*   AR40.7.0.0 package.
*   CSCRM00506380 [CanSM4.0]Support of BswM
*   CSCRM00505900 [CanSM4.0]Implementation of left out DET checks
*   CSCRM00492399 [ComStd AR40]Update OAW scripts due to discontinuation of
*   CUBEC compatiblity support
*   CSCRM00510601 [CanSMAR40] All SchM_xxx files should have a possibility to
*   distinguish between different resources
*
* AR40.7.0.0; 0     01.03.2013 BIJ4KOR
*
*
* $
*********************************************************************************************************
</BASDKey>*/
