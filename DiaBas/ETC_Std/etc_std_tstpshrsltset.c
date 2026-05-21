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


/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "common.h"
#include "etc_inf.h"
#include "etc_priv.h"

/**
 ***************************************************************************************************
 * Function for pushing a complete return value data set.
 *
 * Pushes a data set in the return value array that is assigned to the given test.
 *
 * \param           TstId           Pointer to test id structure
 * \param           RsltVal_pu8     Pointer to array with the return values for one set
 * \return          Returns the success of the push action
 * \retval          TRUE            Byte was properly pushed
 * \retval          FALSE           Return value buffer is already full or given test isn't running
 ***************************************************************************************************
 */
/* MISRA RULE 81 VIOLATION: object addressed by this pointer might be changed outside this
   function, so must remain "un-const" */
__PRAGMA_USE__CODE__etc__NormalSpeed__START
bool Etc_TstPshRsltSet(const Etc_TstId_t *TstId,const uint8 *RsltVal_pu8)
{
    uint8   i;                              /* Loop variable                                      */
    uint8   j;                              /* Loop variable                                      */
    uint8   Idx_u8;                         /* Index of test in array                             */
    bool    retVal_b;                       /* Return value                                       */

    /* Search for the given test in the list of all tests that might store return values          */
    Idx_u8 = 0xFF;
    for (i = 0; ((i <= Etc_NumTst_u8) && (Idx_u8 == 0xFF)); i++)
    {
        if(TstId->id == Etc_RetValBufLst_a[i].TstId_u8)
        {
            Idx_u8 = i;
        }
    }
    if(Idx_u8 != 0xFF)
    {
        if(Etc_RetValBufLst_a[Idx_u8].BufCnt_u8 < Etc_TstDatTab_ca[TstId->id].numRetValInst_u8)
        {
            if((Etc_RetValBufLst_a[Idx_u8].BufCnt_u8 %
                Etc_TstDatTab_ca[TstId->id].numRetVal_u8) != 0)
            {
                /* Byte counter isn't on the start of a data set - return negtive response        */
                retVal_b = FALSE;
            }
            else
            {
                /* Byte counter is on the start of a data set - begin pushing the data set        */

                for (j = 0; j < Etc_TstDatTab_ca[TstId->id].numRetVal_u8; j ++)
                {
                    Etc_RetValBuf_a[Etc_RetValBufLst_a[Idx_u8].BufStrt_u16 +
                                    Etc_RetValBufLst_a[Idx_u8].BufCnt_u8   + j] = RsltVal_pu8[j];

                }
                /* Increment the byte counter                                                     */
                Etc_RetValBufLst_a[Idx_u8].BufCnt_u8 += Etc_TstDatTab_ca[TstId->id].numRetVal_u8;
                retVal_b = TRUE;
            }
        }
        else
        {
            /* The buffer for this test is already filled...                                      */
            retVal_b = FALSE;
        }
    }
    else
    {
        /* Test wasn't found - return an error message                                            */
        retVal_b = FALSE;
    }

    return(retVal_b);
}
__PRAGMA_USE__CODE__etc__NormalSpeed__END
