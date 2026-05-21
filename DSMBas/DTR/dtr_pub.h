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


#ifndef _DTR_PUB_H
#define _DTR_PUB_H

/**
 ***************************************************************************************************
 * moduledescription
 *  Public header of DTR (Diagnostic Test Result management for DSM)
 *
 * scope               API
 ***************************************************************************************************
 */



/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
#define DTR_CTL_NORMAL         0u
#define DTR_CTL_NO_MIN         1u
#define DTR_CTL_NO_MAX         2u
#define DTR_CTL_INVISIBLE      3u
#define DTR_CTL_RESET          4u
#define DTR_CTL_NO_ACTION      5u

/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */

/**
 DTR = Diagnostic Test Result reference type.
 Integer packed into structure to enable parameter checking
*/
typedef struct
{
    uint16 id;  /* reference number  */
} DSM_DTRType;




/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSM_RepTstRslt( DSM_DTRType   DTR_ResultName
                   , sint32        valResult
                   , sint32        valUpperLimReference
                   , sint32        valLowerLimReference
                   , uint          stControl
                  );


uint32 DTR_GetKLineAvl(  uint    numSection);


uint   DTR_GetTIdKLineData( uint      numTId
                          , uint      idxTId
                          , uint *    numCompId
                          , uint *    TstVal
                          , uint *    CmpVal );


uint32 DTR_GetCANAvl(uint   numSection );

uint   DTR_GetOBDIdCANData(  uint   numOBDId
                           , uint   idxTId
                           , uint * numTId
                           , uint * numCompuId
                           , uint * TstVal
                           , uint * CmpMaxVal
                           , uint * CmpMinVal);


DSM_DTRType DSM_DTRArray(DSM_DTRType RName, uint idx);
__PRAGMA_USE__CODE__dsm__NormalSpeed__END



#endif /* _DTR_PUB_H */
