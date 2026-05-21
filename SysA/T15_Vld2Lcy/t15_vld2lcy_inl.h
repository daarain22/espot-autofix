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
#ifndef _T15_INL_H /* protect multiple includes */
#define _T15_INL_H
#define T15_INVALID (255u)

LOCAL_INLINE void copy_t15_state(void);

LOCAL_INLINE void copy_t15_state(void)
{
     bool t15loc_b;
     /* Update T15_stRaw based on validity and value*/

     if (rba_T15_Signal_GetHwRawVld()==rba_T15_Signal_Valid_e)
     {
         T15_stRaw = (uint8)( (rba_T15_Signal_GetHwRaw()==rba_T15_Signal_On_e) ? (TRUE):(FALSE));
     }
     else
     {
         T15_stRaw = T15_INVALID;
     }
     t15loc_b  = (uint8)((rba_T15_Signal_Get()== rba_T15_Signal_On_e)? (TRUE):(FALSE));
     T15_st    = t15loc_b;
     T15_flgOn = t15loc_b;
}


#endif /* _T15_H */
