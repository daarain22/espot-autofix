/* BASDKey_start */
/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************/
/* BASDKey_end */
/* Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\Dcm$
 * $Class_____:C_TPL$
 * $Name______:DcmAppl_Dcm_CheckUsedCore$
 * $Variant___:AR40.10.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

#include "DcmCore_DslDsd_Inf.h"
#include "rba_BswSrv.h"
/*TESTCODE-START
#include "DcmTest.h"
TESTCODE-END*/
#if ((DCM_CFG_DET_SUPPORT_ENABLED != DCM_CFG_OFF) && (DCM_COOPERATIVE_SCHEDULER != DCM_CFG_OFF))
/**
 * @ingroup DCM_TPL
 * DcmAppl_Dcm_CheckUsedCore():
 * The API returns the current coreID which is obtained by the API rba_BswSrv_GetPhysCore().The API rba_BswSrv_GetPhysCore() supports only IFX and POWERPC architecture .\n
 * In case the project is using another microcontroller, they shall modify the API DcmAppl_Dcm_CheckUsedCore() accordingly.Projects can use GetCoreID() from Os.h instead of rba_BswSrv_GetPhysCore().
 * The function GetCoreID() is available on all Autosar MultiCore systems but not on single core systems. So, it has to be encapsulated.
 *
 *
 * @param[in] None \n
 * @retval    Uint32:Current core Id will be returned \n
 *
 *
 */

FUNC(uint32, DCM_APPL_CODE) DcmAppl_Dcm_CheckUsedCore(void)
{
   VAR(uint32,AUTOMATIC) Core_u32;
#ifdef CPU_SINGLECORE

   Core_u32=0;
  /*TESTCODE-START
      Core_u32 = DcmTest_Dcm_GetUsedCoreID();
  TESTCODE-END*/
   return( Core_u32);
#else
  Core_u32 = rba_BswSrv_GetPhysCore();
  return(Core_u32);
#endif
}

#endif

