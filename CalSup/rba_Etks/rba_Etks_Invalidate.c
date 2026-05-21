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
 * $Name______:rba_Etks_Invalidate$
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

#define RBA_ETKS_START_SEC_CODE
#include "rba_Etks_MemMap.h"
/*!
 ***************************************************************************************************
 * \brief rba_Etks_InvalidateData - Invalidate ETKS Data in EDRAM.
 *
 * Invalidate ETKS Data in EDRAM. ETKS driver will assume powerfail on next initialisation.
 * Can be used to invalidate ETKS calibration data and other retained data in ED-RAM before
 * switching to programming mode.
 *
 * \param[in,out]   no parameters used (void)
 * \return          no return (void)
 ***************************************************************************************************
 */
void rba_Etks_InvalidateData(void)
{
    #ifdef RBA_ETKS_ENABLE

    /* write inverted compatibility reference. */
    rba_Etks_CompRefDs0_vu64 = ~rba_MemLay_CompIdDs0Ref_u64;

    /* RBA_ETKS_ENABLE */
    #endif
    return;
}
#define RBA_ETKS_STOP_SEC_CODE
#include "rba_Etks_MemMap.h"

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
* AR40.0.2.0; 3     15.05.2012 CM72FE
*   BASD_TRANSFER_2012_05
* 
* AR40.0.2.0; 2     20.03.2012 CM72FE
*   monthly update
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
