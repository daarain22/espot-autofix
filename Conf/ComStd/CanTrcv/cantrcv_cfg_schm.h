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
 * $Domain____:BASD$
 * $Namespace_:\Comp\CanTrcv$
 * $Class_____:H_TPL$
 * $Name______:CanTrcv_Cfg_SchM$
 * $Variant___:AR40.6.2.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/


#ifndef CANTRCV_CFG_SCHM_H_
# define CANTRCV_CFG_SCHM_H_

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
//#include "SchM_Default.h"
//#include "SchM_CanTrcv.h"

#ifndef RBA_TRCV_MEDC17
# include "os.h"
#endif

#define SchM_Enter_CanTrcv_RESOURCE rba_BswSrv_GetLockCommon
#define SchM_Exit_CanTrcv_RESOURCE  rba_BswSrv_ReleaseLockCommon

#endif

/*<BASDKey>
 **********************************************************************************************************************
* $History___:
*
* AR40.6.2.0; 0     22.03.2013 SUJ1SI
*   add #include "SchM_CanTrcv.h"
*
* AR40.5.0.0; 1     14.12.2012 SUJ1SI
*   Review finding
*
* AR40.5.0.0; 0     18.09.2012 SUJ1SI
*
*
* $
**********************************************************************************************************************
</BASDKey>*/
