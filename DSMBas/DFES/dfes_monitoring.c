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

/**
 ***************************************************************************************************
 * \moduledescription
 *              DSM - internal monitoring
 *
 *
 * \scope       INT
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "common.h"         /* Project definitions                                              */
#include "dfes_inf.h"

/*
 ***************************************************************************************************
 * #defines
 ***************************************************************************************************
 */

 /* number of elements - length of ring buffer                                                    */
#define DFES_MONITOR_DEPTH      (1u << (DFES_MONITORING_LEN_SY))
 /* Counter/Pointer modulo x - done by mask operation (therefore length 2**n)                     */
#define DFES_CNT_MASK           (DFES_MONITOR_DEPTH - 1u)


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
/* Implementation for Renesas Compiler requires #pragma section statement for ENVRAM */
#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_START
#endif
MEMLAY_USE_ENVRAM(uint8 , DFES_MonPtr);
MEMLAY_USE_ENVRAM(uint16, DFES_MonEvnt [DFES_MONITOR_DEPTH]);
MEMLAY_USE_ENVRAM(uint16, DFES_MonObjt [DFES_MONITOR_DEPTH]);
MEMLAY_USE_ENVRAM(uint16, DFES_MonParm [DFES_MONITOR_DEPTH]);

#ifdef RENESAS_SHC
__PRAGMA_USE__RENESAS_DSM_ENVRAM_END
#endif


#if (DFES_MONITORING_LEN_SY > 0)
/**
 ***************************************************************************************************
 * stores events in an internal ring buffer
 *
 * each invocation generates a new event entry in the ring buffer.
 * each entry consists of
 *                          event number        id (obligatory)
 *                          object              DFP, DFC, DSQ ... optional
 *                          parameter           data              optional
 *
 * Events can't be filtered by calibration:
 *                          DFES_MonEvtMSK1_C   Mask Id must have 1 at bit mask 1 positions
 *                          DFES_MonEvtMSK0_C   Mask Id mast have 0 at bit mask 0 positions
 *                                              (insert pattern twice to get a specific event,
 *                                               Default:
 *                                                  DFES_MonEvtMSK1_C   0x0000
 *                                                  DFES_MonEvtMSK0_C   0xFFFF  )
 *
 *                          DFES_MonRepeat_C     if ==0 following event of same kind is ignored
 *
 * Events are declared in "dfes_prot.h".
 *
 * \param            event id (definition in -> dfes_prot.h)
 * \param            object
 * \param            parameter
 * \return
 * \retval
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DFES_MonitoringEntry (uint16 EventId, uint16 ObjId, uint16 Param)
{
    uint cur_event_ptr;

    /* suppress identical events in a row? */
    if ((DFES_MonRepeat_C != 0) ||
            (DFES_MonEvnt[((uint)DFES_MonPtr - 1u) & DFES_CNT_MASK] != EventId))
    {
        /* filtering for event type:
                        all 1 of DFES_MonEvtMSK1_C set to 1
                        all 0 of DFES_MonEvtMSK0_C set to 0  */
        if (((EventId & DFES_MonEvtMSK1_C) == DFES_MonEvtMSK1_C) &&
                ((EventId | DFES_MonEvtMSK0_C) == DFES_MonEvtMSK0_C))
        {
            DSM_LCK_START();
            cur_event_ptr = (uint)DFES_MonPtr & DFES_CNT_MASK;
            DFES_MonPtr++;
            DFES_MonEvnt [cur_event_ptr] = EventId;
            DFES_MonObjt [cur_event_ptr] = ObjId;
            DFES_MonParm [cur_event_ptr] = Param;
            DSM_LCK_END();
        }

    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

#else

/* #define to nothing of the monitoring calls is not possible due to
   libraribility and visibility of the DAMOS generated *_dat.h files.
   Therefore a function stub has to remain visible */

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DFES_MonitoringEntry (uint16 EventId, uint16 ObjId, uint16 Param)
{
    PARAM_UNUSED(EventId);
    PARAM_UNUSED(ObjId);
    PARAM_UNUSED(Param);

}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


#endif
