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
* $Name______:DcmAppl_Init$
* $Variant___:AR40.7.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmCore_Main_Inf.h"
 /*TESTCODE-START
#include "DcmTest.h"
TESTCODE-END*/

#if (DCM_CFG_POSTBUILD_SUPPORT != DCM_CFG_OFF )	
 /* Product lines/Customer Teams shall take responsibility to define their required ConfigSet here until BCT supports Post Build - Start */
#define DCM_START_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
static CONST(Dcm_ConfigType,DCM_INTERN_CONST) Dcm_ConfigType_DataSetName1 = { 0 };
static CONST(Dcm_ConfigType,DCM_INTERN_CONST) Dcm_ConfigType_DataSetName2 = { 1 };
static CONST(Dcm_ConfigType,DCM_INTERN_CONST) Dcm_ConfigType_DataSetName3 = { 2 };
static CONST(Dcm_ConfigType,DCM_INTERN_CONST) Dcm_ConfigType_DataSetName4 = { 3 };
static CONST(Dcm_ConfigType,DCM_INTERN_CONST) Dcm_ConfigType_DataSetName5 = { 4 };
static CONST(Dcm_ConfigType,DCM_INTERN_CONST) Dcm_ConfigType_DataSetName6 = { 5 };
static CONST(Dcm_ConfigType,DCM_INTERN_CONST) Dcm_ConfigType_DataSetName7 = { 6 };
static CONST(Dcm_ConfigType,DCM_INTERN_CONST) Dcm_ConfigType_DataSetName8 = { 7 };
#define DCM_STOP_SEC_CONST_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/**
 * @ingroup DCM_TPL
 * DcmAppl_Init :
 *  This fucntion will be called before Dcm_Init() function and it is the responsibility of the 
 *  customer / production team to initialize the Dcm_ActiveConfigSet_Ptr with the Dcm configuration
 *  set which is of interest to them, if this pointer is a null pointer a default Dcm configuration set
 *  will be chosen, with the current implementation it is Dcm_ConfigType_dataSetName1.
 * 
 * @param      None      
 *
 * @retval     None
 *
 */
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
FUNC(void,DCM_APPL_CODE) DcmAppl_Init (void)
{
    /* Initialize the configuration pointer with the necessary DcmConfigSet
       as shown below which is for the first DCM configuration set which 
       holds an ConfigSetId of 0*/
	
	/*TESTCODE-START
	DcmTest_DcmAppl_Init();
	TESTCODE-END*/
	/* Dcm_ActiveConfigSet_Ptr = &Dcm_ConfigType_DataSetName1;*/ 

    return;
}
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif

