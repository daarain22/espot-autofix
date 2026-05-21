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
* $Name______:DcmAppl_DcmUpdateRxTable$
* $Variant___:AR40.7.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmCore_DslDsd_Inf.h"
/*TESTCODE-START
#include "DcmTest.h"
TESTCODE-END*/
/**
 * @ingroup DCM_TPL
 * DcmAppl_DcmUpdateRxTable:This API is called by Dcm_Init function during power on,so that the application can switch the rx table(assign rx table to Dcm_Dsld_rxtable_pca),
 *  if they want, based on the ecu type(master/slave).
 *  
 *  
 *
 *  @param[in]	       None
 *
 *  @param[out]	       None
 *
 *  @retval            None
 */
 #define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
FUNC(void,DCM_APPL_CODE) DcmAppl_DcmUpdateRxTable (void)
{
    /* User can switch the rx table, if they want, based on the ecu type(master/slave). */
    /* If the rx table is not switched by the application, it will take the rx table
     *  from the configuration*/
     /* Dummy code
	 if ( ECU_IS_MASTER )
	{
		//Retain the generated configuration structure
		Dcm_Dsld_rxtable_pca = Dcm_Dsld_Conf_cs.ptr_rxtable_pca;
	}
	else
	{
		// Use a new configuration structure
		Dcm_Dsld_rxtable_pca = Dcm_Dsld_rx_table_slave_acu8;
	}*/
	/*TESTCODE-START
	DcmTest_DcmAppl_DcmUpdateRxTable();
	TESTCODE-END*/
}
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
