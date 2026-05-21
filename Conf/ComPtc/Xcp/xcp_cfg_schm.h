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
* $Namespace_:\Comp\Xcp$
* $Class_____:H_TPL$
* $Name______:Xcp_Cfg_SchM$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#ifndef _XCP_CFG_SCHM_H
#define _XCP_CFG_SCHM_H

// ---- Includes --------------------------------------------------------------
#include "common.h"
#include "SchM.h"

/* If the RTE code generation is Involved please include the below file */
//#include "SchM_Xcp.h"

#ifndef XCP_CODE
  #define XCP_CODE
#endif

// The integrator shall implement the particular services SchM_Enter and SchM_Exit.

// Since there is currently only one resource used (XCP_RESOURCE), there is no need to consider the resource name

//TODO: Configure entering exclusive area and replace SCHM_ENTER_DEFAULT() if a non
//      standard handling is required here
LOCAL_INLINE FUNC(void, XCP_CODE) SchM_Enter_Xcp_SendingShort(void);
LOCAL_INLINE FUNC(void, XCP_CODE) SchM_Exit_Xcp_SendingShort(void);
LOCAL_INLINE FUNC(void, XCP_CODE) SchM_Enter_Xcp_SendingLong(void);
LOCAL_INLINE FUNC(void, XCP_CODE) SchM_Exit_Xcp_SendingLong(void);
LOCAL_INLINE FUNC(void, XCP_CODE) SchM_Enter_Xcp_DownloadNoNest(void);
LOCAL_INLINE FUNC(void, XCP_CODE) SchM_Exit_Xcp_DownloadNoNest(void);
LOCAL_INLINE FUNC(void, XCP_CODE) SchM_Enter_Xcp_BufferAccessActiveNoNest(void);
LOCAL_INLINE FUNC(void, XCP_CODE) SchM_Exit_Xcp_BufferAccessActiveNoNest(void);
LOCAL_INLINE FUNC(void, XCP_CODE) SchM_Enter_Xcp_SessionStatusAccessNoNest(void);
LOCAL_INLINE FUNC(void, XCP_CODE) SchM_Exit_Xcp_SessionStatusAccessNoNest(void);
LOCAL_INLINE FUNC(void, XCP_CODE) SchM_Enter_Xcp_EthMainFunc(void);
LOCAL_INLINE FUNC(void, XCP_CODE) SchM_Exit_Xcp_EthMainFunc(void);
LOCAL_INLINE FUNC(void, XCP_CODE) SchM_Enter_Xcp_CanBuffering(void);
LOCAL_INLINE FUNC(void, XCP_CODE) SchM_Exit_Xcp_CanBuffering(void);
LOCAL_INLINE FUNC(void, XCP_CODE) SchM_Enter_Xcp_FrTransmit(void);
LOCAL_INLINE FUNC(void, XCP_CODE) SchM_Exit_Xcp_FrTransmit(void);
LOCAL_INLINE FUNC(void, XCP_CODE) SchM_Enter_Xcp_GetTimestamp(void);
LOCAL_INLINE FUNC(void, XCP_CODE) SchM_Exit_Xcp_GetTimestamp(void);
LOCAL_INLINE FUNC(void, XCP_CODE) SchM_Enter_Xcp_DaqRam(void);
LOCAL_INLINE FUNC(void, XCP_CODE) SchM_Exit_Xcp_DaqRam(void);



LOCAL_INLINE FUNC(void, XCP_CODE) SchM_Enter_Xcp_SendingShort(void)
{
  /* integrator shall place his code for locking/disabling the interrupt */
  /* either fill Xcp_SendingShort OR Xcp_SendingLong */
  /* Xcp_SendingShort is for systems where only very short locks are allowed */

    /*
	   gnd2si:
	   The lock in sending short must be used, if the standard can driver is used.
	   Presently only for jdp devices a special can complex driver is available,
	   therefore in ifx the lock must be placed in sending short
    */

#if (MDG1CPUVENDOR_SC != 2 )
  rba_BswSrv_GetLockCommon();
#endif

}

LOCAL_INLINE FUNC(void, XCP_CODE) SchM_Exit_Xcp_SendingShort(void)
{
  /* integrator shall place his code for unlocking/enabling the interrupt */
  /* either fill Xcp_SendingShort OR Xcp_SendingLong*/
  /* Xcp_SendingShort is for systems where only very short locks are allowed */

  /*
	   gnd2si:
	   The lock in sending short must be used, if the standard can driver is used.
	   Presently only for jdp devices a special can complex driver is available,
	   therefore in ifx the lock must be placed in sending short
   */

#if (MDG1CPUVENDOR_SC != 2 )
  rba_BswSrv_ReleaseLockCommon();
#endif
}

LOCAL_INLINE FUNC(void, XCP_CODE) SchM_Enter_Xcp_SendingLong(void)
{
  /* integrator shall place his code for locking/disabling the interrupt */
  /* either fill Xcp_SendingShort OR Xcp_SendingLong */
  /* Xcp_SendingLong is for systems where longer locks are allowed */

  /*
	   gnd2si:
	   The lock in sending long can only be used with a special can complex driver for xcp.
	   This special driver is currently only available for jdp.
   */

#if (MDG1CPUVENDOR_SC == 2 )
  rba_BswSrv_GetLockCommon();
#endif
}

