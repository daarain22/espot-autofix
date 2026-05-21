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

#ifndef RBA_IOEXTFSCINJS_PBCFG_H
#define RBA_IOEXTFSCINJS_PBCFG_H

/*
 ***************************************************************************************************
 * Defines which are different bewteen PBS config sets
 ***************************************************************************************************
 */
#define RBA_IOEXTFSCINJS_MAX_BANKS                                     2
#define RBA_IOEXTFSCINJS_MAX_CONFIGSET_INJS                            1
#define RBA_IOEXTFSCINJS_MAX_DEVS                                      1
#define RBA_IOEXTFSCINJS_MAX_DRAMINITWORDS                             47
#define RBA_IOEXTFSCINJS_MAX_DRAMINSTS                                 1
#define RBA_IOEXTFSCINJS_MAX_INJECTORS                                 4
#define RBA_IOEXTFSCINJS_MAX_PARA                                      44
#define RBA_IOEXTFSCINJS_MAX_PARA_CBK                                  1
#define RBA_IOEXTFSCINJS_MAX_PARA_CONST                                30
#define RBA_IOEXTFSCINJS_MAX_PARA_VAR                                  5
#define RBA_IOEXTFSCINJS_MAX_PARA_VARGRP                               4
#define RBA_IOEXTFSCINJS_MAX_USED_CHANNELS                             1
#define RBA_IOEXTFSCINJS_NUM_BANKS_CONFIGSET_4CYL                      2
#define RBA_IOEXTFSCINJS_NUM_DEVS_CONFIGSET_4CYL                       1
#define RBA_IOEXTFSCINJS_NUM_DRAMINITWORDS_CONFIGSET_4CYL              47
#define RBA_IOEXTFSCINJS_NUM_DRAMINSTS_CONFIGSET_4CYL                  1
#define RBA_IOEXTFSCINJS_NUM_INJECTORS_CONFIGSET_4CYL                  4
#define RBA_IOEXTFSCINJS_NUM_PARA_CBK_CONFIGSET_4CYL                   1
#define RBA_IOEXTFSCINJS_NUM_PARA_CONFIGSET_4CYL                       44
#define RBA_IOEXTFSCINJS_NUM_PARA_CONST_CONFIGSET_4CYL                 30
#define RBA_IOEXTFSCINJS_NUM_PARA_VARGRP_CONFIGSET_4CYL                4
#define RBA_IOEXTFSCINJS_NUM_PARA_VAR_CONFIGSET_4CYL                   5
#define RBA_IOEXTFSCINJS_NUM_USED_CHANNELS_CONFIGSET_4CYL              1

/*
 ***************************************************************************************************
 * This is part of our interface for selecting the PBS config set. It is used by EcuM
 ***************************************************************************************************
 */
typedef enum
{
    rba_IoExtFscInjS_ConfigSet_4Cyl_en = 0,
    rba_IoExtFscInjS_nrPbCfg_en = 1
} rba_IoExtFscInjS_ConfigType;

/* Re-define for new EcuC method / PostBuildVariantCriterion */
#define rba_IoExtFscInjS_Config                                        rba_IoExtFscInjS_ConfigSet_4Cyl

#define RBA_IOEXTFSCINJS_START_SEC_VAR_INIT_32
#include "rba_IoExtFscInjS_MemMap.h"
extern const rba_IoExtFscInjS_ConfigType rba_IoExtFscInjS_ConfigSet_4Cyl;
#define RBA_IOEXTFSCINJS_STOP_SEC_VAR_INIT_32
#include "rba_IoExtFscInjS_MemMap.h"

/*
 ***************************************************************************************************
 * Struct for holding our PBS config set dependend data
 ***************************************************************************************************
 */
typedef struct {
    const rba_IoExtFscInjS_xBankInfo_tst * rba_IoExtFscInjS_xBankInfo_cast;
    const rba_IoExtFscInjS_xDRamInstInfo_tst * rba_IoExtFscInjS_xDRamInstInfo_cast;
    const rba_IoExtFscInjS_xInjectorInfo_tst * rba_IoExtFscInjS_xInjectorInfo_cast;
    const rba_IoExtFscInjS_ParaCbk_tpfct * rba_IoExtFscInjS_xParaCbk_catpfct;
    const sint32 * rba_IoExtFscInjS_xParaConst_cas32;
    const rba_IoExtFscInjS_ParaInfo_tst * rba_IoExtFscInjS_xParaInfo_cast;
    const rba_IoExtFscInjS_xUsedChannelInfo_tst * rba_IoExtFscInjS_xUsedChannelInfo_cast;
} rba_IoExtFscInjS_xConfigArray_tst;

/*
 ***************************************************************************************************
 * PBS config set function prototypes
 ***************************************************************************************************
 */
#define RBA_IOEXTFSCINJS_START_SEC_CODE
#include "rba_IoExtFscInjS_MemMap.h"
extern void rba_IoExtFscInjS_InitArrays (const uint8 xCfg_u8);
#define RBA_IOEXTFSCINJS_STOP_SEC_CODE
#include "rba_IoExtFscInjS_MemMap.h"

/*
 ***************************************************************************************************
 * Getter for PBS config set data defines, if necessary. Only to be used by auto generated C-Code!
 ***************************************************************************************************
 */
#define RBA_IOEXTFSCINJS_START_SEC_CODE
#include "rba_IoExtFscInjS_MemMap.h"
#define RBA_IOEXTFSCINJS_STOP_SEC_CODE
#include "rba_IoExtFscInjS_MemMap.h"

#endif /* RBA_IOEXTFSCINJS_PBCFG_H */

