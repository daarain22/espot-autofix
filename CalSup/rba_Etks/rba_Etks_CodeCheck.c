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
 * $Namespace_:\Comp\rba_Etks$
 * $Class_____:C$
 * $Name______:rba_Etks_CodeCheck$
 * $Variant___:AR40.1.1.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/*!
 * \rba_comp rba_Etks
 *  @{
 */
/*-------------------------------------------------------------------------------------------------------------------*
 * Includes
 *-------------------------------------------------------------------------------------------------------------------*/

#include "rba_Etks.h"
#include "rba_Reg.h" /* required by rba_Etks_Prv.h */
#include "rba_MemLay.h"
#include "rba_Etks_Prv.h"

/*
 *********************************************************************
 * Defines
 *********************************************************************
 */

/*
 *********************************************************************
 * Variables
 *********************************************************************
 */

/*
 *********************************************************************
 * used functions
 *********************************************************************
 */
#ifdef RBA_ETKS_ENABLE

#define RBA_ETKS_START_SEC_CODE
#include "rba_Etks_MemMap.h"

/**
 ***************************************************************************************************
 * rba_Etks_CopyCodeCheckPattern -  AdvancedCodeCheck: Copy Compatibility ID to ED-RAM
 *
 * rba_MemLay_CompIdDs0Ref_u64 is copied to ED-RAM periodically.
 * ETAS-tool can check, if rba_MemLay_CompIdDs0Ref_u64 of code matches to CompRef in INCA-Database
 *
 * \param   void
 * \return  no return value
 * \retval  void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
void rba_Etks_CopyCodeCheckPattern(void)
{
    rba_Etks_CodeCheckPatternRam_vu64 = rba_MemLay_CompIdDs0Ref_u64;

    return;
}

#define RBA_ETKS_STOP_SEC_CODE
#include "rba_Etks_MemMap.h"

/* RBA_ETKS_ENABLE */
#endif


/*! @} */

/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.1.1.0; 0     26.09.2013 AWL2SI
*   CSCRM00542720
*   [rba_Etks] Provide a MemMap header for each COMP (AR4.0.x) with default 
*   configuration for TC27/JDP57
* 
* AR40.0.6.0; 0     28.01.2013 HCJ2FE
*   Git transfer 28.01.2013
* 
* AR40.0.2.0; 0     15.05.2012 CM72FE
*   
* 
* $
**********************************************************************************************************************
</BASDKey>*/
