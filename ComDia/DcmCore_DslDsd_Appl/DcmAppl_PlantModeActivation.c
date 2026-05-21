/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\Dcm$
* $Class_____:C_TPL$
* $Name______:DcmAppl_PlantModeActivation$
* $Variant___:AR40.7.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
 */

#include "DcmDspUds_PlantModeActivation_Inf.h"
#include "DcmAppl.h"
/*TESTCODE-START
#include "DcmTest.h"
TESTCODE-END*/
#if (DCM_CFG_DSP_PLANTMODEACTIVATION_ENABLED != DCM_CFG_OFF)

/**
 * @ingroup DCM_TPL
 * DcmAppl_PlantModeActivation : This API used to inform other SW components that DCM is in plant mode or existed plant mode.\n
 *
 * @param[in]   stActive_b   indicated if PlantModeActivation is active/not active
 * @param[out]  none
 *
 * @retval      void       
 * 
 */

#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
FUNC(void,DCM_APPL_CODE) DcmAppl_PlantModeActivation(VAR(boolean,AUTOMATIC) stActive_b)
{
	(void)stActive_b;
	
	/*TESTCODE-START
	DcmTest_DcmAppl_PlantModeActivation(stActive_b);
	TESTCODE-END*/
}
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif
