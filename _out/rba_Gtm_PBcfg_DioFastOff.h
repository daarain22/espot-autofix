#ifndef RBA_GTM_PBCFG_DIOFASTOFF_H
#define RBA_GTM_PBCFG_DIOFASTOFF_H

typedef struct
{
    rba_Gtm_TimId_ten  idTim_en;
    rba_Gtm_McsId_ten  idMcs_en;
    rba_Gtm_AtomId_ten idAtom_en;
} rba_Gtm_Prv_DioFastOff_tst;

typedef enum
{
    RBA_GTM_NUM_DIOFASTOFF_E
} rba_Gtm_DioFastOff_Id_ten;



#define RBA_GTM_START_SEC_CONST_32
#include "rba_Gtm_MemMap.h"
extern const rba_Gtm_Prv_DioFastOff_tst rba_Gtm_Prv_DioFastOff_acst[];
#define RBA_GTM_STOP_SEC_CONST_32
#include "rba_Gtm_MemMap.h"

#endif
