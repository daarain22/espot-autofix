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

/** \defgroup   CDRV_SHARED         complex driver shared

    \brief      Definitions useable for all complex drivers.

    @{
*/
#ifndef __CDRV_SHARED_H_
#define __CDRV_SHARED_H_           /* Module Identifier */

/* Include Headerfiles */
/* =================== */
#include "common.h"					/* Autosar typs */
#include "cdrv_shared.d"        /* DAMOS definitions and declarations      */
#include "epm.h"                    /* epm public header                            */
#include "cdrv_gtmlib_conf.h"		/* because of CDRV_US2TICKS() and CDRV_TICKS2US() */
#include "rba_gtm.h"				/* because of rba_Gtm_GetTbuTs0() */

/* check system constants used in this module */
#ifndef EPM_PHIMAX_SY
    #error >>>>  'EPM_PHIMAX_SY' undefined!
#endif
#ifndef EPM_NUMCRSREVWCY_SY
    #error >>>>  'EPM_NUMCRSREVWCY_SY' undefined!
#endif
#ifndef EPMHCRS_NUMINC
    #error >>>>  'EPMHCRS_NUMINC' undefined!
#endif
#ifndef SY_2SG
    #error >>>>  'SY_2SG' undefined!
#endif


#ifndef INLINE_FUNCTION
    /** Makro fuer aeltere CDrv-Funktionen, sollte nicht fuer neue Funktionen benutzt werden. Use LOCAL_INLINE. */
    #define INLINE_FUNCTION     LOCAL_INLINE
#endif

/** Makro fuer aeltere CDrv-Funktionen, sollte nicht fuer neue Funktionen benutzt werden. Use LOCAL_INLINE. */
#define CDRV_INLINE         LOCAL_INLINE
/** Makro fuer aeltere CDrv-Funktionen, sollte nicht fuer neue Funktionen benutzt werden. Use LOCAL_INLINE. */
#define CDRV_ALWAYS_INLINE(x)	x


/* **************************************************************** */
/*  references                                                      */
/* **************************************************************** */

/** TDCs in angle timer ticks [720/2^15 deg crs/inc]. */
extern uint16 CDRV_TDC_CYL [];
/** Distance between TDCs in angle timer ticks [720/2^15 deg crs/inc]. Winkel Abstand vom vorherigen Zylinder zu dem des Array Platzes. */
extern uint16 CDRV_DELTA_TDC_CYL [];

#if (SY_2SG > 0)
/* TDC array ECU No. 2 (slave) */

    /** TDCs in angle timer ticks (slave) [720/2^15 deg crs/inc]. */
    extern uint16 CDRV_TDC_S1_CYL [];
    /** Distance between TDCs in angle timer ticks (slave) [720/2^15 deg crs/inc]. Winkel Abstand vom vorherigen Zylinder zu dem des Array Platzes. */
    extern uint16 CDRV_DELTA_TDC_S1_CYL [];
#endif  /* (SY_2SG > 0) */


/* **************************************************************** */
/*  defines                                                         */
/* **************************************************************** */

/** EPM_PHIMAX_SY + 1 is one workcycle in angle clock ticks.
    - At a 4-stroke engine this are 720 deg crs.
    - At a 2-stroke engine this are 360 deg crs. */
#define CDRV_ACT_A720    (EPM_PHIMAX_SY + 1)

/** MACRO to change resolution from  1 degree crankshaft to angle ticks without rounding.

	\remarks	If \a angle is an integer, on a 32bit system it's possible to use this macro at runtime, without the need of a float calculation,
*/
    /* IGNORE RULE 3453: runtime macro */
#define CDRV_ANGLE_2_TICKS(angle)      ( (uint16) ( ( (angle) * CDRV_ACT_A720) / 720 ) )
    /* IGNORE RULE 3453: runtime macro */
/** Offline MACRO to change resolution from  1 degree crankshaft to angle ticks [720/2^15 deg crs/inc] without rounding. */
#define CDRV_DEG2ACT(deg)  ( ( (deg) * CDRV_ACT_A720 ) / (360*EPM_NUMCRSREVWCY_SY) )

