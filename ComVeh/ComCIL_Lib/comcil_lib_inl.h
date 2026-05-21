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

#ifndef _COMCIL_LIB_INL_H
#define _COMCIL_LIB_INL_H

/**
 ***************************************************************************************************
 * \compdesc
 *                      Inline header file for ComCIL library functions
 *
 * \scope
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * inline specific variant part of public includes
 ***************************************************************************************************
 */
#include "comcil_co_pub.h"

/*
 ***************************************************************************************************
 * inline specific variant part of protected (package wide includes) includes
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * includes for variants of this function only
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Implementation
 ***************************************************************************************************
 */

#define COMCIL_LIB_INLINE static __inline__       /* inline implementation for comp<x> on   */

/*
 ***************************************************************************************************
 * Implementation
 ***************************************************************************************************
 */

/**
 ***************************************************************************************************
 * \moduledescription
 *                      ComCIL_SetFrmEna
 ***************************************************************************************************

 ***************************************************************************************************
 * Function Name        : ComCIL_SetFrmEna
 * Function description : Sets frame enable bit for specified frame.
 *
 * Input parameters     : Name                 Description
 *                        stFrmEna_pu8         pointer to enable mask array
 *                        bitpos_u8            bit position for frame enable
 *                        stEna_b              enable status
 *
 * Return value         : Name                 Description
 *                        void                 -
 *
 ***************************************************************************************************
 */

COMCIL_LIB_INLINE void ComCIL_SetFrmEna(uint8 *stFrmEna_pu8, uint8 bitpos_u8, bool stEna_b)
{
    uint8 idx_u8;

    /* calculate index into enable message array */
    idx_u8 = bitpos_u8 / COM_STENAMSK_LEN;

    /* return activation status */
    SrvB_PutBit(stFrmEna_pu8[idx_u8], bitpos_u8 % COM_STENAMSK_LEN, stEna_b);
}

/**
 ***************************************************************************************************
 * \moduledescription
 *                      ComCIL_GetFrmEna
 *
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Function Name        : ComCIL_GetFrmEna
 * Function description : Returns frame enable status.
 *
 * Input parameters     : Name                 Description
 *                        stFrmEna_pu8         pointer to enable mask array
 *                        bitpos_u8            bit position for frame enable
 *
 * Return value         : Name                 Description
 *                        bool                 enable status
 ***************************************************************************************************
 */


COMCIL_LIB_INLINE bool ComCIL_GetFrmEna(const uint8 *stFrmEna_pu8, uint8 bitpos_u8)
{
    uint8 idx_u8;

    /* calculate index into enable message array */
    idx_u8 = bitpos_u8 / COM_STENAMSK_LEN;

    /* return activation status */
    return SrvB_GetBit(stFrmEna_pu8[idx_u8], bitpos_u8 % COM_STENAMSK_LEN);
}

/**
 ***************************************************************************************************
 * \moduledescription
 *                      ComCIL_IsFrmEnaMskZero
 *
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Function Name        : ComCIL_IsFrmEnaMskZero
 * Function description : Checks if frame enable status is 0.
 *
 * Input parameters     : Name                 Description
 *                        stFrmEna_pu8         pointer to enable mask array
 *                        arraylen_u8          length of the enable array
 *
 * Return value         : Name                 Description
 *                        bool                 TRUE if enable status is 0, FALSE otherwise
 ***************************************************************************************************
 */

COMCIL_LIB_INLINE bool ComCIL_IsFrmEnaMskZero(const uint8 *stFrmEna_pu8, uint8 arraylen_u8)
{
    uint8 i;
    bool stMskZero = TRUE;

    for (i = 0; i < arraylen_u8; i++)
    {
        if (stFrmEna_pu8[i] != 0)
        {
            stMskZero = FALSE;
            break;
        }
    }

    return (stMskZero);
}


/**
 ***************************************************************************************************
 * \moduledescription
 *                      ComCIL_InitSignalQuality
 ***************************************************************************************************

 ***************************************************************************************************
 * Function Name        : ComCIL_InitSignalQuality
 * Function description : Initializes DSQs.
 *
 * Input parameters     : Name                 Description
 *                        stFrmEna_pu8         pointer to enable mask array
 *                        bitpos_u8            bit position for frame enable
 *                        stEna_b              enable status
 *
 * Return value         : Name                 Description
 *                        void                 -
 *
 ***************************************************************************************************
 */

COMCIL_LIB_INLINE void ComCIL_InitSignalQuality(DSM_DSQType DsqName)
{
    DSM_RepSignalQuality(DsqName, COMCIL_QUAL_INIT);
}

#endif /* _COMCIL_LIB_INL_H */
