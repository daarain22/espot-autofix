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

/**
 ***************************************************************************************************
 * Adds the given test to the list of tests that are allowed to push return values.
 *
 * Adds the given test to the list of tests that are allowed to push return values.
 *
 * \param           TstId   Pointer to test id structure
 * \return          Return whether the action was successfull
 * \retval          TRUE    Everything went fine, the test is in the list now
 * \retval          FALSE   Someting went wrong, probably no resources were available
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__etc__NormalSpeed__START
bool Etc_AddTst2Lst(uint8 TstId_u8)
{
    uint8   i;                                      /* Loop variable                              */
    uint8   j;                                      /* Loop variable                              */
    uint8   StrtPos_u8;                             /* First empty entry that was found           */
    uint8   PosFound_u8;
    uint8   bufStrt_u8;                             /* Search variable: current Start index       */
    uint8   bufLngth_u8;                            /* Search variable: current buffer length     */
    uint8   bufEnd_u8;                              /* Search variable: current buffer end        */

    bool    retVal_b;                               /* Return value                               */
    bool    tstInList_b;                            /* Stores if the test was already found in lst*/
    bool    endOfLst_b;                             /* Stores if the search has reached the end   */

    /* Initialization of important variables                                                      */
    PosFound_u8 = FALSE;
    retVal_b = FALSE;

    bufStrt_u8      =   0;
    bufLngth_u8     =   0;
    StrtPos_u8      =   0;
    bufEnd_u8       =   Etc_RetValBuf_Size_cu8;
    tstInList_b     =   FALSE;
    endOfLst_b      =   FALSE;

    /* check whether the test has return values                                                   */
    /* only tests with use case LEGACY could have return values */
    if( (TstId_u8 < Etc_NumTstLegacy_u8) && (Etc_TstDatTab_ca[TstId_u8].numRetVal_u8 == 0) )
    {
        /* test has no return values, don't push test in list, stop all actions and return        */
        retVal_b    = TRUE;
    }
    else if (TstId_u8 < Etc_NumTstLegacy_u8)
    {
        /*Check if the list is full                                                               */
        if(Etc_RetValBufLst_a[Etc_NumTst_u8].TstId_u8 != 0)
        {
            /* List is full - an element at the last position means, the list is fully occupied   */
            retVal_b    = FALSE;
        }
        else
        {
            /*Check if the list is empty                                                          */
            if(Etc_RetValBufLst_a[0].TstId_u8 == 0)
            {
                /*List empty, no ID at element 0 means, no tests at all are in the list           */
                Etc_RetValBufLst_a[0].TstId_u8      =   TstId_u8;
                Etc_RetValBufLst_a[0].BufStrt_u16   =   0;
                Etc_RetValBufLst_a[0].BufCnt_u8     =   0;
                retVal_b    = TRUE;
                /* Reset of:
                   Etc_NumCopBytes (number of bytes that are actual copied to tester buffer       */
                Etc_RetValBufLst_a[0].Etc_NumCopBytes = 0;
            }
            else
            {
                /*Some entries are in the list, we need to check if the requested test is in the  */
                /* list                                                                           */
                i = 0;
                while(i < Etc_NumTst_u8)
                {
                    if(Etc_RetValBufLst_a[i].TstId_u8 == TstId_u8)
                    {
                        /*Test already in list - reset the buffer counter                         */
                        Etc_RetValBufLst_a[i].BufCnt_u8 = 0;
                        /*End the loop                                                            */
                        i = Etc_NumTst_u8;
                        /*Store the information, that the test was found already in the list      */
                        retVal_b    = TRUE;
                        tstInList_b = TRUE;
                    }
                    i++;
                }

                /*Check if we still need to search in the list...                                 */
                if(tstInList_b == FALSE)
                {
                    /******************************************************************************/
                    /* Test is not in list and list not empty, therefore search for an empty slot */
                    /******************************************************************************/
                    i = 0;
                    while(i < Etc_NumTst_u8)
                    {
                        if((0 == i) && (Etc_RetValBufLst_a[i].BufStrt_u16 > 0))
                        {
                            /* First element and it's startindex is not 0                         */
                            /* cast to uint8 is fine right here, as BufStrt_u16 will never exceed
                              255                                                                 */
                            bufEnd_u8 = (uint8)Etc_RetValBufLst_a[i].BufStrt_u16;
                            /* Remember position to store the test                                */
                            StrtPos_u8 = 0;
                        }
                        else if(Etc_RetValBufLst_a[i + 1].TstId_u8 == 0)
                        {
                            /* Next element has no ID -> end of list. Compare to maximum buffer   */
                            /*length                                                              */
                            bufEnd_u8     = Etc_RetValBuf_Size_cu8;
                            bufLngth_u8   = Etc_TstDatTab_ca[Etc_RetValBufLst_a[i].TstId_u8].numRetValInst_u8;
                            /* Remember that this is the end of the list - if we don't find enough*/
                            /* space now, we will never find any...                               */
                            endOfLst_b = TRUE;
                            /* Remember position to store the test                                */
                            StrtPos_u8    =   i + 1;
                        }
                        else
                        {
                            /* End of buffer is startindex of the next test                       */
                            /* cast to uint8 is fine right here, as BufStrt_u16 will never exceed
                              255                                                                 */
                            bufEnd_u8     = (uint8)Etc_RetValBufLst_a[i + 1].BufStrt_u16;
                            /* Length of the buffer is the current test                           */
                            bufLngth_u8   = Etc_TstDatTab_ca[Etc_RetValBufLst_a[i].TstId_u8].numRetValInst_u8;
                            /* Remember position to store the test                                */
                            StrtPos_u8    =   i + 1;
                        }
                        /* Check if the space is large enough                                     */
                        if((bufEnd_u8 - (bufStrt_u8 + bufLngth_u8)) >=
                            Etc_TstDatTab_ca[TstId_u8].numRetValInst_u8)
                        {
                            /* Enough space found, store the new offset, end the loop             */
                            PosFound_u8     = TRUE;
                            retVal_b        = TRUE;
                            i               = Etc_NumTst_u8;
                        }
                        else
                        {
                            /* Not enough space. Check if we are at the end of the list...        */
                            if(endOfLst_b != FALSE)
                            {
                                /* End of list and not enough space -> end loop and store negative*/
                                /*return value                                                    */
                                PosFound_u8 = FALSE;
                                retVal_b    = FALSE;
                                i = Etc_NumTst_u8;
                            }
                        }
                        /* Fetch next buffer start                                                */
                        /* cast to uint8 is fine right here, as BufStrt_u16 will never exceed
                          255                                                                     */
                        bufStrt_u8 = (uint8)Etc_RetValBufLst_a[i + 1].BufStrt_u16;
                        i++;
                    }

                    /******************************************************************************/
                    /*  No, all searches came to an end. Check if an empty slot was found for the */
                    /*  requested test...                                                         */
                    /******************************************************************************/
                    if(PosFound_u8 != FALSE)
                    {
                        /* Shift list                                                             */
                        for(j = Etc_NumTst_u8; j > StrtPos_u8; j--)
                        {
                            /* Move ID and start index one element upwards                        */
                            Etc_RetValBufLst_a[j].TstId_u8        = Etc_RetValBufLst_a[j - 1].TstId_u8;
                            Etc_RetValBufLst_a[j].BufStrt_u16     = Etc_RetValBufLst_a[j - 1].BufStrt_u16;
                            Etc_RetValBufLst_a[j].BufCnt_u8       = Etc_RetValBufLst_a[j - 1].BufCnt_u8;
                            Etc_RetValBufLst_a[j].Etc_NumCopBytes = Etc_RetValBufLst_a[j - 1].Etc_NumCopBytes;
                        }

                        /* Add the requested test and reset the buffer counter                    */
                        Etc_RetValBufLst_a[StrtPos_u8].TstId_u8 = TstId_u8;
                        Etc_RetValBufLst_a[StrtPos_u8].BufCnt_u8= 0;

                        /* Reset of:
                           Etc_NumCopBytes (number of bytes that are actual copied to tester buffer       */
                        Etc_RetValBufLst_a[StrtPos_u8].Etc_NumCopBytes = 0;

                        if(StrtPos_u8 == 0)
                        {
                            /* If the found slot is the first one, then startindex is of course 0 */
                            Etc_RetValBufLst_a[StrtPos_u8].BufStrt_u16 = 0;
                        }
                        else
                        {
                            /* Else, startindex calculates from the end index of the previous test*/
                            Etc_RetValBufLst_a[StrtPos_u8].BufStrt_u16 =
                            Etc_TstDatTab_ca[Etc_RetValBufLst_a[StrtPos_u8 - 1].TstId_u8].numRetValInst_u8 +
                                                        Etc_RetValBufLst_a[StrtPos_u8 - 1].BufStrt_u16;
                        }
                    }
                }
            }
        }
    }
    else
    {
        /* test has no return values, test with use case Normal has no return values*/
        retVal_b    = TRUE;
    }
    return retVal_b;
}
__PRAGMA_USE__CODE__etc__NormalSpeed__END