/** One tooth in angle timer tick quantization [720/2^15 deg crs/inc].

    \remarks    It would also be possible to take the define EPMHCRS_NUM_MICROTICK from epmhcrs_prot.h, but this is a protected header.
*/
#define CDRV_ACT_PER_TOOTH  CDRV_DEG2ACT( (360./EPMHCRS_NUMINC) )

	/* IGNORE RULE 3453: runtime macro */
#define GPTA_GT0_US_TO_TICKS(microsecs)   (CDRV_US2TICKS(microsecs))
#define Gpta_GetGT0_GPTA0                 (rba_Gtm_GetTbuTs0())
    /* IGNORE RULE 3453: runtime macro */
#define GPTA_GT0_TICKS_TO_US(ticks)       (CDRV_TICKS2US(ticks))
#define GPTA_MAX_GT0_TICKS               (0xFFFFFFul)

/* **************************************************************** */
/*  function prototypes                                             */
/* **************************************************************** */

/* ************************************************************** */
/** Add two values. If the sum is bigger/equal than the limit, than
    the result is (sum - limit).

    \param[in]      addend1_ui  Addend one.

    \param[in]      addend2_ui  Addend two.

    \param[in]      limit_ui    If the sum is bigger/equal than the limit, than
                                the result is (sum - limit).

    \return     sum with overflow

    \sa cdrv_shared_subWithOverflow().
*/
LOCAL_INLINE uint cdrv_shared_addWithOverflow( const uint addend1_ui, const uint addend2_ui, const uint limit_ui  );

/* ************************************************************** */
/** Berechnen eines absoluten Winkels aus einem Bezugswinkel und dem Delta Winkel dazu.

    \param[in]  refAg_Ci32      Bezugswinkel [720/2^15 deg crs/inc].

    \param[in]  phiAdd_Ci32     Winkel der zu dem Bezugswinkel [720/2^15 deg crs/inc] addiert werden soll. Ist phiAdd_Ci32 > 0 liegt der gesuchte absolute Winkel nach dem Bezugswinkel, andernfalls vor dem Bezugswinkel.

    \return     Absoluter Winkel [720/2^15 deg crs/inc]. Der Winkel liegt im Bereich [0; EPMHCRS_AGCNT_MAX].
*/
LOCAL_INLINE sint32 cdrv_shared_calcAgAbs( const sint32 refAg_Ci32, const sint32 phiAdd_Ci32 );

/* ************************************************************** */
/** Conversion function for angle to microticks.

    The function converts a angle phiAbs to the hardware angle base (e.g. GT1 counter). The angle phiAbs base on the engine angle system with zero at the gap or at first TDC. The function checks also if the angle is in the past or in future. The parameter phiLimit is the length of the future. If the event is in the past it will mapped to the angel base also in the past. If the GTC cell, used for the event, is configured for "greater equal" compare, the event will happend immediately.

    \remarks    Dies ist die Kopie einer EPM Funktion, mit dem Unterschied, dass der aktuelle Winkelcounter Wert mit uebergeben wird. Diese Funktion entspricht EpmHCrS_CnvAg() aus FC : EpmHCrS_Interface / 101.0.0; 2.

    \param      phiAbs          absolute angle of an event base on the engine angle system. [720/2^15 deg crs/inc]

    \param      phiLimit        limit of step from future to past [720/2^15 deg crs/inc]. Liegt die mit phiAbs berechnete Winkeldifferenz zu dem aktuellen Winkel agCntCurPos_s32 in diesem Bereich, wird davon ausgegangen, dass der Winkel in der Zukunft erreicht wird.

    \param[in]  agCntCurPos_s32 current value of angle base full length [720/2^15 deg crs/inc]

    \par used global variables:
        - EpmSyn_phiOffs: offset of angle base [720/2^15 deg crs/inc]

    \return     counter value in mikroticks for angle base of the event [720/2^15 deg crs/inc]
 */
LOCAL_INLINE sint32 cdrv_shared_cnvAg( sint32 phiAbs, sint32 phiLimit, sint32 agCntCurPos_s32 );

