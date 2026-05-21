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
* $Name______:DcmCore_DslDsd_Inf$
* $Variant___:AR40.10.0.0$
* $Revision__:2$
**********************************************************************************************************************
</BASDKey>*/

#ifndef _DCMCORE_DSLDSD_INF_H
#define _DCMCORE_DSLDSD_INF_H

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
#include "Dcm_Cbk.h"
#include "PduR_Dcm.h"
#include "ComM_Dcm.h"

#include "Dcm_Cfg_SchM.h"
#include "rba_BswSrv.h"
#if((DCM_CFG_RTESUPPORT_ENABLED != DCM_CFG_OFF) && (DCM_CFG_RTE_VERSION_USED != DCM_PRV_AR_3_2_1)&&(DCM_CFG_RTE_VERSION_USED!=DCM_PRV_AR_3_1_4))
#include "SchM_Dcm.h"
#endif

#if (DCM_CFG_DET_SUPPORT_ENABLED != DCM_CFG_OFF)
#include "Det.h"
#endif

#if (DCM_CFG_DIAGADAPT_SUPPORT_ENABLED != DCM_CFG_OFF)
#include "DiagAdapt.h"
#endif



/*
 ***************************************************************************************************
 * Protected Includes (package wide includes)
 ***************************************************************************************************
 */
#include "DcmCore_DslDsd_Prot.h"



#if(DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF)
#include "DcmDspUds_Uds_Prot.h"

#if((DCM_CFG_DSP_REQUESTUPLOAD_ENABLED != DCM_CFG_OFF)||(DCM_CFG_DSP_REQUESTTRANSFEREXIT_ENABLED != DCM_CFG_OFF))
#include "DcmDspUds_Memaddress_Calc_Prot.h"
#endif

#if(DCM_CFG_DSP_ECURESET_ENABLED != DCM_CFG_OFF)
#include "DcmDspUds_Er_Prot.h"
#endif

#if(DCM_CFG_DSP_READDATABYPERIODICIDENTIFIER_ENABLED != DCM_CFG_OFF)
#include "DcmDspUds_Rdpi_Prot.h"
#endif
#if(DCM_CFG_DSP_READDATABYIDENTIFIER_ENABLED != DCM_CFG_OFF)
#include "DcmDspUds_Rdbi_Prot.h"
#endif
#if(DCM_CFG_DSP_IOCBI_ENABLED != DCM_CFG_OFF)
#include "DcmDspUds_Iocbi_Prot.h"
#endif

#if(DCM_CFG_STORING_ENABLED != DCM_CFG_OFF)&&(DCM_CFG_DSP_DIAGNOSTICSESSIONCONTROL_ENABLED != DCM_CFG_OFF)
#include "DcmDspUds_Dsc_Prot.h"
#endif

#if(DCM_CFG_STORING_ENABLED != DCM_CFG_OFF)&&(DCM_CFG_DSP_ECURESET_ENABLED != DCM_CFG_OFF)
#include "DcmDspUds_Er_Prot.h"
#endif

#if((DCM_CFG_DSP_CONTROLDTCSETTING_ENABLED != DCM_CFG_OFF))
#include "DcmDspUds_Cdtcs_Prot.h"
#endif

#if ((DCM_CFG_RESTORING_ENABLED != DCM_CFG_OFF) || (DCM_CFG_DSP_COMMUNICATIONCONTROL_ENABLED != DCM_CFG_OFF))
#include "BswM_Dcm.h"
#endif

#if (DCM_CFG_DSP_COMMUNICATIONCONTROL_ENABLED != DCM_CFG_OFF)
#include "DcmDspUds_CC_Prot.h"
#endif

#if(DCM_CFG_DSP_ROUTINECONTROL_ENABLED != DCM_CFG_OFF)
#include "DcmDspUds_Rc_Inf.h"
#endif
#endif

#include "DcmAppl.h"
/*
 ***************************************************************************************************
 * Other Inline Functions
 ***************************************************************************************************
 */
#include "DcmCore_DslDsd_Inl.h"


/* _DCMCORE_DSLDSD_INF_H                                                                          */
#endif

/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.10.0.0; 2     14.07.2015 WUG3ABT
*   Checkout by wug3abt
* 
* AR40.10.0.0; 1     01.07.2015 GET1COB
*   CSCRM00688177
* 
* AR40.10.0.0; 0     14.05.2015 CRA4KOR
*   CSCRM00775361
* 
* AR40.9.0.0; 0     16.10.2014 MER3KOR
*   CSCRM00719317
* 
* AR40.8.0.0; 1     15.04.2014 GET1COB
*   CSCRM00656134
* 
* AR40.8.0.0; 0     20.02.2014 CRA4KOR
*   CSCRM00580877
* 
* AR40.6.0.0; 9     17.04.2013 CRA4KOR
*   CSCRM00504854
* 
* AR40.6.0.0; 8     17.04.2013 CRA4KOR
*   CSCRM00504854
* 
* AR40.6.0.0; 7     17.04.2013 CRA4KOR
*   CSCRM00510364
* 
* AR40.6.0.0; 6     05.04.2013 GET1COB
*   CSCRM00514094
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/* FC_VariationPoint_END */
