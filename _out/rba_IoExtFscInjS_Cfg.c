/*
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2014. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
*/

#include "rba_IoExtFscInjS.h"
#if (!defined(RBA_IOEXTFSCINJS_AR_RELEASE_MAJOR_VERSION) || (RBA_IOEXTFSCINJS_AR_RELEASE_MAJOR_VERSION != 4))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOEXTFSCINJS_AR_RELEASE_MINOR_VERSION) || (RBA_IOEXTFSCINJS_AR_RELEASE_MINOR_VERSION != 0))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

/*
 ***************************************************************************************************
 * PBS array pointers to be initialized at startup
 ***************************************************************************************************
 */
#define RBA_IOEXTFSCINJS_START_SEC_PBS_CLEARED_UNSPECIFIED
#include "rba_IoExtFscInjS_MemMap.h"
const rba_IoExtFscInjS_xBankInfo_tst * rba_IoExtFscInjS_xBankInfo_cast;
const rba_IoExtFscInjS_xDRamInstInfo_tst * rba_IoExtFscInjS_xDRamInstInfo_cast;
const rba_IoExtFscInjS_xInjectorInfo_tst * rba_IoExtFscInjS_xInjectorInfo_cast;
const rba_IoExtFscInjS_ParaCbk_tpfct * rba_IoExtFscInjS_xParaCbk_catpfct;
const sint32 * rba_IoExtFscInjS_xParaConst_cas32;
const rba_IoExtFscInjS_ParaInfo_tst * rba_IoExtFscInjS_xParaInfo_cast;
const rba_IoExtFscInjS_xUsedChannelInfo_tst * rba_IoExtFscInjS_xUsedChannelInfo_cast;
#define RBA_IOEXTFSCINJS_STOP_SEC_PBS_CLEARED_UNSPECIFIED
#include "rba_IoExtFscInjS_MemMap.h"

