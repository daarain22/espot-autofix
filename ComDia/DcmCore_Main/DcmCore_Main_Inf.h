/* BASDKey_start */
/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************/
/* BASDKey_end */
/* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\Dcm$
* $Class_____:H$
* $Name______:DcmCore_Main_Inf$
* $Variant___:AR40.10.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/

#ifndef _DCMCORE_MAIN_INF_H
#define _DCMCORE_MAIN_INF_H

/**
 ***************************************************************************************************
 * \moduledescription
 *                      Interfaces header file for DcmCore DSLDSD
 *
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Public Includes
 ***************************************************************************************************
 */

#include "Dcm.h"
#include "Rte_Dcm.h"
#include "ComM_Dcm.h"


#include "Dcm_Cfg_SchM.h"
#if((DCM_CFG_RTESUPPORT_ENABLED != DCM_CFG_OFF) && (DCM_CFG_RTE_VERSION_USED != DCM_PRV_AR_3_2_1)&&(DCM_CFG_RTE_VERSION_USED!=DCM_PRV_AR_3_1_4))
#include "SchM_Dcm.h"
#endif
#if (DCM_CFG_DET_SUPPORT_ENABLED != DCM_CFG_OFF)
#include "Det.h"
#endif

/*
 ***************************************************************************************************
 * Protected Includes (package wide includes)
 ***************************************************************************************************
 */
#include "DcmCore_DslDsd_Prot.h"
#if(DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF)
#include "DcmDspUds_Uds_Prot.h"
#include "DcmDspUds_Rc_Prot.h"
#if(DCM_CFG_DSP_IOCBI_ENABLED != DCM_CFG_OFF)
#include "DcmDspUds_Iocbi_Prot.h"
#endif
#endif
#include "DcmAppl.h"
/*
 ***************************************************************************************************
 * Other Inline Functions
 ***************************************************************************************************
 */
#if ((DCM_CFG_DET_SUPPORT_ENABLED != DCM_CFG_OFF) && (DCM_COOPERATIVE_SCHEDULER != DCM_CFG_OFF))
#include "DcmCore_DslDsd_Inl.h"
#endif

/* _DCMCORE_MAIN_INF_H                                                                          */
#endif

/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.10.0.0; 1     14.07.2015 WUG3ABT
*   Checkout by wug3abt
* 
* AR40.10.0.0; 0     01.07.2015 GET1COB
*   CSCRM00909614
* 
* AR40.9.0.0; 1     15.11.2014 MER3KOR
*   CSCRM00726005
* 
* AR40.9.0.0; 0     16.10.2014 MER3KOR
*   CSCRM00719317
* 
* AR40.7.0.0; 0     20.10.2013 HNH2ABT
*   CSCRM00583641
* 
* AR40.6.0.0; 6     18.06.2013 GET1COB
*   CSCRM00521765: [Dcm] Description of MainFunctions done two times: in Dcm 
*   SWCD and BSWMD file
* 
* AR40.6.0.0; 5     17.04.2013 CRA4KOR
*   CSCRM00504854
* 
* AR40.6.0.0; 4     17.04.2013 CRA4KOR
*   CSCRM00510364
* 
* AR40.6.0.0; 3     05.04.2013 GET1COB
*   CSCRM00514094
* 
* AR40.6.0.0; 2     19.03.2013 MER3KOR
*   CSCRM00495103
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/* FC_VariationPoint_END */
