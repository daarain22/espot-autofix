

#ifndef ECUM_CFG_SCHM_H
#define ECUM_CFG_SCHM_H

// ---- Includes --------------------------------------------------------------
#include "rba_BswSrv.h"

// The integrator shall implement the particular services SchM_Enter and SchM_Exit.


#define SchM_Enter_EcuM(ECUM_RESOURCE)  RBA_BSWSRV_GET_LOCK_COMMON()
#define SchM_Exit_EcuM(ECUM_RESOURCE)   RBA_BSWSRV_RELEASE_LOCK_COMMON()


#endif /* ECUM_CFG_SCHM_H */

// -------- END OF FILE -------------------------------------------------------
