#ifndef WDGM_CFG_SCHM_H
#define WDGM_CFG_SCHM_H

#include "rba_BswSrv.h"

#define SchM_Enter_WdgM(WDGM_RESOURCE)     rba_BswSrv_GetLockCommon()
#define SchM_Exit_WdgM(WDGM_RESOURCE)      rba_BswSrv_ReleaseLockCommon()

#endif /* WDGM_CFG_SCHM_H */