LOCAL_INLINE FUNC(void, XCP_CODE) SchM_Exit_Xcp_SendingLong(void)
{
  /* integrator shall place his code for unlocking/enabling the interrupt */
  /* either fill Xcp_SendingShort OR Xcp_SendingLong */
  /* Xcp_SendingLong is for systems where longer locks are allowed */

  /*
	   gnd2si:
	   The lock in sending long can only be used with a special can complex driver for xcp.
	   This special driver is currently only available for jdp.
   */

#if (MDG1CPUVENDOR_SC == 2 )
  rba_BswSrv_ReleaseLockCommon();
#endif
}

LOCAL_INLINE FUNC(void, XCP_CODE) SchM_Enter_Xcp_DownloadNoNest(void)
{
  /* integrator shall place his code for locking/disabling the interrupt */
  rba_BswSrv_GetLockCommon();
}

LOCAL_INLINE FUNC(void, XCP_CODE) SchM_Exit_Xcp_DownloadNoNest(void)
{
  /* integrator shall place his code for unlocking/enabling the interrupt */
  rba_BswSrv_ReleaseLockCommon();
}

LOCAL_INLINE FUNC(void, XCP_CODE) SchM_Enter_Xcp_BufferAccessActiveNoNest(void)
{
  /* integrator shall place his code for locking/disabling the interrupt */
  rba_BswSrv_GetLockCommon();
}

LOCAL_INLINE FUNC(void, XCP_CODE) SchM_Exit_Xcp_BufferAccessActiveNoNest(void)
{
  /* integrator shall place his code for unlocking/enabling the interrupt */
  rba_BswSrv_ReleaseLockCommon();
}

LOCAL_INLINE FUNC(void, XCP_CODE) SchM_Enter_Xcp_SessionStatusAccessNoNest(void)
{
  /* This lock is only required if XCP shall be controlled (mainly disabled) using Xcp_SetControlMode.
   * If this is not the case this function may be left empty */
  /* integrator shall place his code for unlocking/enabling the interrupt */
  rba_BswSrv_GetLockCommon();
}

LOCAL_INLINE FUNC(void, XCP_CODE) SchM_Exit_Xcp_SessionStatusAccessNoNest(void)
{
  /* This lock is only required if XCP shall be controlled (mainly disabled) using Xcp_SetControlMode.
   * If this is not the case this function may be left empty */
  /* integrator shall place his code for unlocking/enabling the interrupt */
  rba_BswSrv_ReleaseLockCommon();
}

LOCAL_INLINE FUNC(void, XCP_CODE) SchM_Enter_Xcp_EthMainFunc(void)
{
  /* integrator shall place his code for locking/disabling the interrupt */
  rba_BswSrv_GetLockCommon();
}

LOCAL_INLINE FUNC(void, XCP_CODE) SchM_Exit_Xcp_EthMainFunc(void)
{
  /* integrator shall place his code for unlocking/enabling the interrupt */
  rba_BswSrv_ReleaseLockCommon();
}

LOCAL_INLINE FUNC(void, XCP_CODE) SchM_Enter_Xcp_CanBuffering(void)
{
  /* integrator shall place his code for locking/disabling the interrupt */
  rba_BswSrv_GetLockCommon();
}

LOCAL_INLINE FUNC(void, XCP_CODE) SchM_Exit_Xcp_CanBuffering(void)
{
  /* integrator shall place his code for unlocking/enabling the interrupt */
  rba_BswSrv_ReleaseLockCommon();
}

LOCAL_INLINE FUNC(void, XCP_CODE) SchM_Enter_Xcp_FrTransmit(void)
{
  /* integrator shall place his code for locking/disabling the interrupt */
  rba_BswSrv_GetLockCommon();
}

LOCAL_INLINE FUNC(void, XCP_CODE) SchM_Exit_Xcp_FrTransmit(void)
{
  /* integrator shall place his code for unlocking/enabling the interrupt */
  rba_BswSrv_ReleaseLockCommon();
}

LOCAL_INLINE FUNC(void, XCP_CODE) SchM_Enter_Xcp_GetTimestamp(void)
{
  /* integrator shall place his code for locking/disabling the interrupt */
  rba_BswSrv_GetLockCommon();
}

LOCAL_INLINE FUNC(void, XCP_CODE) SchM_Exit_Xcp_GetTimestamp(void)
{
  /* integrator shall place his code for unlocking/enabling the interrupt */
  rba_BswSrv_ReleaseLockCommon();
}

LOCAL_INLINE FUNC(void, XCP_CODE) SchM_Enter_Xcp_DaqRam(void)
{
  /* integrator shall place his code for locking/disabling the interrupt */
    rba_BswSrv_GetLockCommon();
}

LOCAL_INLINE FUNC(void, XCP_CODE) SchM_Exit_Xcp_DaqRam(void)
{
  /* integrator shall place his code for unlocking/enabling the interrupt */
    rba_BswSrv_ReleaseLockCommon();
}



#endif /* _XCP_CFG_SCHM_H */

// -------- END OF FILE -------------------------------------------------------
/*<BASDKey>
*********************************************************************************************************
* $History___:
*********************************************************************************************************
</BASDKey>*/
