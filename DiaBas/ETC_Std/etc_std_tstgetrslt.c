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
 * Delivers the return values from a test.
 *
 * Copies all return values that were delivered by the given test to the given byte pointer.
 *
 * \param       TstId       Pointer to test ID structure
 * \param       Buf_pu8     Pointer to byte puffer for return values
 * \return      Returns whether copying the return data was successfull
 * \retval      ETC_GETRSLT_OK_U8           Data was copied correctly, still data available in buff.
 * \retval      ETC_GETRSLT_OK_FIN_U8       Data was copied correctly and buffer is empty now
 * \retval      ETC_GETRSLT_CNCL_NODATA_U8  No data for this test is available, either the buffer
 *                                          was emptied already beforehand or the test was never run
 * \retval      ETC_GETRSLT_CNCL_ID_NS_U8   Unsupported test ID
 * \retval      ETC_GETRSLT_CNCL_DATA_NA_U8 Data is not available yet. Probably, the test hasn't
 *                                          finished sending a complete data set yet.
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__etc__NormalSpeed__START
uint8 Etc_TstGetRslt(const Etc_TstId_t *TstId,uint8 *Buf_pu8)
{
    uint8   retVal_u8;
    uint8   i;
    uint8   Idx_u8;
    uint8   Lngth_u8;

    /* Give Etc_Co_Proc the command to reset the timer                                            */
    Etc_ResetTimer_b = TRUE;

    if((TstId->id == 0) || (TstId->id > Etc_NumTst_u8))
    {
        /* ID is not supported                                                                    */
        retVal_u8 = ETC_GETRSLT_CNCL_ID_NS_U8;
    }
    else
    {
        Idx_u8 = 0xFF;
        for(i = 0; ((i <= Etc_NumTst_u8) && (Idx_u8 == 0xFF)); i++ )
        {
            if(Etc_RetValBufLst_a[i].TstId_u8 == TstId->id)
            {
                /* Test ID in list found                                                          */
                Idx_u8 = i;
            }
        }
        if(Idx_u8 == 0xFF)
        {
            /* Test is not in list, either is did never run or all data was fetched already       */
            retVal_u8 = ETC_GETRSLT_CNCL_NODATA_U8;
        }
        else
        {
            /* Number of return values for this test */
            Lngth_u8 = Etc_TstDatTab_ca[TstId->id].numRetVal_u8;
            /* Test is in list, fetch data                                                        */
            if(Etc_RetValBufLst_a[Idx_u8].BufCnt_u8 < Lngth_u8)
            {
                /* Test hasn't finished pushing all data yet                                      */
                retVal_u8 = ETC_GETRSLT_CNCL_DATA_NA_U8;
            }
            else
            {
                /* Data is available, copy it to the tester buffer                                */
                for(i = 0; i < Etc_TstDatTab_ca[TstId->id].numRetVal_u8; i++)
                {
                    Buf_pu8[i] = Etc_RetValBuf_a[Etc_RetValBufLst_a[Idx_u8].BufStrt_u16 + i];
                }

                /* Increment number of copied bytes                                           */
                Etc_RetValBufLst_a[Idx_u8].Etc_NumCopBytes += Lngth_u8;
                /* correct the counter and the startposition of the ETC return value buffer   */
                Etc_RetValBufLst_a[Idx_u8].BufStrt_u16 += (uint16)Lngth_u8;

                if((Etc_RetValBufLst_a[Idx_u8].BufCnt_u8 == Lngth_u8) &&
                    (Etc_RetValBufLst_a[Idx_u8].Etc_NumCopBytes >=
                    Etc_TstDatTab_ca[TstId->id].numRetValInst_u8))
                {
                    /* Counter would be 0 after decrementing, so buffer is empty, remove test from*/
                    /* list, please note, that the result value of Etc_DelTstFromLst is not used. */
                    /* The only time, it would be when the test isn't in the list at all. This is */
                    /* not the case right here, as this was checked beforehand                    */
                    if(Etc_DelTstFromLst(TstId->id))
                    {
                       /*Do nothing , to remove warning*/;
                    }
                    else
                    {
                       /*Do nothing , to remove warning*/;
                    }
                    retVal_u8 = ETC_GETRSLT_OK_FIN_U8;
                }
                else
                {
                    /* Still data available, continue                                             */
                    Etc_RetValBufLst_a[Idx_u8].BufCnt_u8   -= Lngth_u8;
                    retVal_u8 = ETC_GETRSLT_OK_U8;
                }
            }
        }
    }
    return(retVal_u8);
}
__PRAGMA_USE__CODE__etc__NormalSpeed__END
