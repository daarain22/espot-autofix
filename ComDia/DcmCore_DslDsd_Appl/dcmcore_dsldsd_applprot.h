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
* $Namespace_:\Comp\Dcm$
* $Class_____:H_TPL$
* $Name______:DcmCore_DslDsd_ApplProt$
* $Variant___:AR40.3.0.0$
* $Revision__:2$
**********************************************************************************************************************
</BASDKey>*/

#ifndef _DCMCORE_DSLDSD_APPLPROT_H
#define _DCMCORE_DSLDSD_APPLPROT_H


/*************************************************************************************************/
/* Included header files                                                                         */
/*************************************************************************************************/
#include "Dcm.h"
/*
 *************************************************************************************************
 *    definitions and Typedefs                                                                   */
/*************************************************************************************************
 */
typedef  struct
{
    uint32 comStateVersion;
    Dcm_ProgConditionsType progCondition;

} DcmAppl_ComState_t;

extern DcmAppl_ComState_t DcmAppl_comState __attribute__ ((asection(".Section_cbFixRam","f=aw")));




#endif /* _DCMCORE_DSLDSD_APPLPROT_H */
