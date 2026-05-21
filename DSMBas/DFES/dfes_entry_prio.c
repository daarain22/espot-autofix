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
 *              DSM - fault code memory   compute dynamic priority of an entry,
 *              priority consists of a class dependent and (entry state) dependent part
 *
 * \scope       INT
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "common.h"         /* Project definitions                                              */
#include "dfes_inf.h"


/*
 ***************************************************************************************************
 * Function Prototypes
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
static uint8 DFES_GetPrioDfcCls(uint16 numCheck);
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

/*
 ***************************************************************************************************
 * internal function: priority based on DFC class calibration.
 *
 *
 * \param            numCheck  DFC-Id (number of the check = reference for access )
 * \return           class priority of this DFC
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
static uint8 DFES_GetPrioDfcCls(uint16 numCheck)
{
    uint8 prioVal;      /* return value */

    /* access to priority in fault class definition */
    prioVal = DFES_GetPrio(DFES_GetFltCls((uint)numCheck));

    return(prioVal);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/*
 ***************************************************************************************************
 * internal function: priority based on current state and DFC-id [via fault class of DFC].
 *
 *
 * \param            numCheck  DFC-Id (number of the check = reference for access )
 * \param            stEntry   current entry state DFES_EntrySt[]
 * \return           dynamic priority of DFC-entry
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint8 DFES_GetPrioDfcEntrySt(uint16 numCheck, uint8 stEntry)
{
    uint8 prioVal;

    /* states empty / erased have a fixed priority, independent from numCheck
     * [avoid access to fault class data at all] */
    if (stEntry == DFES_ENTRYST_EMPTY)
    {
        prioVal = DFES_PRIO_ENTRY_EMTPY;
    }
    else if (stEntry == DFES_ENTRYST_ERASED)
    {
        prioVal = DFES_PRIO_ENTRY_ERASED;
    }
    else
    {
        /* access to priority in fault class definition */
        prioVal = DFES_GetPrioDfcCls(numCheck);

        /* bitwise AND with state priority
         * bitwise AND approach for small number of dynamic priorities:
         * class priority consists of   [a:highest potential priority], [b:relative class priority]
         * dynamic entry state priority [c:current state priority]    , [d: 1 .. 1 ]
         *
         * a and c are encoded as 0* followed by 1*; thus a Min(a, c) == &(a, c)
         * b is passed unchanged since d consists of 1 only.
         *
         * The dynamic priority range is determined by a and c
         *    - the class priority defines the highest potential priority of the DFC
         *    - the current state encodes the highest priority due to the entry state
         * The minimum of both values determines current priority range.
         * Within the same range [ranges: Service+DataDriven | Service3+7 | Service A] the relative class
         * priority determines the relative priority between two entries.
         * [entry index sequence as tie rule is considered only at allocation time -
         *  no update of priority due to tie rule...]  */
        prioVal &= DFES_GetStatePrioMsk(stEntry);
    }

    return(prioVal);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
