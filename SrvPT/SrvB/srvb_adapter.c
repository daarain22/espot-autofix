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

#include "common.h"
#include "srvb.h"


/* Implementation of services which are callable only */

 /**
 ***************************************************************************************************
 * Copy specified number of bytes from memory to memory.
 *
 *        Copy specified number of bytes from source memory to
 *        destination memory. If both memory ranges overlap the function
 *        works still correct.
 *
 * \param       src     Pointer to source address
 * \param       dest    Pointer to destinatino address
 * \param       n       Number of bytes to copy
 * \return      Pointer to destination memory
 ***************************************************************************************************
 */
void *SrvB_MemCopy(void  *dest, const void *src, sint32 n)
{
    uint8       *ptr_dst;
    const uint8 *ptr_src;

    if(dest <= src)                                                 /* dest <= src */
    {
        ptr_dst = (uint8 *)dest;
        ptr_src = (const uint8 *)src;
        while(n > 0L)
        {
            /* MISRA RULE 12.13 VIOLATION: ++ operator is allowed for pointer increment. */
            *(ptr_dst++) = *(ptr_src++);
            n--;
        }
    }
    else                                                            /* dest > src */
    {
        ptr_dst = &((uint8 *)dest)[n-1L];
        ptr_src = &((const uint8 *)src)[n-1L];
        while(n > 0L)
        {
            /* MISRA RULE 12.13 VIOLATION: -- operator is allowed for pointer decrement. */
            *(ptr_dst--) = *(ptr_src--);
            n--;
        }
    }
    return dest;
}


/**
 ***************************************************************************************************
 * Fill specified number of bytes with pattern.
 *
 *        Fills a specified number of bytes directed by dest with a
 *        defined pattern.
 *
 * \param       dest        Pointer to destination address
 * \param       pattern     Content that will be copied to destination
 * \param       n           Number of how many times pattern will be copied
 * \return      pointer to destination memory
 ***************************************************************************************************
 */
void *SrvB_MemFill(void *dest, uint8 pattern , sint32 n)
{
    uint8 *ptr = (uint8 *)dest;

    while(n > 0L)
    {
        /* MISRA RULE 12.13 VIOLATION: ++ operator is allowed for pointer increment. */
        *(ptr++) = pattern;
        n--;
    }
    return(dest);
}


/**
 ***************************************************************************************************
 * Swap contents of two memory spaces.
 *
 * Swap the contents of two non overlaping memory spaces of the
 * same size specified by start adresses "src1" and "src2" and
 * size n. If both memories overlap the return value is FALSE
 * and if not return value is TRUE .
 *
 * \param       src1    Pointer to first source address
 * \param       src2    Pointer to second source address
 * \param       n       Number of Bytes that shall be swapped
 * \return      success of operation
 * \retval      TRUE    If operation was successfull
 * \retval      FALSE   If operation was unsuccessfull
 ***************************************************************************************************
 */
bool SrvB_MemSwap(void *src1, void *src2, sint32 n)
{
    sint32 i;
    bool   retVal = FALSE;
    uint8  tmp1;
    uint8 *ptr1 = (uint8 *)src1;
    uint8 *ptr2 = (uint8 *)src2;

    if( ((&(ptr1[n]) <= ptr2) || (&(ptr2[n]) <= ptr1)) && (n > 0L) )
    {
        for (i = 0; i < n; i++)
        {
            tmp1      = *ptr1;
            /* MISRA RULE 12.13 VIOLATION: ++ operator is allowed for pointer increment. */
            *(ptr1++) = *ptr2;
            *(ptr2++) = tmp1;
        }
        retVal = TRUE;
    }
    return (retVal);
}


/**
 ***************************************************************************************************
 * Sort5_U16, Sort5_S16 (...)
 * Description : Sort 5 elements from the smallest to the biggest one
 *
 * Parameter   : in      pointer to the input table
 *               out      pointer to the output table
 *
 * Return      : nothing
 *
 ***************************************************************************************************
 */
void Sort5_U16(const uint16 *in, uint16 *out)
{
    uint32 i,j;
    uint16 temp;

    for (i = 0UL; i <= 4UL; i++)
    {
        out[i] = in[i];
    }

    /* Sortierung in fallender Richtung */

    for (i = 0UL; i < 4UL; i++)
    {
        for (j = i+1UL; j < 5UL; j++)
        {
            if (out[i] < out[j])
            {
                temp   = out[j];
                out[j] = out[i];
                out[i] = temp;
            }
        }
    }
}


