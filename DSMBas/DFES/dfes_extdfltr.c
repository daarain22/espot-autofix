/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************

 *************************************************************************
 *    Administrative Information (automatically filled in by eASEE)      *
 *************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 *************************************************************************
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 * $Generated_:$
 *************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
 </RBHead>*/


/**
 ***************************************************************************************************
 * \moduledescription
 *              DFES - extended filtering for fault entries
 *
 * \scope       CONF
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "common.h"             /* Project definitions                                          */
#include "dfes_inf.h"


#if (DSMAUX_TCSORT_SY > 0)
    #if (DFES_EXTDFLT_SY == 0)
        #error (plausibility check for system constants DSMAUX_TCSORT_SY and DFES_EXTDFLT_SY\
                failed. To enable TCSORT also extended filtering must be switched on.)
    #endif
#endif



#if (DFES_EXTDFLT_SY > 0)
/**
 ***************************************************************************************************
 * This function calls all supported validation/filtering functions
 *
 * Currently only the TCSORT functionality (suppress multiple cylinder misfire entry
 * if only one cylinder with misfire detected.
 *
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DFES_ExtdFlt_Proc(void)
{
    /* all filtering has to be computed in non interrupting tasks - less overhead for "done" info */
#if (DSMAUX_TCSORT_SY > 0)
    DSMAUX_TCSort();
#endif
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

#endif /* (DFES_EXTDFLT_SY > 0) */
