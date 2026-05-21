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



#ifndef _APP_VD_PROT_H /* protect multiple includes */
#define _APP_VD_PROT_H
/*
***************************************************************************************************
* defines
***************************************************************************************************
*/

/*
***************************************************************************************************
* type defs and enums
***************************************************************************************************
*/

/*
***************************************************************************************************
* Prototypes27.0

***************************************************************************************************
*/


LOCAL_INLINE void   APP_Plaus12(sint16 uRaw1, sint16 uRaw2);
LOCAL_INLINE sint16 APP_SelectSig(sint16 uRaw1, sint16 uRaw2, uint8* stSigSrc);
LOCAL_INLINE bool   APP_PlausAPPBrk( sint16 rAPP, sint16 drAPP );
LOCAL_INLINE sint16 APP_CheckSig(sint16 rAPPFlt, bool stPla, uint8 stSigSrc);
LOCAL_INLINE bool   APP_Kickdown(sint16 uRaw1, sint16 uRaw2);
LOCAL_INLINE uint8  APP_sndTip(uint8 cmd);
LOCAL_INLINE uint32 APP_getStatus(uint8 cmd);
LOCAL_INLINE void   APP_Kickdown_Ini(void);

/* public method prototypes for APP_ACTRENER_IMPL */
#if (APP_ENAADDLPSDPNT_SC)
LOCAL_INLINE void   App_ActrEner_Calc(void);
#endif

#endif /* _APP_VD_PROT_H */
