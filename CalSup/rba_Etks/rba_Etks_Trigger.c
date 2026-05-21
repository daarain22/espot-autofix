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
 * $Name______:rba_Etks_Trigger$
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
#include "rba_Reg.h"
#include "Mcu.h"
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
#include RBA_REG_CBS_H
#elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
#  include RBA_REG_DTS_H    /* contains DTS.SEMAPHORE which is used to set a trigger */
#endif
#include "rba_MemLay.h"
#include "rba_Etks_Prv.h"


#ifdef RBA_ETKS_ENABLE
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

#define RBA_ETKS_START_SEC_CODE
#include "rba_Etks_MemMap.h"

/**
 ***************************************************************************************************
 * rba_Etks_Trigger -  function to trigger the ETK-S measurement transfer.
 *
 * Function to trigger the ETK-S measurement transfer. Should only be called, if EtkS_stActive_u8 != 0.
 * Hint: Dme_EtkActive returns EtkS_stActive_u8, if ETKS is configured.
 *
 * \param   ifx: ctTrigger_u32 : trigger number to set
 *          jdp: ctTrigger_u32 : triggerbit to set
 * \return  no return value
 * \retval  void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
void rba_Etks_Trigger(uint32 ctTrigger_u32)
{
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
    CBS.TRIGS = ctTrigger_u32;
#elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
    DTS.SEMAPHORE = (1u << ctTrigger_u32);
#else
#error "Machine family not supported"
#endif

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
* AR40.0.7.0; 0     26.03.2013 HCJ2FE
*   Git - BASD transfer 26.03.2013
* 
* AR40.0.4.0; 1     13.12.2012 CM72FE
*   support of ETK-S21
* 
* AR40.0.4.0; 0     01.10.2012 HCJ2FE
*   Git - BASD transfer 01.10.2012
* 
* AR40.0.2.0; 3     20.03.2012 CM72FE
*   monthly update
* 
* AR40.0.2.0; 2     01.03.2012 CM72FE
*   monthly update
*   
* 
* AR40.0.2.0; 1     03.02.2012 CM72FE
*   monthly update
*   
* 
* AR40.0.2.0; 0     12.12.2011 CM72FE
*   
* 
* $
**********************************************************************************************************************
</BASDKey>*/