void Sort5_S16(const sint16 *in, sint16 *out)
{
    uint32 i,j;
    sint16 temp;

    for (i = 0UL; i <= 4UL; i++)
    {
        out[i] = in[i];
    }

    /* Sortierung in fallender Richtung */

    for (i = 0UL; i < 4UL; i++)
    {
        for (j = i+1UL; j < 5UL; j++)
        {
            if (out[i] < out[j])
            {
                temp   = out[j];
                out[j] = out[i];
                out[i] = temp;
            }
        }
    }
}


/**
 ***************************************************************************************************
 * brief description: returns the 3rd bigest value of an array of 5 values .
 *
 * detailed description:
 *        sorts 5 values of an array in descending order and returns the value
 *        on middle position.
 *
 * \param    array
 * \return   value in middle position
 ***************************************************************************************************
 */

/*    MISRA RULE 16.7 VIOLATION:
      *array is constant, but no change are planed in order no to change interface */
sint16 SrvB_Median5S16(sint16 *array)
{
    sint16 temp1 = array[0];
    sint16 temp2 = array[1];
    sint16 temp3;
    sint16 temp4;
    sint16 temp5;

    if(temp1 > temp2)
    {
        _swap_s16_inline(&temp1,&temp2);
    }
    temp3 = array[2];
    if(temp2 > temp3)
    {
        _swap_s16_inline(&temp2,&temp3);
    }
    temp4 = array[3];
    if(temp3 > temp4)
    {
        _swap_s16_inline(&temp3,&temp4);
    }
    temp5 = array[4];
    if(temp4 > temp5)
    {
        temp4 = temp5;
    }
    if(temp1 > temp2)
    {
        _swap_s16_inline(&temp1,&temp2);
    }
    if(temp2 > temp3)
    {
        _swap_s16_inline(&temp2,&temp3);
    }
    if(temp3 > temp4)
    {
        temp3 = temp4;
    }
    if(temp1 > temp2)
    {
        _swap_s16_inline(&temp1,&temp2);
    }
    if(temp2 > temp3)
    {
        temp3 = temp2;
    }
    return(temp3);
}


/**
 ***************************************************************************************************
 * brief description: returns the 3rd bigest value of an array of 5 uint8 values .
 *
 * detailed description:
 *        sorts 5 uint8 values of an array in descending order and returns the value
 *        on middle position.
 *
 * \param    array
 * \return   value in middle position
 ***************************************************************************************************
 */

/*    MISRA RULE 16.7  VIOLATION:
      *array is constant, but no change are planed in order no to change interface */
uint8 SrvB_Median5U8(uint8 *array)
{

    uint8 temp1 = array[0];
    uint8 temp2 = array[1];
    uint8 temp3;
    uint8 temp4;
    uint8 temp5;

    if(temp1 > temp2)
    {
        _swap_u8_inline(&temp1,&temp2);
    }
    temp3 = array[2];
    if(temp2 > temp3)
    {
        _swap_u8_inline(&temp2,&temp3);
    }
    temp4 = array[3];
    if(temp3 > temp4)
    {
        _swap_u8_inline(&temp3,&temp4);
    }
    temp5 = array[4];
    if(temp4 > temp5)
    {
        temp4 = temp5;
    }
    if(temp1 > temp2)
    {
        _swap_u8_inline(&temp1,&temp2);
    }
    if(temp2 > temp3)
    {
        _swap_u8_inline(&temp2,&temp3);
    }
    if(temp3 > temp4)
    {
        temp3 = temp4;
    }
    if(temp1 > temp2)
    {
        _swap_u8_inline(&temp1,&temp2);
    }
    if(temp2 > temp3)
    {
        temp3 = temp2;
    }
    return(temp3);

}


/**
 ***************************************************************************************************
 * Median5_U16
 * Description : From 5 elements two smalles and to biggest will be ignored. Results the other
 *               element.
 *
 * Parameter   : array Pointer to array
 *
 * Return      : median 5 value
 *
 ***************************************************************************************************
 */
