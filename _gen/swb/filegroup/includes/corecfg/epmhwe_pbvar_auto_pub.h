#ifndef _EPMHWE_PBVAR_AUTO_PUB_H
#define _EPMHWE_PBVAR_AUTO_PUB_H

#include "epmhwe_pbvar_dat.h"

/* list of all configured post build variants */
typedef enum
{
    Epm_Config_4Cyl_E,
    EPM_NRPBVRNT
} EpmHwe_ConfigType;

extern EpmHwe_ConfigType const Epm_Config_4Cyl;


#endif //_EPMHWE_PBVAR_AUTO_PUB_H
