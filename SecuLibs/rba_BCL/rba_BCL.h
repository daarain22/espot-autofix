/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2013. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\rba_BCL$
 * $Class_____:H$
 * $Name______:rba_BCL$
 * $Variant___:AR40.4.2.0$
 * $Revision__:0$
*********************************************************************************************************
</BASDKey>*/


#ifndef RBA_BCL_H
#define RBA_BCL_H

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
 */


/* include of files makes the HYPER-abstract NAE interface accessible  */
/* ------------------------------------------------------------------------------------ */
#include "rba_BCL_Nae_calnae.h"

/* Currently the hash functions are not addressable over the DEM/NAE interface*/
/* include of the abstract-interface for hash functions */
/* ------------------------------------------------------------------------------------ */
#include "rba_BCL_Hash_calhash.h"

/* include the abstract-interface for MAC functions */
/* ------------------------------------------------------------------------------------ */
#include "rba_BCL_Mac_calmac.h"


/* RBA_BCL_H */
#endif

/*
<BASDKey>
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $History___:
 * 
 * AR40.4.2.0; 0     31.03.2014 SSL2ABT
 *   BCL release v2.6.0
 * 
 * AR40.4.1.0; 0     10.03.2014 SSL2ABT
 *   BCL update v2.6.0 pre-release r105
 * 
 * AR40.4.0.0; 0     06.12.2013 BRH4ABT
 *   CSCRM00482668: Development of Cal Interfaces for MAC inclusive Testing
 * 
 * AR40.2.1.0; 0     02.05.2013 SW84FE
 *   Source Code version
 * 
 * AR40.1.0.0; 0     21.06.2012 SW84FE
 *   Export Header to make the cryptographic libraries from COMP rba_BCL 
 *   accesible
 *   version AR40.1.0.0
 * 
 * $
 **********************************************************************************************************************
</BASDKey>
*/
