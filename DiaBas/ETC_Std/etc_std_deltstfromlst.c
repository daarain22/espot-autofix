/*<RBHead>
 ***************************************************************************************************
 *
 * (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
 *
 ***************************************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
 ***************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Filename__:$
 * $Author____:$
 * $Function__:$
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 * $FDEF______:$
 *
 * List of changes
 * $History$
 ***************************************************************************************************
 </RBHead>*/

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "common.h"
#include "etc_inf.h"
#include "etc_priv.h"

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

/**
 ***************************************************************************************************
 * {brief description of function-replace this text with your description, inclusive the brackets}.
 *
 * {detailed description of function-replace this text with your description, incl. the brackets}
 *
 * \param
 * \param
 * \return
 * \retval
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
bool Etc_DelTstFromLst(uint8 TstId_u8)
{
    uint8   i;                                      /* Loop variable                              */
    bool    retVal_b;                               /* Return value                               */

    /* Initialisation                                                                             */
    i           =   0;
    retVal_b    =   FALSE;

    while(i < Etc_NumTst_u8)
    {
        if(Etc_RetValBufLst_a[i].TstId_u8 == TstId_u8)
        {
            /**************************************************************************************/
            /* Test ID was found, delete it by shifting all following tests to the left           */
            /**************************************************************************************/
            while(i < (Etc_NumTst_u8 - 1))
            {
                /* Left shift of one test                                                         */
                Etc_RetValBufLst_a[i].BufCnt_u8       = Etc_RetValBufLst_a[i + 1].BufCnt_u8;
                Etc_RetValBufLst_a[i].BufStrt_u16     = Etc_RetValBufLst_a[i + 1].BufStrt_u16;
                Etc_RetValBufLst_a[i].TstId_u8        = Etc_RetValBufLst_a[i + 1].TstId_u8;
                Etc_RetValBufLst_a[i].Etc_NumCopBytes = Etc_RetValBufLst_a[i + 1].Etc_NumCopBytes;
                i++;
            }
            /* Clear the last entry in the list                                                   */
            Etc_RetValBufLst_a[Etc_NumTst_u8 - 1].BufCnt_u8       = 0;
            Etc_RetValBufLst_a[Etc_NumTst_u8 - 1].BufStrt_u16     = 0;
            Etc_RetValBufLst_a[Etc_NumTst_u8 - 1].TstId_u8        = 0;
            Etc_RetValBufLst_a[Etc_NumTst_u8 - 1].Etc_NumCopBytes = 0;
            retVal_b = TRUE;
            /* End outer loop                                                                     */
            i = Etc_NumTst_u8;
        }
        i++;
    }
    return retVal_b;
}
