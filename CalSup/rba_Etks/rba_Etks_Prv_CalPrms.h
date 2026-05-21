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
 * $Class_____:H$
 * $Name______:rba_Etks_Prv_CalPrms$
 * $Variant___:AR40.1.1.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/


#ifndef RBA_ETKS_PRV_CALPRMS_H
#define RBA_ETKS_PRV_CALPRMS_H

/*!
 * \rba_comp rba_Etks
 *  @{
 */


#ifdef RBA_ETKS_ENABLE


/****************/
/* Measurements */
/****************/



/****************/
/* NoSerap-DATA */
/****************/
#define RBA_ETKS_START_SEC_CALIB_8
#include "rba_Etks_MemMap.h"
extern const uint8 rba_Etks_stDisableDetection_C;
#define RBA_ETKS_STOP_SEC_CALIB_8
#include "rba_Etks_MemMap.h"


/***************/
/* DSERAP-DATA */
/****************/




/* RBA_ETKS_ENABLE */
#endif

/*! @} */

/* RBA_ETKS_PRV_CALPRMS_H */
#endif

/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.1.1.0; 0     26.09.2013 AWL2SI
*   CSCRM00542720
*   [rba_Etks] Provide a MemMap header for each COMP (AR4.0.x) with default 
*   configuration for TC27/JDP57
* 
* AR40.1.0.0; 0     13.06.2013 HCJ2FE
*   Release AR40.1.0.0 from 07 2013
* 
* AR40.0.2.0; 3     13.12.2012 CM72FE
*   support of ETK-S21
* 
* AR40.0.2.0; 2     20.03.2012 CM72FE
*   monthly update
* 
* AR40.0.2.0; 1     01.03.2012 CM72FE
*   monthly update
*   
* 
* AR40.0.2.0; 0     03.02.2012 CM72FE
*   
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name______:rba_Etks_Prv_CalPrms$
**********************************************************************************************************************
</BASDKey>*/
