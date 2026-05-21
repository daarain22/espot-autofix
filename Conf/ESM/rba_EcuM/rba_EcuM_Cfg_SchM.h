

#ifndef RBA_ECUM_CFG_SCHM_H
#define RBA_ECUM_CFG_SCHM_H

// ---- Includes --------------------------------------------------------------
#include "rba_BswSrv.h"

// The integrator shall implement the particular services SchM_Enter and SchM_Exit.


#define SchM_Enter_rba_EcuM(RBA_ECUM_RESOURCE) RBA_BSWSRV_GET_LOCK_COMMON()
#define SchM_Exit_rba_EcuM(RBA_ECUM_RESOURCE)  RBA_BSWSRV_RELEASE_LOCK_COMMON()


#endif /* RBA_ECUM_CFG_SCHM_H */

// -------- END OF FILE -------------------------------------------------------