/* ************************************************************** */
/** Ist der Winkel gleich/nach einem bestimmten Winkelwert?

    \param[in]  refAg_Ci32      Bezugswinkel [720/2^15 deg crs/inc].

    \param[in]  cmpAg_Ci32      Winkel [720/2^15 deg crs/inc].

    \param[in]  phiThresAfter_u32       Schwellwert bis zu diesem Abstand zum Bezugswinkel, ist der Winkel nach dem Bezugswinkel.

    \retval TRUE: Winkel ist innerhalb des Schwellwerts nach dem Bezugswinkel.
*/
LOCAL_INLINE bool cdrv_shared_isAgAfter(  const sint32 refAg_Ci32, const sint32 cmpAg_Ci32, const uint32 phiThresAfter_u32 );

/* ************************************************************** */
/** Ist der Winkel gleich/vor einem bestimmten Winkelwert?

    \param[in]  refAg_Ci32      Bezugswinkel [720/2^15 deg crs/inc].

    \param[in]  cmpAg_Ci32      Winkel [720/2^15 deg crs/inc].

    \param[in]  phiThresBefore_u32      Schwellwert bis zu diesem Abstand zum Bezugswinkel, ist der Winkel vor dem Bezugswinkel [720/2^15 deg crs/inc].

    \retval TRUE: Winkel ist innerhalb des Schwellwerts vor dem Bezugswinkel.
*/
LOCAL_INLINE bool cdrv_shared_isAgBefore(  const sint32 refAg_Ci32, const sint32 cmpAg_Ci32, const uint32 phiThresBefore_u32 );

/* ************************************************************** */
/** Subtract two values. If the difference is smaller than 0, than
    the result is (difference + limit).

    \attention      limit_ui should not be bigger than the maximum value of uint divided through 2.

    \param[in]      minuend_ui  Minuend.

    \param[in]      subtrahend_ui  Subtrahend.

    \param[in]      limit_ui    If the difference is smaller than the 0, than the result is (difference + limit).

    \return     sum with overflow

    \sa cdrv_shared_addWithOverflow().
*/
LOCAL_INLINE uint cdrv_shared_subWithOverflow( const uint minuend_ui, const uint subtrahend_ui, const uint limit_ui  );

/* ************************************************************** */
/** Eine Zeit in ticks der Winkeluhr umrechnen [720/2^15 deg crs/inc]. Die Umrechnung erfolgt anhand der gemittelten Zahnzeit - EpmHCrS_tiIncPerAvrg.

    \param[in]  t_u32   Zeit die umgewandelt werden soll [0.4us/inc].

    \par used global variables:
        - EpmHCrS_tiIncPerAvrg  Zahnperiode eines Zahns gemittelt [0.4us/inc]

    \remarks    Ist die Zahnzeit (EpmHCrS_tiIncPerAvrg) = 0, wird der halbe Wert, den die Winkeluhr darstellen kann zurueckgegeben! Dies sollte eigentlich nie vorkommen.

    \sa cdrv_shared_phiBgn().
*/
LOCAL_INLINE uint32 cdrv_shared_time2act( uint32 t_u32 );


/* **************************************************************** */
/*  function declarations                                           */
/* **************************************************************** */

/* *************************************************************** */
/* function description is at prototype
*/
LOCAL_INLINE uint cdrv_shared_addWithOverflow( const uint addend1_ui, const uint addend2_ui, const uint limit_ui  )
{
    uint sum_ui;

    sum_ui = addend1_ui + addend2_ui;
    if (sum_ui >= limit_ui)
    {
        sum_ui = sum_ui - limit_ui;
    }
    return ( sum_ui );
}


/* ************************************************************** */
/* function description is at prototype
*/
LOCAL_INLINE sint32 cdrv_shared_calcAgAbs( const sint32 refAg_Ci32, const sint32 phiAdd_Ci32 )
{
    sint32 ag_i32 = refAg_Ci32 + phiAdd_Ci32;
    ag_i32 = (sint32)((uint32)ag_i32 & EPMHCRS_AGCNT_MAX);
    return ag_i32;
}