uint16 Median5_U16(const uint16 *array)
{
    unsigned int temp;

    unsigned int sortedArray_0 = array[0];
    unsigned int sortedArray_1 = array[1];
    unsigned int sortedArray_2 = array[2];
    unsigned int sortedArray_3 = array[3];
    unsigned int sortedArray_4 = array[4];

    /* Groesstes Element suchen und verwerfen */

    if (sortedArray_0 < sortedArray_1)
    {
        temp = sortedArray_0;
        sortedArray_0 = sortedArray_1;
        sortedArray_1 = temp;
    }
    if (sortedArray_0 < sortedArray_2)
    {
        temp = sortedArray_0;
        sortedArray_0 = sortedArray_2;
        sortedArray_2 = temp;
    }
    if (sortedArray_0 < sortedArray_3)
    {
        temp = sortedArray_0;
        sortedArray_0 = sortedArray_3;
        sortedArray_3 = temp;
    }
    if (sortedArray_0 < sortedArray_4)
    {
        sortedArray_4 = sortedArray_0;
    }

    /* Zweit-Groesstes Element suchen und verwerfen */

    if (sortedArray_1 < sortedArray_2)
    {
        temp = sortedArray_1;
        sortedArray_1 = sortedArray_2;
        sortedArray_2 = temp;
    }
    if (sortedArray_1 < sortedArray_3)
    {
        temp = sortedArray_1;
        sortedArray_1 = sortedArray_3;
        sortedArray_3 = temp;
    }
    if (sortedArray_1 < sortedArray_4)
    {
        sortedArray_4 = sortedArray_1;
    }

    /* Die beiden kleinsten Elemente suchen und verwerfen. Das
     * uebrigbleibende Element in sortedArray_2 ist der Median-Wert */

    if (sortedArray_2 < sortedArray_3)
    {
        sortedArray_2 = sortedArray_3;
    }
    if (sortedArray_2 < sortedArray_4)
    {
        sortedArray_2 = sortedArray_4;
    }

    return (uint16)sortedArray_2;
}


sint16 SrvB_MulShRight16(sint32 X_s32, sint32 Y_s32, sint32 N_s32)
{
    return SrvB_MulShRight16_inline(X_s32, Y_s32, N_s32);
}


sint32 SrvB_MulShRight32(sint32 X_s32, sint32 Y_s32, sint32 N_s32)
{
    return SrvB_MulShRight32_inline(X_s32, Y_s32, N_s32);
}


#ifdef SRVB_ADAPTER_LOCATION
    #if (SRVB_ADAPTER_LOCATION != SRVB_LOCATION_INLINE)

    /* Implementation of services which are callable only on demand */

        sint16 SrvB_AvrgSldngS16(avrgsldngS16_t *p_avrstr, sint32 inp)
        {
            return SrvB_AvrgSldngS16_inline(p_avrstr, inp);
        }

        sint32 SrvB_AvrgSldngS32(avrgsldngS32_t *p_avrstr, sint32 inp)
        {
            return SrvB_AvrgSldngS32_inline(p_avrstr, inp);
        }

        sint32 SrvB_Counter32(sint32 *counter_ps32)
        {
            return SrvB_Counter32_inline(counter_ps32);
        }

        sint16 SrvB_Counter16(sint16 *counter_ps16)
        {
            return SrvB_Counter16_inline(counter_ps16);
        }

        uint32 SrvB_PutBit_ascet(uint32 base_u32,uint32 pos_u32,uint32 val_u32)
        {
            return SrvB_PutBit_ascet_inline(base_u32,pos_u32,val_u32);
        }

        sint32 neg_U32_S32(uint32 x)
        {
            return neg_U32_S32_inline(x);
        }

        sint8 neg_S8_S8(sint8 x)
        {
            return neg_S8_S8_inline(x);
        }

        sint16 neg_S8_S16(sint16 x)
        {
            return neg_S8_S16_inline(x);
        }

        uint8 neg_S8_U8(sint8 x)
        {
            return neg_S8_U8_inline(x);
        }

        sint16 neg_S16_S16(sint16 x)
        {
            return neg_S16_S16_inline(x);
        }

        sint32 neg_S16_S32(sint16 x)
        {
            return neg_S16_S32_inline(x);
        }

        uint16 neg_S16_U16(sint16 x)
        {
            return neg_S16_U16_inline(x);
        }

        sint32 neg_S32_S32(sint32 x)
        {
            return neg_S32_S32_inline(x);
        }

        uint32 neg_S32_U32(sint32 x)
        {
            return neg_S32_U32_inline(x);
        }

        sint8 neg_U8_S8(uint8 x)
        {
            return neg_U8_S8_inline(x);
        }

        sint16 neg_U8_S16(uint16 x)
        {
            return neg_U8_S16_inline(x);
        }

        sint16 neg_U16_S16(uint16 x)
        {
            return neg_U16_S16_inline(x);
        }

        sint32 neg_U16_S32(uint16 x)
        {
            return neg_U16_S32_inline(x);
        }

        sint32 SrvB_AbsLimit(sint32 x_s32, sint32 max_s32)
        {
            return SrvB_AbsLimit_inline(x_s32, max_s32);
        }

        sint32 Abs32Limit(sint32 x_s32, sint32 max_s32)
        {
            return Abs32Limit_inline(x_s32, max_s32);
        }

    /* SRVB_ADAPTER_LOCATION */
    #endif
#else
    #error SRVB_ADAPTER_LOCATION not defined, look at srvb_conf.h
#endif