/* ************************************************************** */
/* function description is at prototype
*/
LOCAL_INLINE sint32 cdrv_shared_cnvAg( sint32 phiAbs, sint32 phiLimit, sint32 agCntCurPos_s32 )
{
    sint32 phiTmp;

    /* MISRA RULE 37 VIOLATION: overflow is avoided by system constant EPM_PHIMAX_SY */
    //
    // add the offset of angle base to phiAbs
    // phiTmp is the angle of the event related to angle base
    phiTmp = EpmSyn_phiOffs + phiAbs;
    // cal. the difference between current counter value of angle base and the angle of the event
    phiTmp -= agCntCurPos_s32;
    // compensation of 720 deg under- / overflow
    /* MISRA RULE 12.7 VIOLATION: Code ist so uebernommen von epmhcrs_interface.c Version 1.120;0 */
    phiTmp = (sint32)((uint32)phiTmp & EPM_PHIMAX_SY);
    // check if the event is in the past
    if( phiTmp > phiLimit )
    {
        // shift the event to past of angle base
        // if the GTC cell, used for the event, is configured for
        // greater equal compare, the event will happend immediate
        phiTmp -= (sint32)(EPMHCRS_AGCNT_MSK + 1);
    }
    // add the distance to the current counter value to get full counter value for the event
    phiTmp += agCntCurPos_s32;
    // compensation of angle counter under- / overflow
    /* MISRA RULE 12.7 VIOLATION: Code ist so uebernommen von epmhcrs_interface.c Version 1.120;0 */
    phiTmp = (sint32)((uint32)phiTmp & EPMHCRS_AGCNT_MAX);


    return( phiTmp );
}


/* ************************************************************** */
/* function description is at prototype
*/
LOCAL_INLINE bool cdrv_shared_isAgAfter(  const sint32 refAg_Ci32, const sint32 cmpAg_Ci32, const uint32 phiThresAfter_u32 )
{
    bool bRetval_b = (bool)FALSE;
    uint32 delta_u32 = (uint32)cdrv_shared_calcAgAbs( cmpAg_Ci32, (-refAg_Ci32) );
    if ( delta_u32 <= phiThresAfter_u32 )
    {
        /* Winkel ist nach dem Bezugswinkel und innerhalb der Schwelle. */
        bRetval_b = (bool)TRUE;
    }
    return bRetval_b;
}


/* ************************************************************** */
/* function description is at prototype
*/
LOCAL_INLINE bool cdrv_shared_isAgBefore(  const sint32 refAg_Ci32, const sint32 cmpAg_Ci32, const uint32 phiThresBefore_u32 )
{
    bool bRetval_b = (bool)FALSE;
    uint32 delta_u32 = (uint32)cdrv_shared_calcAgAbs( refAg_Ci32, (-cmpAg_Ci32) );
    if ( delta_u32 <= phiThresBefore_u32 )
    {
        /* Winkel ist vor dem Bezugswinkel und innerhalb der Schwelle. */
        bRetval_b = (bool)TRUE;
    }
    return bRetval_b;
}


/* *************************************************************** */
/* function description is at prototype
*/
LOCAL_INLINE uint cdrv_shared_subWithOverflow( const uint minuend_ui, const uint subtrahend_ui, const uint limit_ui  )
{
    uint difference_ui;

    difference_ui = minuend_ui - subtrahend_ui;
    if ( difference_ui >= limit_ui )
    {
        /* Ergebnis ist kleiner als 0. */
        difference_ui = difference_ui + limit_ui;
    }
    return ( difference_ui );
}


/* ************************************************************** */
/* function description is at prototype
*/
LOCAL_INLINE uint32 cdrv_shared_time2act( uint32 t_u32 )
{
    if (EpmHCrS_tiIncPerAvrg == 0)
    {
        return (sint32)(EPMHCRS_AGCNT_MAX/2);
    }
    return ( (((uint32)CDRV_ACT_PER_TOOTH * t_u32) / (uint32)EpmHCrS_tiIncPerAvrg) );
}


#endif  /* __CDRV_SHARED_H_ */
/** @} */
